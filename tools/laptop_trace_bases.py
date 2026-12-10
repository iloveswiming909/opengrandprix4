#!/usr/bin/env python3
"""Trace where register-passed car / sector bases come from (read-only: GP4.exe, extents per
progress/functions.tsv, call edges from the frozen ledger 2026-12-08).

Many accepted R1/R3 functions take the car in esi (or a sector in edi/ebx) and the accepting
worker named the base `car` / `seg` / `segment`. A name alone is "probable" evidence. This tool
looks at the callers instead: for each such (function, register) it walks back from every call
site in every caller (straight-line, inside the caller's extent) to the instruction that set the
register, and accepts it when that is one of the traced origins of docs/types/README.md:

  car     mov/lea reg from the car array 0x0066fef0 (+ k*0x41c), or mov reg,[0x00679d30]
  sector  mov reg,[0x00866ec0..0x00866f08], or mov reg,[car + 0x1c / 0x1b8] with car traced

`mov reg, other` follows the other register; `add/sub reg, 0x41c` (stepping the car array) keeps
walking; reaching the caller's entry asks the same question of the caller (fixpoint), so a chain
of register-passing functions is followed to its root. Anything else (a call in between, a pop,
a join after an unconditional jump, a memory load) stops the walk without a verdict.

A (function, register) is traced when at least one call site proves it ("a caller that passes
one"); the evidence names the caller, the call site and the defining instruction.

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
from laptop_freshness import extents_now  # noqa: E402

LEDGER = ROOT / "state/backups/gp4re.20261208-laptop-frozen.sqlite"
OUT = ROOT / "docs/types/traced-bases.tsv"
CAR_ARRAY, CAR_STRIDE, N_CARS = 0x0066FEF0, 0x41C, 26
CAR_PTR = 0x00679D30
SEC_PTRS = range(0x00866EC0, 0x00866F09)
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
WANT = re.compile(r"\b(e[abcd]x|e[sd]i|ebp)\b")


def in_car_array(v):
    return CAR_ARRAY <= v < CAR_ARRAY + CAR_STRIDE * N_CARS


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
        self.why = ""
        self.memo = {}  # (func, reg, kind) -> evidence str | None
        self.ret_memo = {}  # func -> evidence that it returns a car pointer in eax | None
        self.add_new_start_callers(set(self.ext) - set(fz_ext), starts)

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

    def preserves(self, g, reg, depth=0):
        """True when function g leaves `reg` unchanged: it saves it in its prologue (push reg or
        pushal in the first 8 instructions), or its only writes are pops of a value it pushed and every direct
        callee preserves it."""
        key = (g, reg)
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
                    if not self.preserves(o[0].imm, reg, depth + 1):
                        ok = False
                        break
                elif i.mnemonic == "call":
                    ok = False  # indirect call: unknown callee
                    break
                elif i.mnemonic == "pop" and i.op_str == reg and pushed:
                    continue  # restores a value it saved
                elif o and o[0].type == x86.X86_OP_REG and i.reg_name(o[0].reg) == reg \
                        and i.mnemonic not in ("push", "cmp", "test"):
                    ok = False
                    break
        self.pres[key] = ok
        return ok

    def stop(self, ins_list, j):
        if not self.why and 0 <= j < len(ins_list):
            i = ins_list[j]
            self.why = f"stopped at 0x{i.address:08x} {i.mnemonic} {i.op_str}"
        return None

    def jump_sources(self, caller, addr):
        return [k for k, i in enumerate(self.insns(caller))
                if i.mnemonic.startswith("j") and i.operands and i.operands[0].type == x86.X86_OP_IMM
                and i.operands[0].imm == addr]

    def reg_at(self, caller, idx, reg, kind, depth, seen=None):
        """Origin of `reg` just before insns(caller)[idx]; evidence string or None.

        Walks back one path. At a block that is entered only by jumps (the previous instruction
        is a ret or jmp) it continues from each jump to it; one proving path is enough."""
        ins_list = self.insns(caller)
        seen = set() if seen is None else seen
        j = idx - 1
        while j >= 0:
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
                if reg in ("eax", "ecx", "edx") or not (o and o[0].type == x86.X86_OP_IMM) \
                        or not self.preserves(o[0].imm, reg):
                    return self.stop(ins_list, j)  # the callee may clobber it; no proof
                j -= 1
                continue
            ops = ins.operands
            writes = ops and ops[0].type == x86.X86_OP_REG and ins.reg_name(ops[0].reg) == reg
            if m == "popal" or (m in ("pop", "xchg") and writes):
                return self.stop(ins_list, j)
            if not writes:
                j -= 1
                continue
            src = ops[1] if len(ops) > 1 else None
            here = f"0x{ins.address:08x} {m} {ins.op_str}"
            if m in ("cmp", "test", "push"):
                j -= 1
                continue
            if m in ("add", "sub") and src is not None and src.type == x86.X86_OP_IMM and src.imm % CAR_STRIDE == 0 \
                    and kind == "car":
                j -= 1
                continue
            if src is None:
                return self.stop(ins_list, j)
            if m == "mov" and src.type == x86.X86_OP_REG:
                r2 = ins.reg_name(src.reg)
                if r2 not in REG32:
                    return self.stop(ins_list, j)
                ev = self.reg_at(caller, j, r2, kind, depth)
                return f"{here} <- {ev}" if ev else None
            if kind == "car":
                if m == "mov" and src.type == x86.X86_OP_IMM and in_car_array(src.imm):
                    return f"{here} (car array)"
                if m in ("lea", "add") and src.type == x86.X86_OP_MEM and in_car_array(src.mem.disp) and m == "lea":
                    return f"{here} (car array)"
                if m == "add" and src.type == x86.X86_OP_IMM and in_car_array(src.imm):
                    return f"{here} (car array)"
                if m == "mov" and src.type == x86.X86_OP_MEM and src.mem.base == 0 and src.mem.index == 0 \
                        and src.mem.disp == CAR_PTR:
                    return f"{here} (car pointer)"
                return self.stop(ins_list, j)
            # sector
            if m == "mov" and src.type == x86.X86_OP_MEM:
                if src.mem.base == 0 and src.mem.index == 0 and src.mem.disp in SEC_PTRS:
                    return f"{here} (sector pointer)"
                if src.mem.base and src.mem.index == 0 and src.mem.disp in SEC_FROM_CAR:
                    ev = self.reg_at(caller, j, ins.reg_name(src.mem.base), "car", depth)
                    return f"{here} (car+0x{src.mem.disp:x}) <- {ev}" if ev else None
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
        for c in sorted(self.callers.get(f, ())):
            for idx in self.sites(c, f):
                ev = self.reg_at(c, idx, reg, kind, depth)
                if ev:
                    self.memo[key] = f"0x{c:08x}@0x{self.insns(c)[idx].address:08x}: {ev}"
                    return self.memo[key]
        return None


def wanted():
    """(func, reg, kind) for name-only car/sector bases that come in in a register."""
    out = set()
    with open(fu.OUT, newline="") as fh:
        for r in csv.DictReader(fh, delimiter="\t"):
            if r["rw"] == "decl" or fu.group_key(r).startswith("g:"):
                continue
            kind = KIND.get(r["base"])
            if kind is None and r["region"] == "R1" and r["base"] in CAR_CANDIDATES:
                kind = "car"
            if r.get("kind") == "member":
                kind = next((k for rx, k in STRUCT_KIND if rx.search(r["struct"])), None)
            if kind is None:
                continue
            m = WANT.search(r["base_origin"])
            if m:
                out.add((int(r["addr"], 16), m.group(1), kind))
    return out


def main():
    t = Tracer()
    want = sorted(wanted())
    rows = []
    for f, reg, kind in want:
        t.why = ""
        ev = t.entry(f, reg, kind) or (t.why or ("no callers" if not t.callers.get(f) else "no direct call site"))
        t.memo = {k: v for k, v in t.memo.items() if v}  # forget cycle-guard misses between roots
        rows.append((f"0x{f:08x}", reg, kind, "untraced" if ev.startswith(("stopped", "no ")) else "traced", ev))
    OUT.parent.mkdir(parents=True, exist_ok=True)
    with open(OUT, "w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["func", "reg", "kind", "status", "evidence"])
        w.writerows(rows)
    c = collections.Counter((k, s) for _, _, k, s, _ in rows)
    print(f"{OUT.relative_to(ROOT)}: {len(rows)} (function, register) bases; " +
          ", ".join(f"{k} {s} {n}" for (k, s), n in sorted(c.items())))


if __name__ == "__main__":
    sys.exit(main())
