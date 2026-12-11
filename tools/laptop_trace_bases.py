#!/usr/bin/env python3
"""Trace where register-passed car / sector bases come from (read-only: GP4.exe, extents per
progress/functions.tsv, call edges from the frozen ledger 2026-12-08).

Many accepted R1/R3 functions take the car in esi (or a sector in edi/ebx) and the accepting
worker named the base `car` / `seg` / `segment`. A name alone is "probable" evidence. This tool
looks at the callers instead: for each such (function, register) it walks back from every call
site in every caller (straight-line, inside the caller's extent) to the instruction that set the
register, and accepts it when that is one of the traced origins of docs/types/README.md:

  car     mov/lea reg from the car array 0x0066fef0 (+ k*0x41c), or mov reg,[0x00679d30]
  sector  mov reg,[0x00866ec0..0x00866f08] or [0x00891500], mov/lea/add reg from the segment ring
          0x008943a0 (+ k*0x160, up to 0x00922060), or mov reg,[car + 0x1c / 0x1b8] with car traced

`mov reg, other` follows the other register; `add/sub reg, 0x41c` (stepping the car array) or
`add/sub reg, k*0x160` (stepping the segment ring) keeps walking; reaching the caller's entry asks the same question of the caller (fixpoint), so a chain
of register-passing functions is followed to its root. Anything else (a call in between, a pop,
a join after an unconditional jump, a memory load) stops the walk without a verdict.

A (function, register) is traced when at least one call site proves it ("a caller that passes
one"); the evidence names the caller, the call site and the defining instruction.

Which bases are asked (owner answer 2026-12-10 (13.2), the standing rule): every register base named
car/seg/segment, the R1 role-named car candidates (session 10), and every R1 per-file struct member
base whatever the struct is called, as a car and as a sector (the question
tools/laptop_trace_clusters.py asks). The `struct` column names the per-file structs of a row that
came only from member bases (the audit ties those per (function, struct)); it is empty when a
name-based base asked the question.

    python tools/laptop_trace_bases.py   # writes docs/types/traced-bases.tsv
"""
from __future__ import annotations

import bisect
import collections
import csv
import pathlib
import re
import sqlite3
import sys

import capstone
from capstone import x86

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(ROOT / "tools"))
from gp4re.binary import Binary  # noqa: E402
from gp4re.paths import find_exe  # noqa: E402
import laptop_field_usage as fu  # noqa: E402
from laptop_freshness import extents_now, functions_now  # noqa: E402

LEDGER = ROOT / "state/backups/gp4re.20261208-laptop-frozen.sqlite"
OUT = ROOT / "docs/types/traced-bases.tsv"
CAR_ARRAY, CAR_STRIDE, N_CARS = 0x0066FEF0, 0x41C, 26
CAR_PTR = 0x00679D30
SEC_PTRS = set(range(0x00866EC0, 0x00866F09)) | {
    0x00891500,  # owner answer 2026-12-10 (13.1), cluster #7: 0x0055458e stores [0x866ecc] + 0x420 here
}
# owner answer 2026-12-10 (13.1): the segment ring is a global origin (like 0x006380d8). 0x00554531
# asserts `edi < 0x922060` after `sub edi, 0x160` (int3 otherwise) and 0x0055453a then stores edi into
# the sector pointer 0x00866ecc: 0x160-byte records from 0x008943a0 to 0x00922060 (1,650 records)
RING, RING_END, SEC_STRIDE = 0x008943A0, 0x00922060, 0x160
SEC_FROM_CAR = (0x1C, 0x1B8)
KIND = {"car": "car", "seg": "sector", "segment": "sector"}
# session 10 (L1, the car tie): R1 bases the workers named by role rather than as the car. They are
# traced as car candidates; only a traced one counts (a name like `record` is no evidence by itself).
CAR_CANDIDATES = {"record", "rec", "body", "self", "other", "source", "subject", "object", "obj", "owner",
                  "target", "first", "second", "entry", "state", "esi", "edi", "ebx", "s.esi", "s.edi", "s.ebx"}
# uses of members of per-file structs that describe the car / the sector (field-usage kind "member"),
# the same --struct-re patterns the CarDynamicData / TrackSector generators use
STRUCT_KIND = [(re.compile(r"Unknown_0066fef0|_Car$"), "car"), (re.compile(r"Segment|Sector"), "sector")]
REG32 = {"eax", "ebx", "ecx", "edx", "esi", "edi", "ebp"}
UNCOND = ("ret", "jmp", "ljmp", "retf", "iretd")
SCAN_BACK = 0x4000  # how far back a start's extent may begin and still cover an address
WANT = re.compile(r"\b(e[abcd]x|e[sd]i|ebp)\b")
# owner answer 2026-12-10 (13.2): the sweep over every R1 member base asks the cluster tool's question, with its
# register test (laptop_trace_clusters.REG): the base is an entry register (`r->esi`, `s.edi`, `param1:ecx`), not
# a callee's result (0x00418afe's `slot` is `find.eax`, the eax 0x00418901 returns)
ENTRY_REG = re.compile(r"\br->(e[abcd]x|e[sd]i|ebp)\b|\bs\.(e[abcd]x|e[sd]i|ebp)\b|param1:(ecx)")


def in_car_array(v):
    return CAR_ARRAY <= v < CAR_ARRAY + CAR_STRIDE * N_CARS


def in_ring(v):
    return RING <= v < RING_END


class Tracer:
    def __init__(self):
        self.bin = Binary.load(find_exe())
        db = sqlite3.connect(f"file:{LEDGER}?mode=ro", uri=True)
        self.ext = dict(extents_now())  # per progress/functions.tsv; call edges: frozen ledger, 2026-12-08
        self.callers = collections.defaultdict(set)
        # Call edges are per function in the frozen ledger. Since the desktop cut some extents (new
        # starts, progress/functions.tsv), an edge's call site may now lie in a function that starts
        # inside the old source's frozen extent: every current start there is a candidate caller
        # (sites() still checks for the call or jmp instruction itself).
        fz_ext = dict(db.execute("select addr, end_addr from functions"))
        starts = sorted(self.ext)
        for s, d in db.execute("select src, dst from edges where kind in ('call','tail')"):
            self.callers[d].add(s)
            i = bisect.bisect_right(starts, s)
            while i < len(starts) and starts[i] < fz_ext.get(s, s):
                self.callers[d].add(starts[i])
                i += 1
        self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.md.detail = True
        self.cache = {}
        self.pres = {}
        self.const_rewrites = []
        self.why = ""
        self.memo = {}  # (func, reg, kind) -> evidence str | None
        self.ret_memo = {}  # func -> evidence that it returns a car pointer in eax | None
        self.add_new_start_callers(set(self.ext) - set(fz_ext), starts)
        # owner answer 2026-12-10 (4): shared tails. Every code entry of a start, from GP4.exe:
        # direct call/jmp/jcc sites (validated against a live decode) and fall-through.
        self.starts = starts
        self.live = {a for a, v in functions_now().items() if v[2] != "data"}
        self.branch_index = self.scan_branches()
        self.entries_memo = {}
        self.strict_memo = {}
        self.tail_stats = collections.Counter()
        self.dead_blocks = set()

    def add_new_start_callers(self, new, starts):
        """Callers of starts the frozen ledger lacks (no edges there): every direct `call rel32` or
        `jmp rel32/rel8` in the code sections whose target is a new start, kept only when it decodes
        as that instruction at an instruction boundary of the function now containing it."""
        if not new:
            return
        for sec in self.bin.code_sections():
            data = self.bin.read(sec.va, min(sec.vsize, sec.raw_size))
            for i in range(len(data) - 1):
                op = data[i]
                if op in (0xE8, 0xE9) and i + 5 <= len(data):
                    tgt = (sec.va + i + 5 + int.from_bytes(data[i + 1:i + 5], "little", signed=True)) & 0xFFFFFFFF
                elif op == 0xEB:
                    tgt = (sec.va + i + 2 + int.from_bytes(data[i + 1:i + 2], "little", signed=True)) & 0xFFFFFFFF
                else:
                    continue
                if tgt not in new:
                    continue
                site = sec.va + i
                k = bisect.bisect_right(starts, site) - 1
                if k < 0 or site >= self.ext[starts[k]]:
                    continue
                f = starts[k]
                if any(ins.address == site for ins in self.insns(f)):
                    self.callers[tgt].add(f)

    def insns(self, f):
        if f not in self.cache:
            end = self.ext.get(f) or f
            try:
                code = self.bin.read(f, max(0, end - f))
            except Exception:  # noqa: BLE001
                code = b""
            self.cache[f] = list(self.md.disasm(code, f))
        return self.cache[f]

    def sites(self, caller, callee):
        out = []
        for i, ins in enumerate(self.insns(caller)):
            if ins.mnemonic in ("call", "jmp") and ins.operands and ins.operands[0].type == x86.X86_OP_IMM \
                    and ins.operands[0].imm == callee:
                out.append(i)
        return out

    def preserves(self, g, reg, depth=0, const=None):
        """True when function g leaves `reg` unchanged: it saves it in its prologue (push reg or
        pushal in the first 8 instructions), or its only writes are pops of a value it pushed and every direct
        callee preserves it. Owner answer 2026-12-10 (9a): with `const`, a write `mov reg, const` (the identical
        constant origin the register already holds) also counts as preserving it."""
        key = (g, reg, const)
        if key in self.pres:
            return self.pres[key]
        if depth > 8 or g not in self.ext:
            return False
        self.pres[key] = False  # cycle guard
        ins_list = self.insns(g)
        ok = any((i.mnemonic == "push" and i.op_str == reg) or i.mnemonic == "pushal" for i in ins_list[:8])
        if not ok:
            ok = True
            pushed = any(i.mnemonic == "push" and i.op_str == reg for i in ins_list)
            for i in ins_list:
                o = i.operands
                if i.mnemonic in ("pushal", "popal"):
                    continue
                if i.mnemonic in ("call", "jmp") and o and o[0].type == x86.X86_OP_IMM \
                        and o[0].imm not in range(g, self.ext[g]):
                    if not self.preserves(o[0].imm, reg, depth + 1, const):
                        ok = False
                        break
                elif i.mnemonic == "call":
                    ok = False  # indirect call: unknown callee
                    break
                elif i.mnemonic == "pop" and i.op_str == reg and pushed:
                    continue  # restores a value it saved
                elif const is not None and i.mnemonic == "mov" and len(o) == 2 and o[0].type == x86.X86_OP_REG \
                        and i.reg_name(o[0].reg) == reg and o[1].type == x86.X86_OP_IMM \
                        and (o[1].imm & 0xFFFFFFFF) == const:
                    continue  # rewrites the identical constant origin (9a)
                elif o and o[0].type == x86.X86_OP_REG and i.reg_name(o[0].reg) == reg \
                        and i.mnemonic not in ("push", "cmp", "test"):
                    ok = False
                    break
        self.pres[key] = ok
        return ok

    def rewrite_consts(self, g, reg, depth=0, seen=None):
        """The immediates of every `mov reg, imm` in g and its direct callees (9a candidates)."""
        seen = set() if seen is None else seen
        if depth > 8 or g in seen or g not in self.ext:
            return set()
        seen.add(g)
        out = set()
        for i in self.insns(g):
            o = i.operands
            if i.mnemonic in ("call", "jmp") and o and o[0].type == x86.X86_OP_IMM \
                    and o[0].imm not in range(g, self.ext[g]):
                out |= self.rewrite_consts(o[0].imm, reg, depth + 1, seen)
            elif i.mnemonic == "mov" and len(o) == 2 and o[0].type == x86.X86_OP_REG \
                    and i.reg_name(o[0].reg) == reg and o[1].type == x86.X86_OP_IMM:
                out.add(o[1].imm & 0xFFFFFFFF)
        return out

    _ORIGIN_IMM = re.compile(r"mov \w+, (0x[0-9a-f]+|\d+)(?: \([^()]*\))?$")

    def across_call(self, callee, reg, trace):
        """Trace `reg` across a direct call to `callee`. trace() gives the evidence for the value before
        the call. Either the callee preserves `reg`, or (9a) its only writes are `mov reg, C` for one C and
        the traced origin before the call is that same immediate C. Evidence or None."""
        if self.preserves(callee, reg):
            return trace()
        cs = self.rewrite_consts(callee, reg)
        if len(cs) != 1:
            return None
        c = next(iter(cs))
        if not self.preserves(callee, reg, const=c):
            return None
        ev = trace()
        if not ev or ev == self.LOOP or " | " in ev or "[" in ev:
            return None  # one straight path only
        m = self._ORIGIN_IMM.search(ev.split(" <- ")[-1].strip())
        if not m or (int(m.group(1), 0) & 0xFFFFFFFF) != c:
            return None
        self.const_rewrites.append((callee, reg, c))
        return f"{ev} [0x{callee:08x} rewrites {reg} = 0x{c:x} only, 9a]"

    def stop(self, ins_list, j):
        if not self.why and 0 <= j < len(ins_list):
            i = ins_list[j]
            self.why = f"stopped at 0x{i.address:08x} {i.mnemonic} {i.op_str}"
        return None

    def jump_sources(self, caller, addr):
        return [k for k, i in enumerate(self.insns(caller))
                if i.mnemonic.startswith("j") and i.operands and i.operands[0].type == x86.X86_OP_IMM
                and i.operands[0].imm == addr]

    def scan_branches(self):
        """target -> raw sites of every E8/E9/EB/7x/0F 8x byte pattern in the code sections (not yet
        validated: entries() keeps only sites that decode as that branch in a live function)."""
        out = collections.defaultdict(list)
        for sec in self.bin.code_sections():
            data = self.bin.read(sec.va, min(sec.vsize, sec.raw_size))
            n = len(data)
            for i in range(n - 1):
                op = data[i]
                if op in (0xE8, 0xE9) and i + 5 <= n:
                    tgt = sec.va + i + 5 + int.from_bytes(data[i + 1:i + 5], "little", signed=True)
                elif op == 0xEB or 0x70 <= op <= 0x7F:
                    tgt = sec.va + i + 2 + int.from_bytes(data[i + 1:i + 2], "little", signed=True)
                elif op == 0x0F and i + 6 <= n and 0x80 <= data[i + 1] <= 0x8F:
                    tgt = sec.va + i + 6 + int.from_bytes(data[i + 2:i + 6], "little", signed=True)
                else:
                    continue
                out[tgt & 0xFFFFFFFF].append(sec.va + i)
        return out

    def dead(self, addr):
        """True when nothing can reach addr: no raw E8/E9/EB/7x/0F 8x pattern anywhere in the code sections
        targets it (branch_index, a superset of the real branches) and its address appears nowhere in the
        image as a dword (no pointer, jump table or data reference). Session 24: 0x004301f8 in 0x0042ff39,
        after `jmp 0x430247`, was the one block that stopped the trace through 0x004302e7."""
        if addr in self.branch_index:
            return False
        return addr.to_bytes(4, "little") not in self.bin.data

    def containing(self, addr):
        """Live starts whose extent covers addr (extents may overlap)."""
        out = []
        i = bisect.bisect_right(self.starts, addr) - 1
        while i >= 0 and self.starts[i] > addr - SCAN_BACK:
            s = self.starts[i]
            if s in self.live and s <= addr < self.ext[s]:
                out.append(s)
            i -= 1
        return out

    def index_of(self, f, addr):
        ins_list = self.insns(f)
        k = bisect.bisect_left([i.address for i in ins_list], addr)
        return k if k < len(ins_list) and ins_list[k].address == addr else None

    def entries(self, f):
        """Code entries of start f: list of (site, kind, pred) where kind is call/jmp/jcc/fall and
        pred a live function whose own decode holds that instruction (one row per decode)."""
        if f in self.entries_memo:
            return self.entries_memo[f]
        out = []
        for site in sorted(set(self.branch_index.get(f, ()))):
            for g in self.containing(site):
                k = self.index_of(g, site)
                if k is None:
                    continue
                ins = self.insns(g)[k]
                o = ins.operands
                if not (o and o[0].type == x86.X86_OP_IMM and o[0].imm == f):
                    continue
                m = ins.mnemonic
                kind = "call" if m == "call" else "jmp" if m == "jmp" else "jcc" if m.startswith(("j", "loop")) else None
                if kind:
                    out.append((site, kind, g))
        for g in self.containing(f - 1):
            if g == f:
                continue
            for ins in self.insns(g):
                if ins.address + ins.size == f and ins.mnemonic not in UNCOND:
                    out.append((ins.address, "fall", g))
        self.entries_memo[f] = out
        return out

    def is_tail(self, f):
        return any(k != "call" for _, k, _ in self.entries(f))

    def tail_entry(self, f, reg, kind, depth):
        """Owner answer 2026-12-10 (4): a start entered by a jump or fall-through is traced only when
        every edge into it is traced, each through its predecessor's own code (all paths) to an
        origin, with `reg` unwritten on the way. None if any edge fails."""
        ents = self.entries(f)
        if not ents:
            return None
        evs = []
        for site, k, g in ents:
            idx = self.index_of(g, site)
            walk = self.before if k == "call" else self.after  # a call passes the value it was entered with
            ev = walk(g, idx, reg, kind, depth, set())
            if not ev or ev == self.LOOP:
                inner = f" ({self.why})" if self.why else ""
                self.why = f"untraced shared tail 0x{f:08x}: entry 0x{site:08x} ({k}, in 0x{g:08x}) untraced{inner}"
                return None
            evs.append(f"0x{site:08x} {k} in 0x{g:08x}: {ev[:160]}")
        n = len({s for s, _, _ in ents})
        self.tail_stats["traced"] += 1
        label = "shared tail" if n > 1 else "tail"
        return f"{label}: {n} entries traced [" + " | ".join(evs) + "]"

    def after(self, g, q, reg, kind, depth, visiting):
        """Origin of `reg` just after insns(g)[q] executes, on every path through g's own code;
        evidence or None. A path that loops back without writing `reg` proves nothing and blocks nothing."""
        ins = self.insns(g)[q]
        m = ins.mnemonic
        if m == "call":
            o = ins.operands
            if reg == "eax" and kind == "car" and o and o[0].type == x86.X86_OP_IMM:
                ev = self.returns_car(o[0].imm, depth + 1)
                if ev:
                    return f"0x{ins.address:08x} call 0x{o[0].imm:08x} (car accessor: {ev})"
            if reg in ("eax", "ecx", "edx") or not (o and o[0].type == x86.X86_OP_IMM):
                self.stop(self.insns(g), q)
                return None
            ev = self.across_call(o[0].imm, reg, lambda: self.before(g, q, reg, kind, depth, visiting))
            if ev is None:
                self.stop(self.insns(g), q)
            return ev
        c = self.classify(ins, reg, kind)
        if c[0] == "pass":
            return self.before(g, q, reg, kind, depth, visiting)
        if c[0] == "ev":
            return c[1]
        if c[0] == "follow":
            _, r2, k2, here = c
            ev = self.before(g, q, r2, k2, depth, visiting)
            return f"{here} <- {ev}" if ev else None
        self.stop(self.insns(g), q)
        return None

    LOOP = "<loop>"

    def before(self, g, p, reg, kind, depth, visiting):
        """Origin of `reg` just before insns(g)[p], on every path into it through g's own code (the
        previous instruction unless it is a ret/jmp, every jump in g to it, and g's entry at p == 0).
        A point that is itself a tail start of another function is answered by that start's entries."""
        key = (g, p, reg, kind)
        if key in self.strict_memo:
            return self.strict_memo[key]
        if key in visiting:
            return self.LOOP
        ins_list = self.insns(g)
        addr = ins_list[p].address
        if addr != g and addr in self.ext and self.is_tail(addr):
            ev = self.entry(addr, reg, kind, depth + 1)
            return f"via 0x{addr:08x} <- {ev}" if ev else None
        visiting = visiting | {key}
        preds = [k for k in self.jump_sources(g, addr)]
        if p > 0 and ins_list[p - 1].mnemonic not in UNCOND:
            preds.append(p - 1)
        evs = []
        if p == 0:
            ev = self.entry(g, reg, kind, depth + 1)
            if not ev:
                return None
            evs.append(f"entry of 0x{g:08x} <- {ev}")
        elif not preds:
            if self.dead(addr):
                self.dead_blocks.add(addr)
                return self.LOOP  # unreachable block (after a ret/jmp, no branch or pointer to it): no path
            self.stop(ins_list, p)
            return None  # entered only from outside g's own code: not g's path to prove
        for q in preds:
            ev = self.after(g, q, reg, kind, depth, visiting)
            if ev is None:
                return None
            if ev != self.LOOP:
                evs.append(ev)
        res = evs[0] if evs else self.LOOP
        if res != self.LOOP:
            self.strict_memo[key] = res
        return res


    def classify(self, ins, reg, kind):
        """What a non-call instruction does to `reg` (holding a `kind` base), walking backwards:
        ("pass",) it leaves it alone; ("ev", text) it loads a traced origin; ("follow", reg2, kind2,
        text) the value comes from reg2 (a register copy, or car+0x1c/+0x1b8 for a sector);
        ("stop",) anything else (no proof)."""
        m = ins.mnemonic
        ops = ins.operands
        writes = ops and ops[0].type == x86.X86_OP_REG and ins.reg_name(ops[0].reg) == reg
        if m == "popal" or (m in ("pop", "xchg") and writes):
            return ("stop",)
        if not writes or m in ("cmp", "test", "push"):
            return ("pass",)
        src = ops[1] if len(ops) > 1 else None
        here = f"0x{ins.address:08x} {m} {ins.op_str}"
        if m in ("add", "sub") and src is not None and src.type == x86.X86_OP_IMM and src.imm % CAR_STRIDE == 0 \
                and kind == "car":
            return ("pass",)
        if src is None:
            return ("stop",)
        if m == "mov" and src.type == x86.X86_OP_REG:
            r2 = ins.reg_name(src.reg)
            return ("follow", r2, kind, here) if r2 in REG32 else ("stop",)
        if kind == "car":
            if m == "mov" and src.type == x86.X86_OP_IMM and in_car_array(src.imm):
                return ("ev", f"{here} (car array)")
            if m == "lea" and src.type == x86.X86_OP_MEM and in_car_array(src.mem.disp):
                return ("ev", f"{here} (car array)")
            if m == "add" and src.type == x86.X86_OP_IMM and in_car_array(src.imm):
                return ("ev", f"{here} (car array)")
            if m == "mov" and src.type == x86.X86_OP_MEM and src.mem.base == 0 and src.mem.index == 0 \
                    and src.mem.disp == CAR_PTR:
                return ("ev", f"{here} (car pointer)")
            return ("stop",)
        if m in ("add", "sub") and src.type == x86.X86_OP_IMM and src.imm % SEC_STRIDE == 0 \
                and not in_ring(src.imm):
            return ("pass",)  # stepping the segment ring
        if m == "mov" and src.type == x86.X86_OP_IMM and in_ring(src.imm):
            return ("ev", f"{here} (segment ring)")
        if m == "lea" and src.type == x86.X86_OP_MEM and in_ring(src.mem.disp):
            return ("ev", f"{here} (segment ring)")
        if m == "add" and src.type == x86.X86_OP_IMM and in_ring(src.imm):
            return ("ev", f"{here} (segment ring)")
        if m == "mov" and src.type == x86.X86_OP_MEM:
            if src.mem.base == 0 and src.mem.index == 0 and src.mem.disp in SEC_PTRS:
                return ("ev", f"{here} (sector pointer)")
            if src.mem.base and src.mem.index == 0 and src.mem.disp in SEC_FROM_CAR:
                return ("follow", ins.reg_name(src.mem.base), "car", f"{here} (car+0x{src.mem.disp:x})")
        return ("stop",)

    def reg_at(self, caller, idx, reg, kind, depth, seen=None):
        """Origin of `reg` just before insns(caller)[idx]; evidence string or None.

        Walks back one path. At a block that is entered only by jumps (the previous instruction
        is a ret or jmp) it continues from each jump to it; one proving path is enough."""
        ins_list = self.insns(caller)
        seen = set() if seen is None else seen
        j = idx - 1
        while j >= 0:
            at = ins_list[j + 1].address if j + 1 < len(ins_list) else None
            if at is not None and at != caller and at in self.ext and self.is_tail(at):
                ev = self.entry(at, reg, kind, depth + 1)  # every path into another function's tail start
                return f"via 0x{at:08x} <- {ev}" if ev else None
            if j in seen:
                return self.stop(ins_list, j)
            seen.add(j)
            ins = ins_list[j]
            m = ins.mnemonic
            if m in ("ret", "jmp"):
                for k in self.jump_sources(caller, ins_list[j + 1].address):
                    ev = self.reg_at(caller, k + 1, reg, kind, depth, seen)
                    if ev:
                        return ev
                return self.stop(ins_list, j)
            if m == "call":
                o = ins.operands
                if reg == "eax" and kind == "car" and o and o[0].type == x86.X86_OP_IMM:
                    ev = self.returns_car(o[0].imm, depth + 1)
                    if ev:
                        return f"0x{ins.address:08x} call 0x{o[0].imm:08x} (car accessor: {ev})"
                if reg in ("eax", "ecx", "edx") or not (o and o[0].type == x86.X86_OP_IMM):
                    return self.stop(ins_list, j)
                if self.preserves(o[0].imm, reg):
                    j -= 1
                    continue
                ev = self.across_call(o[0].imm, reg, lambda j=j: self.reg_at(caller, j, reg, kind, depth, seen))
                return ev if ev else self.stop(ins_list, j)  # the callee may clobber it; no proof
            c = self.classify(ins, reg, kind)
            if c[0] == "pass":
                j -= 1
                continue
            if c[0] == "ev":
                return c[1]
            if c[0] == "follow":
                _, r2, k2, here = c
                ev = self.reg_at(caller, j, r2, k2, depth)
                return f"{here} <- {ev}" if ev else None
            return self.stop(ins_list, j)
        # reached the caller's entry: the register came in from its own callers
        ev = self.entry(caller, reg, kind, depth + 1)
        return f"entry of 0x{caller:08x} <- {ev}" if ev else None

    def returns_car(self, f, depth):
        """Evidence that at least one `ret` of f leaves a traced car pointer in eax
        (a car accessor), else None. One proving `ret` is enough, as for call sites."""
        if f in self.ret_memo:
            return self.ret_memo[f]
        if depth > 6 or f not in self.ext:
            return None
        self.ret_memo[f] = None  # cycle guard
        saved = self.why
        for idx, ins in enumerate(self.insns(f)):
            if ins.mnemonic == "ret":
                ev = self.reg_at(f, idx, "eax", "car", depth)
                if ev:
                    self.ret_memo[f] = f"0x{f:08x} ret at 0x{ins.address:08x} <- {ev}"
                    break
        self.why = saved
        return self.ret_memo[f]

    def entry(self, f, reg, kind, depth=0):
        key = (f, reg, kind)
        if key in self.memo:
            return self.memo[key]
        if depth > 6:
            return None
        self.memo[key] = None  # cycle guard
        if self.is_tail(f):
            self.memo[key] = self.tail_entry(f, reg, kind, depth)
            return self.memo[key]
        for c in sorted(self.callers.get(f, ())):
            for idx in self.sites(c, f):
                # a caller that is itself a tail (or holds one): every path from its entries to the site
                ev = self.before(c, idx, reg, kind, depth, set()) if self.is_tail(c) else \
                    self.reg_at(c, idx, reg, kind, depth)
                if ev == self.LOOP:
                    ev = None
                if ev:
                    self.memo[key] = f"0x{c:08x}@0x{self.insns(c)[idx].address:08x}: {ev}"
                    return self.memo[key]
        return None


def wanted(names_only=False):
    """{(func, reg, kind): structs} for name-only car/sector bases that come in in a register, and
    (owner answer 2026-12-10 (13.2)) every R1 per-file struct member base, as a car and as a sector.
    structs holds the per-file struct names of member bases, or "" for a name-based base."""
    out = collections.defaultdict(set)
    with open(fu.OUT, newline="") as fh:
        for r in csv.DictReader(fh, delimiter="\t"):
            if r["rw"] == "decl" or fu.group_key(r).startswith("g:"):
                continue
            m = WANT.search(r["base_origin"])
            if not m:
                continue
            kind = KIND.get(r["base"])
            if kind is None and r["region"] == "R1" and r["base"] in CAR_CANDIDATES:
                kind = "car"
            if r.get("kind") == "member":
                kinds = {k for rx, k in STRUCT_KIND if rx.search(r["struct"])}
                for k in kinds:
                    out[(int(r["addr"], 16), m.group(1), k)].add(r["struct"])
                em = ENTRY_REG.search(r["base_origin"])
                if r["region"] == "R1" and not names_only and em:
                    reg = next(g for g in em.groups() if g)
                    for k in {"car", "sector"} - kinds:
                        out[(int(r["addr"], 16), reg, k)].add(r["struct"])
            elif kind is not None:
                out[(int(r["addr"], 16), m.group(1), kind)].add("")
    return out


def main():
    import argparse
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--names-only", action="store_true",
                    help="only the pre-2026-12-10 (13.2) question (name-based bases and car/sector-named "
                         "structs), for before/after comparisons")
    a = ap.parse_args()
    t = Tracer()
    want = wanted(a.names_only)
    rows = []
    for f, reg, kind in sorted(want):
        t.why = ""
        ev = t.entry(f, reg, kind) or (t.why or ("no callers" if not t.callers.get(f) else "no direct call site"))
        t.memo = {k: v for k, v in t.memo.items() if v}  # forget cycle-guard misses between roots
        structs = "" if "" in want[(f, reg, kind)] else "/".join(sorted(want[(f, reg, kind)]))
        rows.append((f"0x{f:08x}", reg, kind, "untraced" if ev.startswith(("stopped", "no ", "untraced ")) else "traced",
                     ev, structs))
    OUT.parent.mkdir(parents=True, exist_ok=True)
    with open(OUT, "w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["func", "reg", "kind", "status", "evidence", "struct"])
        w.writerows(rows)
    c = collections.Counter((k, s) for _, _, k, s, _, _ in rows)
    print(f"{OUT.relative_to(ROOT)}: {len(rows)} (function, register) bases; " +
          ", ".join(f"{k} {s} {n}" for (k, s), n in sorted(c.items())) +
          f"; unreachable blocks pruned: {', '.join(f'0x{a:08x}' for a in sorted(t.dead_blocks)) or 'none'}")


if __name__ == "__main__":
    sys.exit(main())
