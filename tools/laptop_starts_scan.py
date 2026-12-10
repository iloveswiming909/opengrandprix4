#!/usr/bin/env python3
"""Function-boundary evidence for GP4.exe (laptop L3, one of C4's three sources). Read-only.

Reads Grand-Prix-4/GP4.exe (pefile + capstone; nothing is copied into git), the frozen laptop
ledger (`?mode=ro`), the split vtables (build/types/classes/_vtables_split.json), the accepted
sources and the committed upstream snapshot progress/ledger.txt. Writes, under docs/t3/:

  starts-scan.tsv          every candidate start: sources, xref counts per kind, holders, the
                           ledger function that contains it, ledger state, region, scope
  disagreements.tsv        one row per case (kinds below), with class, holders, parent, scope and
                           evidence addresses
  fallthrough-14.md        the 14 fall-through cases of docs/laptop/REQUESTS.md (2026-12-07)
  noreturn-candidates.tsv  callees of the "ends in call" fall-throughs, with a bottom-up proof chain
                           (or the reason no proof exists); nothing is marked noreturn here
  upstream-only.tsv        the starts upstream's snapshot has and this ledger lacks: what each
                           address looks like now
  proposed-actions.tsv     every proposed boundary action, in apply order, with evidence and command
  proposed-actions.tsv     the one action list for the desktop (session 7): add-start, absorb-start,
                           grow-extent, merge-eh-block, exclude-compiler, mark-noreturn,
                           register-second-entry, in apply order, game first; nothing is applied
  starts-scan-summary.json counts (game first, library separately)

Retired in session 10: proposed-actions-open.tsv. The desktop reviewed every row of
proposed-actions.tsv (docs/boundaries/proposed-actions-review.tsv); tools/laptop_starts_agreement.py
compares a re-run with that review.

Sources of a candidate start (strongest first):
  call    direct `call rel32` targets whose call site is an instruction boundary of a live body
          (decoded from the function's start; live = not an excluded game fragment), session 10
  edge    the frozen ledger's `edges` table (call and tail edges from live functions), session 10
  tail    `jmp`/`jcc` targets outside the jumping function's extent (tail calls)
  vtable  slots of the 196 split vtables
  src     original-address calls written into accepted sources (AGENTS.md rule 6)
  table   dwords in .rdata/.data pointing into .text, in runs of two or more, vtable ranges excluded
  dptr    a single such dword
  imm     an immediate operand (push/mov imm32) equal to an address in .text, from ledger extents
  jtab    an entry of a switch jump table (the ledger's jtables, or a run of three or more aligned
          .text dwords pointing into .text): a case label, evidence against a start

Holders (session 6): every table/dptr/imm xref is classified by the structure that holds it:
  seh       an entry {enclosing level, filter, handler} of a VC6 `_except_handler3` scope table
            registered by a function's prologue (`push -1; push scope; push handler3`); the filter
            and handler are blocks inside that function
  cxx-eh    a C++ EH FuncInfo (magic 0x19930520, found through the `__ehhandler` stub
            `mov eax, FuncInfo; jmp` that a prologue pushes): unwind-map actions and catch
            handlers, funclets of the parent; the pushed stub itself is held the same way
  vtable    a dword run whose address the code stores into memory (`mov [reg+d], run`): a vtable
            the split did not list
  callback  a run or single pointer whose address the code uses (operand or displacement), or an
            immediate pushed, stored to memory, or moved into a register that is then called,
            pushed or stored within six instructions
  unknown   none of these; `unknown:string` when the dword is the tail of an identified
            NUL-terminated string and `unknown:halfwords` when it is an element of an identified
            array of 16-bit pairs with a consistent stride (see false_ptr)
Owner answers of 2026-12-09 (2): a start reached through seh/cxx-eh holders is an **eh block**, a
piece of its parent's extent; the `__ehhandler` stubs are compiler code (**eh stub**); vtable or
callback makes it a **real entry**; only unknown:string/unknown:halfwords and no other reference of
any kind make it a **data lookalike** (false start); any other unknown leaves it **undecided**. A
fall-through that ends in a call to a callee not proved noreturn runs on into the next start.

Scanned starts in no extent are split: **missing-function** (call, vtable, callback or src
evidence), **eh-stub**, **eh-block** (C++ EH or SEH evidence), **orphan-block** (only tail-jump or
jump-table evidence: the owner of the jump or table is the likely truncated extent to grow),
**data-lookalike** and **missing-undecided** (only unknown holders). Scope: `library` for R4/R6 and for any non-game ledger kind (compiler, crt, d3dx,
libpng, zlib, lib?), else `game`; summaries count game first.

Extents: where a function's end_addr exceeds addr + size, the contiguous extent [addr, addr + size)
is used. Disassembly runs one ledger extent at a time (all kinds). Deterministic, no model tokens.

    python tools/laptop_starts_scan.py            # about 65 s; peak RSS about 85 MB
"""
from __future__ import annotations

import bisect
import collections
import csv
import json
import pathlib
import re
import sqlite3
import struct
import sys

import capstone
import pefile
from capstone import x86

ROOT = pathlib.Path(__file__).resolve().parents[1]
EXE = ROOT / "Grand-Prix-4" / "Grand Prix 4" / "GP4.exe"
LEDGER = ROOT / "state" / "backups" / "gp4re.20261208-laptop-frozen.sqlite"
VTSPLIT = ROOT / "build" / "types" / "classes" / "_vtables_split.json"
UPSTREAM = ROOT / "progress" / "ledger.txt"
OUT = ROOT / "docs" / "t3"
RULINGS = ROOT / "docs" / "boundaries" / "rulings.tsv"   # the desktop's phase 1 rulings (all settled)
APPLIED = ROOT / "docs" / "boundaries" / "applied.tsv"
KINDS = ["call", "edge", "tail", "vtable", "src", "table", "dptr", "imm", "jtab"]
STRONG = {"call", "edge", "tail", "vtable", "src"}
WEAK = {"table", "dptr", "imm"}
HOLDERS = ["seh", "cxx-eh", "vtable", "callback", "unknown"]
LOOKALIKE = {"unknown:string", "unknown:halfwords"}
NORETURN_IMPORTS = {"ExitProcess", "ExitThread", "_exit", "exit", "abort", "_amsg_exit"}
FALL14 = [0x005b4bd0, 0x005b4cc0, 0x005b4e30, 0x005c0050, 0x005bd760, 0x005bd9c0, 0x005bff30,
          0x005c5150, 0x005cd420, 0x005cd4d0, 0x005ced00, 0x005d2af0, 0x005d4910, 0x005d6fe0]
SRC_CALL = re.compile(r"(?:cdecl_|thiscall_|stdcall_|fastcall_)\s*<\s*(0x[0-9a-fA-F]+)|call_regs\s*\(\s*(0x[0-9a-fA-F]+)")
TERMINAL = {"ret", "retf", "jmp", "ljmp", "hlt", "ud2"}
PAD_RE = re.compile(r"^(\w+), (?:dword ptr )?\[\1(?: \+ 0)?\]$")
LIB_REGIONS = {"R4", "R6"}


def is_pad(ins) -> bool:
    """Alignment filler: nop, int3, 00 00, lea r,[r(+0)], mov r,r."""
    b = bytes(ins.bytes)
    if ins.id == 0 or set(b) <= {0x00} or set(b) <= {0xcc} or ins.mnemonic in ("nop", "int3"):
        return True
    if ins.mnemonic == "lea" and PAD_RE.match(ins.op_str):
        return True
    return ins.mnemonic == "mov" and ins.op_str.split(", ")[0] == ins.op_str.split(", ")[-1]


def main():
    pe = pefile.PE(str(EXE), fast_load=True)
    pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
    base = pe.OPTIONAL_HEADER.ImageBase
    secs = {s.Name.rstrip(b"\0").decode(): s for s in pe.sections}
    text = secs[".text"]
    t0, t1 = base + text.VirtualAddress, base + text.VirtualAddress + text.Misc_VirtualSize
    tbytes = text.get_data()
    in_text = lambda a: t0 <= a < t1  # noqa: E731
    dsecs = [(base + secs[n].VirtualAddress, base + secs[n].VirtualAddress + secs[n].Misc_VirtualSize, n)
             for n in (".rdata", ".data") if n in secs]
    in_data = lambda a: any(s <= a < e for s, e, _ in dsecs)  # noqa: E731
    iat = {i.address: i.name.decode() for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports if i.name}

    def u32(va):
        try:
            return struct.unpack_from("<I", pe.__data__, pe.get_offset_from_rva(va - base))[0]
        except Exception:
            return None

    con = sqlite3.connect(f"file:{LEDGER}?mode=ro", uri=True)
    # starts, extents and kinds per progress/functions.tsv, states per progress/ledger.txt (session 13);
    # jump tables, edges and regions: frozen ledger, 2026-12-08
    sys.path.insert(0, str(ROOT / "tools"))
    import laptop_freshness  # noqa: E402
    raw = sorted((a, e, sz, k) for a, (e, sz, k, _r) in laptop_freshness.functions_now().items())
    n_chunked = sum(1 for a, e, s, _ in raw if s and e - a > s)
    funcs = [(a, a + s if s and e - a > s else e, k) for a, e, s, k in raw]
    starts = [f[0] for f in funcs]
    startset = set(starts)
    fkind = {a: k for a, _, k in funcs}
    fend = {a: e for a, e, _ in funcs}
    state = laptop_freshness.states_now()
    regions = sorted(con.execute("SELECT start, end_addr, label FROM regions"))
    jt_owner = {ta: fa for fa, ta, _ in con.execute("SELECT addr, table_addr, n FROM jtables")}

    def region(a):
        for s, e, lab in regions:
            if s <= a < e:
                return lab.split("-")[0]
        return "-"

    def container(a):
        """The ledger function whose extent strictly contains a (not starting at a)."""
        i = bisect.bisect_right(starts, a) - 1
        if i >= 0 and funcs[i][0] < a < funcs[i][1]:
            return funcs[i][0]
        return None

    def owner(a):
        """The ledger function whose extent contains a (start included), else the nearest below."""
        i = bisect.bisect_right(starts, a) - 1
        return funcs[i][0] if i >= 0 else None

    def scope(a):
        k = fkind.get(a) or fkind.get(container(a) or -1)
        if region(a) in LIB_REGIONS or (k and k != "game"):
            return "library"
        return "game"

    # ---- exception structures -------------------------------------------------------------
    site_holder = {}   # data site va -> (holder, parent function)
    imm_holder = {}    # (target, insn va) -> holder
    eh_parent = {}     # text address (stub) -> parent
    funcinfo = {}      # stub -> FuncInfo va
    for m in re.finditer(rb"\xb8(....)\xe9", tbytes, re.S):
        fi = struct.unpack("<I", m.group(1))[0]
        if in_data(fi) and u32(fi) == 0x19930520:
            funcinfo[t0 + m.start()] = fi
    seh_tables = {}    # scope table va -> parent
    for m in re.finditer(rb"\x6a\xff\x68(....)\x68(....)\x64\xa1\x00\x00\x00\x00", tbytes, re.S):
        sc, h3 = struct.unpack("<II", m.group(1) + m.group(2))
        if in_data(sc) and in_text(h3):
            seh_tables[sc] = owner(t0 + m.start())
    for m in re.finditer(rb"\x6a\xff\x68(....)\x64\xa1\x00\x00\x00\x00", tbytes, re.S):
        stub = struct.unpack("<I", m.group(1))[0]
        if stub in funcinfo:
            eh_parent[stub] = owner(t0 + m.start())
    n_seh_entries = 0
    for sc, parent in seh_tables.items():
        for k in range(32):
            prev, flt, hnd = u32(sc + 12 * k), u32(sc + 12 * k + 4), u32(sc + 12 * k + 8)
            if prev is None or hnd is None or not in_text(hnd):
                break
            if not (prev == 0xffffffff or prev < k):
                break
            n_seh_entries += 1
            if flt and in_text(flt):
                site_holder[sc + 12 * k + 4] = ("seh", parent)
            site_holder[sc + 12 * k + 8] = ("seh", parent)
    n_eh_funclets = 0
    for stub, fi in funcinfo.items():
        parent = eh_parent.get(stub)
        if parent is None:
            continue
        nst, pun, ntry, ptry = (u32(fi + 4) or 0), u32(fi + 8), (u32(fi + 12) or 0), u32(fi + 16)
        for k in range(min(nst, 512)):
            act = u32(pun + 8 * k + 4) if pun else None
            if act and in_text(act):
                site_holder[pun + 8 * k + 4] = ("cxx-eh", parent)
                n_eh_funclets += 1
        for t in range(min(ntry, 256)):
            ncat, parr = (u32(ptry + 20 * t + 12) or 0), u32(ptry + 20 * t + 16)
            for c in range(min(ncat, 64)):
                h = u32(parr + 16 * c + 12) if parr else None
                if h and in_text(h):
                    site_holder[parr + 16 * c + 12] = ("cxx-eh", parent)
                    n_eh_funclets += 1

    # ---- disassembly of every extent ------------------------------------------------------
    ev = collections.defaultdict(lambda: collections.defaultdict(list))  # target -> kind -> [from]
    dref = collections.defaultdict(list)    # data va -> [insn] (displacements and non-store imms)
    dstore = collections.defaultdict(list)  # data va -> [insn] (`mov [mem], imm`)
    ijmp = collections.defaultdict(set)     # target -> {insn}: jmp/jcc inside the jumping extent (not in ev)
    fall_in = collections.defaultdict(set)  # ledger start -> {function whose straight-line code runs into it}
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    md.skipdata = True
    last_insn = {}
    # session 10 (desktop suggestion 2026-12-10): a `call` counts only from an instruction boundary of
    # a live body. Live = every function except excluded game rows (misaligned fragments, data); EH
    # blocks are added back below once their holders are known.
    bounds = collections.defaultdict(set)   # function start -> instruction addresses decoded from it
    for fa, fe, _ in funcs:
        if not (in_text(fa) and fa < fe <= t1):
            continue
        code = tbytes[fa - t0:fe - t0]
        last = None
        end_seen = fa
        pending = []  # [reg, target, insn va, insns left]
        for ins in md.disasm(code, fa):
            end_seen = ins.address + ins.size
            bounds[fa].add(ins.address)
            if not is_pad(ins):
                last = ins
            if ins.id == 0:
                continue
            if end_seen in startset and end_seen < fe and ins.mnemonic not in TERMINAL \
                    and ins.mnemonic not in ("call", "int3") and not is_pad(ins):
                fall_in[end_seen].add(fa)  # runs into a ledger start nested in this extent
            g = ins.groups
            ops = ins.operands
            if pending:
                keep = []
                for p in pending:
                    reg, tgt, site, left = p
                    used = reg in ins.op_str
                    if used and (ins.mnemonic in ("call", "jmp", "push") or
                                 (ins.mnemonic == "mov" and ops and ops[0].type == x86.X86_OP_MEM
                                  and ins.op_str.endswith(reg))):
                        imm_holder[(tgt, site)] = "callback"
                    elif used and ops and ops[0].type == x86.X86_OP_REG and ins.reg_name(ops[0].reg) == reg \
                            and ins.mnemonic not in ("cmp", "test", "push"):
                        imm_holder[(tgt, site)] = "unknown"
                    elif left > 1:
                        keep.append([reg, tgt, site, left - 1])
                    else:
                        imm_holder[(tgt, site)] = "unknown"
                pending = keep
            for op in ops:
                if op.type == x86.X86_OP_MEM and op.mem.disp and in_data(op.mem.disp & 0xffffffff):
                    dref[op.mem.disp & 0xffffffff].append(ins.address)
            if (x86.X86_GRP_CALL in g or x86.X86_GRP_JUMP in g) and ops and ops[0].type == x86.X86_OP_IMM:
                tgt = ops[0].imm & 0xffffffff
                if x86.X86_GRP_CALL in g:
                    if in_text(tgt):
                        ev[tgt]["call"].append(ins.address)
                elif not (fa <= tgt < fe) and in_text(tgt):
                    ev[tgt]["tail"].append(ins.address)
                elif in_text(tgt):
                    ijmp[tgt].add(ins.address)
                continue
            if ins.mnemonic in ("push", "mov") and ops:
                for op in ops:
                    if op.type != x86.X86_OP_IMM or op.size != 4:
                        continue
                    v = op.imm & 0xffffffff
                    store = ins.mnemonic == "mov" and ops[0].type == x86.X86_OP_MEM
                    if in_data(v):
                        (dstore if store else dref)[v].append(ins.address)
                    if not in_text(v):
                        continue
                    ev[v]["imm"].append(ins.address)
                    if v in eh_parent:
                        imm_holder[(v, ins.address)] = "cxx-eh"
                    elif ins.mnemonic == "push" or store:
                        imm_holder[(v, ins.address)] = "callback"
                    else:
                        pending.append([ins.reg_name(ops[0].reg), v, ins.address, 6])
        for reg, tgt, site, _ in pending:
            imm_holder[(tgt, site)] = "unknown"
        if last is not None:
            tgt = last.operands[0].imm & 0xffffffff if (last.mnemonic == "call" and last.operands
                                                        and last.operands[0].type == x86.X86_OP_IMM) else None
            last_insn[fa] = (last.mnemonic, end_seen, last.address, tgt)

    eh_targets = {u32(s) for s in site_holder} | set(funcinfo)
    live = {fa for fa, _, k in funcs if k != "game" or state.get(fa) != "excluded" or fa in eh_targets}
    live_bounds = set().union(*(bounds[fa] for fa in live))
    n_call_dropped = 0
    for tgt in list(ev):
        sites = ev[tgt].get("call")
        if sites:
            keep = [s for s in sites if s in live_bounds]
            n_call_dropped += len(sites) - len(keep)
            ev[tgt]["call"] = keep
    # session 10 (desktop answer 2026-12-10): the frozen ledger's call graph is call evidence too
    # (0x004bee60, 0x004d7680 are live functions with ledger edges the byte scan missed)
    n_edge = 0
    for src_f, dst, _k in con.execute("SELECT src, dst, kind FROM edges"):
        if src_f in live and in_text(dst) and src_f != dst:
            ev[dst]["edge"].append(src_f)
            n_edge += 1

    # ---- vtables (split) ------------------------------------------------------------------
    if not VTSPLIT.exists():
        sys.exit(f"{VTSPLIT.relative_to(ROOT)} missing: regenerate it with session 4's split (docs/types/README.md)")
    vt_ranges = []
    for row in json.loads(VTSPLIT.read_text()):
        nslots, va = row[1], int(row[2], 16)
        off = pe.get_offset_from_rva(va - base)
        for k in range(nslots):
            tgt = struct.unpack_from("<I", pe.__data__, off + 4 * k)[0]
            if in_text(tgt):
                ev[tgt]["vtable"].append(va + 4 * k)
        vt_ranges.append((va, va + 4 * nslots))
    vt_ranges.sort()

    def in_vt(a):
        i = bisect.bisect_right(vt_ranges, (a, 1 << 40)) - 1
        return i >= 0 and vt_ranges[i][0] <= a < vt_ranges[i][1]

    # ---- other dword tables in .rdata / .data, with their holders --------------------------
    lookalike_ev = {}  # data site -> the structure that holds the dword (owner answer 2026-12-09 (2))

    def byte(va):
        try:
            return pe.__data__[pe.get_offset_from_rva(va - base)]
        except Exception:
            return None

    printable = lambda b: b is not None and (32 <= b < 127 or b in (9, 10, 13))  # noqa: E731
    small_pair = lambda d: d is not None and (d & 0xffff) < 0x100 and (d >> 16) < 0x100  # noqa: E731

    def false_ptr(va):
        """The structure an unheld data dword sits in, if the scan can identify one.

        `:string`: the dword's three low bytes are the tail of a NUL-terminated ASCII string (the
        high byte of every .text address is 0x00, the terminator) that is at least 4 characters
        long and is itself preceded by a NUL (the previous string's terminator or padding), or starts
        on a 4-byte boundary right after a dword that holds a NUL (MSVC aligns strings to 4).
        `:halfwords`: the dword is a pair of 16-bit values below 0x100, and it is one element of an
        array of such pairs with a consistent stride (4 to 24 bytes): at least 4 elements, at least
        3 of them non-zero. Anything else is plain `unknown` (no structure identified)."""
        b = [byte(va + j) for j in range(4)]
        if b[3] == 0 and all(printable(x) for x in b[:3]):
            s = va
            while printable(byte(s - 1)) and va - s < 512:
                s -= 1
            if byte(s - 1) != 0:  # e.g. after the float 1.0f (00 00 80 3f): '?' is printable
                s2 = (s + 3) & ~3  # strings are 4-aligned: start after a dword that holds a NUL
                s = s2 if s2 < va and 0 in [byte(s2 - 4 + j) for j in range(4)] else s
            if va + 3 - s >= 4 and (byte(s - 1) == 0 or (s % 4 == 0 and 0 in [byte(s - 4 + j) for j in range(4)])):
                txt = bytes(byte(x) for x in range(s, va + 3)).decode("ascii", "replace")
                txt = txt if len(txt) <= 40 else "..." + txt[-37:]
                lookalike_ev[va] = f'string 0x{s:08x} "{txt}" (NUL at 0x{va + 3:08x})'
                return ":string"
        d = u32(va)
        if d and small_pair(d):
            for stride in (4, 8, 12, 16, 20, 24):
                lo = hi = 0
                while small_pair(u32(va + (lo - 1) * stride)) and lo > -64:
                    lo -= 1
                while small_pair(u32(va + (hi + 1) * stride)) and hi < 64:
                    hi += 1
                elems = [u32(va + k * stride) for k in range(lo, hi + 1)]
                if len(elems) >= 4 and sum(1 for e in elems if e) >= 3:
                    lookalike_ev[va] = (f"halfword pairs, stride {stride}, {len(elems)} elements "
                                        f"0x{va + lo * stride:08x}..0x{va + hi * stride:08x}")
                    return ":halfwords"
        return ""

    dref_keys = sorted(dref)
    dstore_keys = sorted(dstore)

    def any_in(keys, lo, hi):
        i = bisect.bisect_left(keys, lo)
        return i < len(keys) and keys[i] < hi

    for name in (".rdata", ".data"):
        s = secs.get(name)
        if not s:
            continue
        data = s.get_data()
        sva = base + s.VirtualAddress
        run = []

        def flush():
            kind = "table" if len(run) >= 2 else "dptr"
            lo, hi = run[0][0], run[-1][0] + 4
            if any_in(dstore_keys, lo, hi):
                rh = "vtable"
            elif any_in(dref_keys, lo, hi):
                rh = "callback"
            else:
                rh = "unknown"
            for va, tgt in run:
                ev[tgt][kind].append(va)
                if va not in site_holder:
                    site_holder[va] = (rh if rh != "unknown" else "unknown" + false_ptr(va), None)
            run.clear()
        for k in range(0, len(data) - 3, 4):
            va = sva + k
            tgt = struct.unpack_from("<I", data, k)[0]
            if in_text(tgt) and not in_vt(va):
                if run and (run[-1][0] != va - 4 or (va in site_holder) != (run[-1][0] in site_holder)):
                    flush()
                run.append((va, tgt))
            elif run:
                flush()
        if run:
            flush()

    # ---- switch jump tables -----------------------------------------------------------------
    jtab_owner = {}
    for fa, ta, n in con.execute("SELECT addr, table_addr, n FROM jtables"):
        if in_text(ta):
            for k in range(n or 0):
                if ta + 4 * k + 4 <= t1:
                    tgt = struct.unpack_from("<I", tbytes, ta + 4 * k - t0)[0]
                    if in_text(tgt):
                        ev[tgt]["jtab"].append(ta + 4 * k)
                        jtab_owner[ta + 4 * k] = fa
    run = []
    jt_sites = set()
    for k in range(0, len(tbytes) - 3, 4):
        tgt = struct.unpack_from("<I", tbytes, k)[0]
        if in_text(tgt):
            run.append((t0 + k, tgt))
            continue
        if len(run) >= 3:
            for va, tg in run:
                jt_sites.add(va)
                if va not in ev[tg]["jtab"]:
                    ev[tg]["jtab"].append(va)
        run = []
    jt_sites |= set(jtab_owner)

    # ---- accepted sources -------------------------------------------------------------------
    for f in sorted((ROOT / "src" / "gp4").glob("*/[0-9a-f][0-9a-f][0-9a-f][0-9a-f]/*.cpp")):
        caller = int(f.stem, 16)
        for m in SRC_CALL.finditer(f.read_text(errors="replace")):
            tgt = int(m.group(1) or m.group(2), 16)
            if in_text(tgt):
                ev[tgt]["src"].append(caller)

    # ---- classification -----------------------------------------------------------------------
    def holders(a):
        """holder -> [sites] over a's table/dptr/imm xrefs."""
        h = collections.defaultdict(list)
        for kind in WEAK:
            for site in ev[a].get(kind, []):
                hh = imm_holder.get((a, site), "unknown") if kind == "imm" else site_holder.get(site, ("unknown",))[0]
                h[hh].append(site)
        return h

    def eh_parents(a):
        ps = {site_holder[s][1] for k in ("table", "dptr") for s in ev[a].get(k, []) if s in site_holder
              and site_holder[s][0] in ("seh", "cxx-eh")}
        ps |= {eh_parent[a]} if a in eh_parent else set()
        return sorted(p for p in ps if p is not None)

    def is_lookalike(a):
        """Only unknown:string / unknown:halfwords references, and no other reference of any kind."""
        k = {x for x, v in ev[a].items() if v}
        h = holders(a)
        return bool(h) and set(h) <= LOOKALIKE and k <= {"table", "dptr"}

    def lookalike_str(a):
        return "; ".join(f"0x{s:08x} in {lookalike_ev[s]}" for k in ("table", "dptr")
                         for s in sorted(set(ev[a].get(k, []))) if s in lookalike_ev)

    def preceding(a):
        """(start, end) of the ledger function that starts just below a."""
        i = bisect.bisect_left(starts, a) - 1
        return (funcs[i][0], funcs[i][1]) if i >= 0 else (None, None)

    def internal_label(a):
        """The preceding function p if a is an internal label of p, else None.

        Owner answer 2026-12-09 (3): a start whose only code references are jumps (jmp/jcc, or a case
        of a jump table p owns) from inside p's own extent is an internal label of p, whatever data
        lookalikes (or other unheld data dwords) point at it. Any call, source call, vtable slot,
        pushed/moved immediate, or a callback/vtable/SEH/C++ EH holder rules it out."""
        p, pe = preceding(a)
        if p is None:
            return None
        if any(ev[a].get(x) for x in ("call", "src", "vtable", "imm")) or \
                any(owner(s) != p for s in ev[a].get("edge", [])):
            return None
        if {"vtable", "callback", "seh", "cxx-eh"} & holders(a).keys():
            return None
        lo, hi = p, max(pe, a)
        jumps = set(ev[a].get("tail", [])) | ijmp.get(a, set())
        if any(not (lo <= s < hi) for s in jumps):
            return None
        jt = ev[a].get("jtab", [])
        if any((jtab_owner.get(s) or owner(s)) != p for s in jt):
            return None
        # p's own straight-line code running into a (nested in p's extent, or p's last instruction
        # neither terminal nor a call) is a reference from inside p's extent too (0x005bffa4)
        li = last_insn.get(p)
        runs_in = p in fall_in.get(a, set()) or (pe == a and li is not None and li[1] == a
                                                 and li[0] not in TERMINAL and li[0] != "call")
        return p if (jumps or jt or runs_in) else None

    def entry_class(a):
        """eh stub | internal label | real entry | eh block | data lookalike | undecided | none.

        Owner answers 2026-12-09 (2): C++ EH and SEH blocks are pieces of the parent's extent, never
        functions (an unknown dword next to them does not change that); the pushed `__ehhandler`
        stubs are compiler code. (3): internal labels (internal_label) are absorbed into the
        preceding function."""
        if a in funcinfo:
            return "eh stub"
        if internal_label(a) is not None:
            return "internal label"
        k = {x for x, v in ev[a].items() if v}
        h = holders(a)
        if STRONG & k or {"vtable", "callback"} & h.keys():
            return "real entry"
        if {"seh", "cxx-eh"} & h.keys():
            return "eh block"
        if is_lookalike(a):
            return "data lookalike"
        if h:
            return "undecided"
        return "none"

    def hstr(a):
        h = holders(a)
        return ",".join(sorted(h, key=lambda x: (HOLDERS.index(x.split(":")[0]), x)))

    def block_owners(a):
        own = set()
        for s in ev[a].get("tail", []):
            own.add(owner(s))
        for s in ev[a].get("jtab", []):
            own.add(jtab_owner.get(s) or owner(s))
        own.discard(None)
        return sorted(own)

    def missing_kind(a):
        k = {x for x, v in ev[a].items() if v}
        h = holders(a)
        if a in funcinfo:
            return "eh-stub", f"compiler: eh stub (FuncInfo 0x{funcinfo[a]:08x})"
        if {"call", "edge", "vtable", "src"} & k or "callback" in h or "vtable" in h:
            return "missing-function", ""
        if {"seh", "cxx-eh"} & h.keys():
            return "eh-block", "of " + ",".join(f"0x{p:08x}" for p in eh_parents(a))
        if {"tail", "jtab"} & k:
            return "orphan-block", "grow " + ",".join(f"0x{o:08x}" for o in block_owners(a)[:4])
        if is_lookalike(a):
            return "data-lookalike", lookalike_str(a)
        return "missing-undecided", ""

    OUT.mkdir(parents=True, exist_ok=True)

    def is_candidate(a, kinds):
        return bool(STRONG & kinds.keys()) or a in startset or container(a) is None

    cand = {a for a, k in ev.items() if is_candidate(a, k)}
    fmt = lambda xs, n=4: ",".join(f"0x{x:08x}" for x in sorted(set(xs))[:n]) + (f",+{len(set(xs)) - n}" if len(set(xs)) > n else "")  # noqa: E731
    with open(OUT / "starts-scan.tsv", "w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["start", "sources"] + [f"n_{k}" for k in KINDS] + ["holders", "in_ledger", "inside",
                                                                       "ledger_state", "region", "scope"])
        for a in sorted(cand):
            k = ev[a]
            c = container(a)
            w.writerow([f"0x{a:08x}", ",".join(x for x in KINDS if k.get(x))] + [len(set(k.get(x, []))) for x in KINDS]
                       + [hstr(a), "yes" if a in startset else "no", f"0x{c:08x}" if c else "", state.get(a, ""),
                          region(a), scope(a)])

    upstream = {}
    for ln in UPSTREAM.read_text().splitlines():
        p = ln.split()
        if p and p[0].startswith("0x"):
            upstream[int(p[0], 16)] = p[1] if len(p) > 1 else ""

    rows = []  # kind, addr, related, class, detail, holders, evidence, region, scope, ledger_state

    def ev_str(a, kinds=KINDS):
        out = "; ".join(f"{x}: {fmt(ev[a][x])}" for x in kinds if ev[a].get(x))
        st = lookalike_str(a)
        return out + (f" | structure: {st}" if st else "")

    def srcs(a):
        return ",".join(x for x in KINDS if ev[a].get(x))

    for a in sorted(cand):
        if a in startset:
            continue
        c = container(a)
        if c is None:
            mk, note = missing_kind(a)
            rows.append((mk, a, "", mk.replace("missing-", "").replace("-", " "),
                         f"{srcs(a)}" + (f"; {note}" if note else ""), hstr(a), ev_str(a), region(a), scope(a),
                         state.get(a, "")))
        elif STRONG & ev[a].keys():
            rows.append(("inside", a, f"0x{c:08x}", entry_class(a), srcs(a), hstr(a), ev_str(a), region(a),
                         scope(a), state.get(c, "")))
    for i, (fa, fe, _) in enumerate(funcs[:-1]):
        j = i + 1
        while j < len(funcs) and funcs[j][0] < fe:
            nb = funcs[j][0]
            ec = entry_class(nb)
            rows.append(("inside", nb, f"0x{fa:08x}", ec if ec != "none" else "no xref",
                         f"ledger start inside this extent (end 0x{fe:08x}); " + (srcs(nb) or "no xref"),
                         hstr(nb), ev_str(nb), region(nb), scope(nb), f"{state.get(fa, '')}/{state.get(nb, '')}"))
            j += 1
    nxt = {fa: starts[i + 1] for i, (fa, fe, _) in enumerate(funcs[:-1])}

    def fall_class(nb):
        ec = entry_class(nb)
        if ec == "real entry":
            return "real second entry"
        if ec == "eh block":
            return "eh block of " + ",".join(f"0x{p:08x}" for p in eh_parents(nb))
        if ec == "eh stub":
            return "eh stub"
        if ec == "internal label":
            return "internal label"
        if ec == "undecided":
            return "undecided"
        if ec == "data lookalike":
            return "false start (data lookalike)"
        return "false start"

    fall = {}
    for fa, fe, kind in funcs:
        li = last_insn.get(fa)
        if li and fa in nxt and fe == nxt[fa] and li[1] == fe and li[0] not in TERMINAL:
            nb = nxt[fa]
            if li[0] == "call":
                cls = "ends in call" + (f" 0x{li[3]:08x}" if li[3] else " (indirect)")
            else:
                cls = fall_class(nb)
            fall[fa] = (nb, li[0], cls, li[3] if li[0] == "call" else None)
            rows.append(("fallthrough", fa, f"0x{nb:08x}", cls.split(" 0x")[0], f"last insn {li[0]} at 0x{li[2]:08x}",
                         hstr(nb), ev_str(nb) or "next start: no xref", region(fa), scope(fa),
                         f"{state.get(fa, '')}/{state.get(nb, '')}"))
    for a, st in sorted(upstream.items()):
        if a not in startset:
            c = container(a)
            rows.append(("upstream-only", a, f"0x{c:08x}" if c else "", entry_class(a),
                         f"upstream {st}; scan: {srcs(a) or 'none'}", hstr(a), ev_str(a), region(a), scope(a), st))
    jtab_only = 0
    for fa, fe, kind in funcs:
        ks = {x for x, v in ev[fa].items() if v}
        if not ks:
            rows.append(("ledger-only", fa, "", "no xref", f"kind {kind}", "", "", region(fa), scope(fa),
                         state.get(fa, "")))
        elif ks == {"jtab"}:
            jtab_only += 1
            rows.append(("ledger-only", fa, "", "jtab only", f"kind {kind}; only a jump-table case label",
                         "", ev_str(fa), region(fa), scope(fa), state.get(fa, "")))

    # ---- noreturn proof, then ends-in-call with a callee that can return (owner 2026-12-09 (2)) ----
    nr_rows, proved_nr = noreturn(md, tbytes, t0, t1, in_text, funcs, startset, fend, iat, con, fall, state, scope)
    returns_fall = {}  # caller -> (callee, new class)
    for fa, (nb, mn, cls, tgt) in list(fall.items()):
        if mn == "call" and tgt and tgt not in proved_nr:
            new = "extent to grow" if entry_class(nb) in ("none", "data lookalike", "internal label") \
                else "real second entry"
            returns_fall[fa] = (tgt, new)
            fall[fa] = (nb, mn, f"{new} (callee 0x{tgt:08x} can return)", tgt)
    # owner answer 2026-12-09 (3): an indirect call returns, unless its target resolves to a noreturn
    # import (`call [__imp_ExitProcess]`); `call [reg+d]` slots are not resolved statically.
    indirect_fall = {}  # caller -> (operand, new class, note)
    for fa, (nb, mn, cls, tgt) in list(fall.items()):
        if mn == "call" and not tgt:
            a = last_insn[fa][2]
            ins = next(md.disasm(tbytes[a - t0:a - t0 + 16], a))
            op = ins.operands[0] if ins.operands else None
            nm = None
            if op is not None and op.type == x86.X86_OP_MEM and not op.mem.base and not op.mem.index:
                nm = iat.get(op.mem.disp & 0xffffffff)
            if nm in NORETURN_IMPORTS:
                fall[fa] = (nb, mn, f"ends in call (indirect, noreturn import {nm})", None)
                indirect_fall[fa] = (ins.op_str, "ends in call", f"`call {ins.op_str}`: {nm} is noreturn")
                continue
            new = "extent to grow" if entry_class(nb) in ("none", "data lookalike", "internal label") \
                else "real second entry"
            how = f"import {nm}" if nm else ("a vtable or pointer slot, not resolved" if op is not None
                                             and op.type == x86.X86_OP_MEM else "a register")
            indirect_fall[fa] = (ins.op_str, new, f"`call {ins.op_str}` ({how}): an indirect call returns")
            fall[fa] = (nb, mn, f"{new} (indirect call returns)", None)
    # owner answer 2026-12-09 (5): a "fall-through" from code that follows a `ret` and has no
    # reference of any kind is unreachable filler, not a fall-through (0x004679e7, 0x00495a66)
    filler_fall = {}  # caller -> evidence
    for fa, (nb, mn, cls, tgt) in list(fall.items()):
        p, _pe = preceding(fa)
        lp = last_insn.get(p) if p is not None else None
        if lp is None or lp[0] not in ("ret", "retf") or lp[1] > fa:
            continue
        if any(ev[fa].values()) or holders(fa) or fa in ijmp or fall_in.get(fa):
            continue
        filler_fall[fa] = (f"unreachable filler 0x{lp[1]:08x}-0x{nb:08x}: follows the `ret` at 0x{lp[2]:08x} "
                           f"of 0x{p:08x}; 0x{fa:08x} has no reference of any kind")
        fall[fa] = (nb, mn, "not a fall-through (unreachable filler)", None)
    for i, r in enumerate(rows):
        if r[0] == "fallthrough" and r[1] in filler_fall:
            rows[i] = r[:3] + ("not a fall-through (unreachable filler)", r[4] + "; " + filler_fall[r[1]]) + r[5:]
        elif r[0] == "fallthrough" and r[1] in returns_fall:
            tgt, new = returns_fall[r[1]]
            rows[i] = r[:3] + (new, r[4] + f"; callee 0x{tgt:08x} not proved noreturn: the call returns") + r[5:]
        elif r[0] == "fallthrough" and r[1] in indirect_fall:
            _, new, note = indirect_fall[r[1]]
            rows[i] = r[:3] + (new, r[4] + "; " + note) + r[5:]

    order = {k: i for i, k in enumerate(["missing-function", "eh-stub", "eh-block", "orphan-block",
                                         "data-lookalike", "missing-undecided", "inside", "fallthrough",
                                         "upstream-only", "ledger-only"])}
    rows.sort(key=lambda r: (order[r[0]], r[1]))
    with open(OUT / "disagreements.tsv", "w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["kind", "addr", "related", "class", "detail", "holders", "evidence", "region", "scope",
                    "ledger_state"])
        for r in rows:
            w.writerow([r[0], f"0x{r[1]:08x}"] + list(r[2:]))

    # ---- noreturn candidates ------------------------------------------------------------------
    with open(OUT / "noreturn-candidates.tsv", "w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["group", "callee", "n_fallthrough", "callers", "proof_or_reason", "callee_state", "scope"])
        for r in nr_rows:
            w.writerow(r)

    # ---- upstream-only ----------------------------------------------------------------------------
    up_rows = []
    for a, st in sorted(upstream.items()):
        if a in startset:
            continue
        if not in_text(a):
            look = "data (" + next((n for s, e, n in dsecs if s <= a < e), "outside the image") + ")"
        elif a in jt_sites:
            look = "data in .text (jump-table entry)"
        else:
            ins = next(md.disasm(tbytes[a - t0:a - t0 + 16], a), None)
            look = "padding" if ins is None or is_pad(ins) else f"code ({ins.mnemonic} {ins.op_str})".strip()
        c = container(a)
        cov = f"0x{c:08x} ({fkind.get(c)}, {state.get(c, '')}, end 0x{fend[c]:08x})" if c else "no"
        up_rows.append([f"0x{a:08x}", st, look, srcs(a) or "none", hstr(a), entry_class(a), cov, region(a),
                        scope(a)])
    with open(OUT / "upstream-only.tsv", "w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["addr", "upstream_state", "looks_like", "scan_sources", "holders", "entry_class",
                    "covered_by_extent", "region", "scope"])
        w.writerows(up_rows)

    # ---- proposed actions for the desktop (nothing is applied here) ---------------------------------
    acts = {}  # (action, addr) -> row
    # session 11/13: a start that is a live function now (progress/functions.tsv + ledger.txt, via
    # tools/laptop_freshness.py) is not proposed for absorbing
    live_now = laptop_freshness.live_now()
    dropped_live = []

    def act(action, a, target, conf, evidence, cmd, sc=None):
        """sc: scope override. EH funclets and __ehhandler stubs sit in .text$x at the end of the
        image (R6), but they belong to their parent, so they take the parent's scope."""
        key = (action, a)
        if action == "absorb-start" and live_now.get(a) not in (None, "excluded"):
            if a not in dropped_live:
                dropped_live.append(a)
            return
        if key not in acts:
            led = f"ledger: {state[a]}/{fkind.get(a)}; " if a in state else ""
            if a in MISDECODE:        # owner answer 2026-12-09 (4), A2: weak, with the byte evidence
                conf, evidence = "weak", evidence + "; " + MISDECODE[a]
            acts[key] = [action, f"0x{a:08x}", target, sc or scope(a), conf, led + evidence, cmd]

    def strong_ev(a):
        return bool({"call", "edge", "vtable", "src"} & {x for x, v in ev[a].items() if v})

    def absorb_cmd(a, into, why):
        pre = ("# accepted: `work exclude` leaves accepted rows alone, so the desktop rules on this one first; "
               if state.get(a, "").startswith("accepted") else "")
        return (pre + f"python -m gp4re work exclude 0x{a:08x} --kind data --why '{why}' && "
                f"python tools/reextent.py --apply 0x{into:08x}")

    def chunk_cmd(a, p):
        return (f"no tool: record 0x{a:08x} as a non-contiguous chunk of 0x{p:08x} (reextent follows control "
                f"flow and never reaches a funclet; gp4re has no chunk table)")

    for fa, _, kind in funcs:  # ledger starts that are compiler stubs or EH blocks, wherever they sit
        ec = entry_class(fa)
        if ec == "eh stub" and kind != "compiler":
            act("exclude-compiler", fa, "", "proved",
                f"`mov eax, 0x{funcinfo[fa]:08x}` (FuncInfo, magic 0x19930520) then `jmp`: the __ehhandler stub "
                f"pushed by 0x{eh_parent[fa]:08x}" if fa in eh_parent else f"FuncInfo 0x{funcinfo[fa]:08x} stub",
                f"python -m gp4re work exclude 0x{fa:08x} --kind compiler --why 'compiler: eh stub'",
                scope(eh_parent[fa]) if fa in eh_parent else None)
        elif ec == "eh block" and eh_parents(fa):
            p = eh_parents(fa)[0]
            act("merge-eh-block", fa, f"0x{p:08x}", "strong", f"ledger start held only by {hstr(fa)}; {ev_str(fa)}",
                chunk_cmd(fa, p), scope(p))
    for r in nr_rows:
        if r[0] == "candidate":
            t = int(r[1], 16)
            act("mark-noreturn", t, "", "proved", f"{r[4]}; {r[2]} fall-throughs end in a call to it",
                "no tool: needs a noreturn override for the analyzer (gp4re/analyze.py pass 2), then re-extent")
    for r in rows:
        kind, a, rel, cls = r[0], r[1], r[2], r[3]
        relv = int(rel, 16) if rel else None
        if kind == "missing-function":
            act("add-start", a, "", "strong" if strong_ev(a) else "weak", r[6],
                f"python tools/add_starts.py --why 'L3: {r[4]}' 0x{a:08x}")
        elif kind == "eh-block":
            ps = eh_parents(a)
            if ps:
                act("merge-eh-block", a, f"0x{ps[0]:08x}", "strong", f"{r[5]}: {r[6]}",
                    chunk_cmd(a, ps[0]), scope(ps[0]))
        elif kind == "orphan-block":
            own = block_owners(a)
            if own:
                act("grow-extent", a, ",".join(f"0x{o:08x}" for o in own[:4]),
                    "strong" if len(own) == 1 else "weak", r[6],
                    " && ".join(f"python tools/reextent.py --force --apply 0x{o:08x}" for o in own[:4]))
        elif kind == "inside":
            if a in startset:
                if cls == "real entry":
                    act("register-second-entry", a, rel, "strong" if strong_ev(a) else "weak", r[6],
                        "no tool: second-entry modelling rule pending (REQUESTS 2026-12-07)")
                elif cls in ("no xref", "data lookalike"):
                    act("absorb-start", a, rel, "strong", r[6] or "no xref of any kind",
                        absorb_cmd(a, relv, f"L3: {cls} inside 0x{relv:08x}"))
                elif cls == "internal label":
                    p = internal_label(a)
                    act("absorb-start", a, f"0x{p:08x}", "strong",
                        f"internal label: only jumps from inside 0x{p:08x}'s extent; {r[6]}",
                        absorb_cmd(a, p, f"L3: internal label of 0x{p:08x}"))
            elif cls == "real entry" and strong_ev(a):
                act("add-start", a, rel, "strong", r[6],
                    f"python tools/add_starts.py --why 'L3: entry inside 0x{relv:08x}' 0x{a:08x} && "
                    f"python tools/reextent.py --force --apply 0x{relv:08x}")
        elif kind == "fallthrough":
            nb = relv
            if cls == "real second entry":
                act("register-second-entry", nb, f"0x{a:08x}", "strong" if strong_ev(nb) else "weak",
                    f"{r[4]}; {r[6]}", "no tool: second-entry modelling rule pending (REQUESTS 2026-12-07)")
            elif cls in ("false start", "false start (data lookalike)", "internal label"):
                act("absorb-start", nb, f"0x{a:08x}", "strong", f"{cls}; {r[4]}; {r[6]}",
                    absorb_cmd(nb, a, f"L3: {cls}, fall-through of 0x{a:08x}"))
            elif cls == "extent to grow":
                act("grow-extent", nb, f"0x{a:08x}", "strong", f"{r[4]}; next start: {r[6]}",
                    absorb_cmd(nb, a, f"L3: fall-through of 0x{a:08x}, callee returns"))
            elif cls == "eh block" and eh_parents(nb):
                p = eh_parents(nb)[0]
                act("merge-eh-block", nb, f"0x{p:08x}", "strong", f"{r[4]}; {r[6]}",
                    chunk_cmd(nb, p), scope(p))
    ACT_ORDER = ["exclude-compiler", "mark-noreturn", "add-start", "absorb-start", "merge-eh-block", "grow-extent",
                 "register-second-entry"]
    CONF = ["proved", "strong", "weak"]
    act_rows = sorted(acts.values(), key=lambda x: (x[3] != "game", ACT_ORDER.index(x[0]), CONF.index(x[4]), x[1]))
    with open(OUT / "proposed-actions.tsv", "w") as fh:  # plain tabs, no CSV quoting: commands paste as is
        for r in [["action", "addr", "target", "scope", "confidence", "evidence", "command"]] + act_rows:
            fh.write("\t".join(str(x).replace("\t", " ") for x in r) + "\n")
    act_cnt = {s: {a: dict(sorted(collections.Counter(x[4] for x in act_rows if x[3] == s and x[0] == a).items()))
                   for a in ACT_ORDER if any(x[3] == s and x[0] == a for x in act_rows)} for s in ("game", "library")}
    stubs = {"total": len(funcinfo), "pushed": len(eh_parent), "ledger_starts": sum(1 for f in funcinfo if f in startset),
             "ledger_compiler": sum(1 for f in funcinfo if fkind.get(f) == "compiler")}

    # ---- summary ------------------------------------------------------------------------------------
    def by_scope(rs, key):
        out = {"game": collections.Counter(), "library": collections.Counter()}
        for r in rs:
            out[r[8]][key(r)] += 1
        return {s: dict(sorted(c.items())) for s, c in out.items()}

    hold_cnt = collections.Counter()
    for (tgt, site), h in imm_holder.items():
        hold_cnt[("imm", h)] += 1
    for site, (h, _) in site_holder.items():
        hold_cnt[("data", h)] += 1
    summary = {
        "absorb_dropped_live_on_desktop": [f"0x{a:08x}" for a in sorted(dropped_live)],
        "candidates": len(cand),
        "kinds": by_scope(rows, lambda r: r[0]),
        "per_region": {f"{k}|{r}": n for (k, r), n in sorted(collections.Counter((r[0], r[7]) for r in rows).items())},
        "fallthrough": by_scope([r for r in rows if r[0] == "fallthrough"], lambda r: r[3]),
        "inside_class": by_scope([r for r in rows if r[0] == "inside"], lambda r: r[3]),
        "holders_found": {f"{a}|{h}": n for (a, h), n in sorted(hold_cnt.items())},
        "seh_scope_tables": len(seh_tables), "seh_entries": n_seh_entries,
        "cxx_eh_funcinfo": len(funcinfo), "cxx_eh_parents": len(set(eh_parent.values())),
        "cxx_eh_funclet_sites": n_eh_funclets,
        "upstream_only": {"total": len(up_rows),
                          "looks_like": dict(collections.Counter(r[2].split(" (")[0] for r in up_rows)),
                          "covered": sum(1 for r in up_rows if r[6] != "no"),
                          "entry_class": dict(collections.Counter(r[5] for r in up_rows)),
                          "scope": dict(collections.Counter(r[8] for r in up_rows))},
        "noreturn": dict(collections.Counter(r[0] for r in nr_rows)),
        "ledger_jtab_only": jtab_only, "noncontiguous_extents": n_chunked,
        "lookalike_sites": dict(collections.Counter(v.split(",")[0].split(" ")[0] for v in lookalike_ev.values())),
        "eh_stubs": stubs, "proposed_actions": act_cnt,
    }
    summary["call_sites_dropped_not_live_boundary"] = n_call_dropped
    summary["ledger_edges_used"] = n_edge
    summary["unreachable_filler"] = {"total": len(filler_fall),
                                     "game": sum(1 for fa in filler_fall if scope(fa) == "game"),
                                     "rows": [f"0x{fa:08x}" for fa in sorted(filler_fall)]}
    (OUT / "starts-scan-summary.json").write_text(json.dumps(summary, indent=1) + "\n")

    # ---- the 14 cases ---------------------------------------------------------------------------------
    lines = ["# The 14 fall-through cases of REQUESTS.md (2026-12-07)", "",
             "Generated by `tools/laptop_starts_scan.py` (deterministic; holder rule of session 6, owner",
             "answers of 2026-12-09 (2)). **false start**: the next start has no xref at all beyond the",
             "fall-through, so the desktop could absorb it. **false start (data lookalike)**: its only",
             "references are dwords inside a structure the scan identified (a NUL-terminated string, or an",
             "array of 16-bit pairs with a consistent stride), named in the last column. **real second",
             "entry**: the next start also has a call, tail jump, vtable slot or source call, or a data",
             "pointer held by a vtable or callback structure. **eh block**: reached only through SEH",
             "scope-table or C++ EH entries, so it is a piece of the named parent. **extent to grow** /",
             "**real second entry (callee can return)**: the function ends in a call whose callee is not",
             "proved noreturn, so it runs on into the next start. **undecided**: only data pointers in no",
             "identified structure. Recommendations only: the desktop rules.",
             "", "| function | ledger state | next start | state | last insn | class | holders | xrefs of the next start |",
             "|---|---|---|---|---|---|---|---|"]
    for fa in FALL14:
        i = bisect.bisect_left(starts, fa)
        if fa in fall:
            nb, mn, cls, _ = fall[fa]
        else:
            nb = starts[i + 1] if i + 1 < len(starts) else 0
            li = last_insn.get(fa, ("?", 0))
            kind2 = fall_class(nb)
            if funcs[i][1] > nb:
                mn, cls = "(extended)", f"{kind2}; the frozen extent already runs past it (end 0x{funcs[i][1]:08x})"
            else:
                mn, cls = li[0], f"not a fall-through: ends in `{li[0]}`; next start: {kind2}"
        lines.append(f"| 0x{fa:08x} | {state.get(fa, '')} | 0x{nb:08x} | {state.get(nb, '')} | `{mn}` | **{cls}** | "
                     f"{hstr(nb) or '-'} | {ev_str(nb) or 'none'} |")
    pat = r"unreachable filler|internal label|real second entry|extent to grow|ends in call \(indirect\)|false start \(data lookalike\)|false start|ends in call|eh block|eh stub|undecided"
    c14 = collections.Counter(re.search(pat, ln).group(0) for ln in lines if ln.startswith("| 0x"))
    fall_cls = collections.Counter(re.split(r" 0x| \(callee| \(indirect call", v[2])[0] for v in fall.values())
    lines += ["", f"Of the 14: {dict(c14)}.", "",
              f"Across every `fallthrough` row of `disagreements.tsv` ({len(fall)}): {dict(fall_cls)}; game only: "
              f"{summary['fallthrough']['game']}.", ""]
    (OUT / "fallthrough-14.md").write_text("\n".join(lines))
    print(json.dumps({k: summary[k] for k in ("kinds", "fallthrough", "inside_class", "holders_found", "noreturn",
                                              "lookalike_sites", "eh_stubs", "proposed_actions")}, indent=1))
    return 0


# Second entries whose fall-through ends in `call far [esi-0x3d]` (FF 5E C3; C3 is `ret`): possible
# misdecoding, checked byte by byte in docs/t3/misdecode-candidates.md (owner answer 2026-12-09 (4)).
MISDECODE = {
    0x004679f0: "possible misdecode (docs/t3/misdecode-candidates.md): previous start 0x004679e7 follows a ret "
                "and has no reference; nothing targets the FF 5E C3 bytes; 0x004679f0 has its own entry (imm 0x00467355)",
    0x00495a70: "possible misdecode (docs/t3/misdecode-candidates.md): previous start 0x00495a66 follows a ret, "
                "decodes as sti/dec junk and has no reference; nothing targets the FF 5E C3 bytes; 0x00495a70 has "
                "its own entry (imm 0x00496e91)",
}

def noreturn(md, tbytes, t0, t1, in_text, funcs, startset, fend, iat, con, fall, state, scope):
    """Bottom-up noreturn proof for the callees of the "ends in call" fall-throughs.

    A function is proved noreturn when every path from its entry (recursive descent: both arms of a
    jcc, direct jumps, the ledger's jump tables) ends in a call to an already proved function or a
    noreturn import (ExitProcess-style), an int3/hlt, or a jump to itself. A `ret`, an indirect jump
    with no known table, or a tail jump to an unproved function leaves it unproved. The proof runs
    to a fixed point over every ledger function, re-checking the callers of each newly proved one.
    """
    jt = collections.defaultdict(list)
    for fa, ta, n in con.execute("SELECT addr, table_addr, n FROM jtables"):
        for k in range(n or 0):
            if in_text(ta + 4 * k):
                v = struct.unpack_from("<I", tbytes, ta + 4 * k - t0)[0]
                if in_text(v):
                    jt[ta].append(v)

    def imp(ins):
        op = ins.operands[0] if ins.operands else None
        if op is not None and op.type == x86.X86_OP_MEM and not op.mem.base and not op.mem.index:
            return iat.get(op.mem.disp & 0xffffffff, "?import")
        return None

    def analyse(f, proved):
        """-> (verdict, ends, calls, reason); ends = proved callees/imports the paths end in."""
        seen, work, ends, calls = set(), [f], set(), set()
        while work:
            a = work.pop()
            while True:
                if a in seen or not in_text(a):
                    break
                seen.add(a)
                if len(seen) > 20000:
                    return "unproved", ends, calls, "too large"
                ins = next(md.disasm(tbytes[a - t0:a - t0 + 16], a), None)
                if ins is None or ins.id == 0:
                    return "unproved", ends, calls, f"undecodable at 0x{a:08x}"
                m = ins.mnemonic
                nxt = a + ins.size
                if m in ("ret", "retf", "iret", "iretd"):
                    return "unproved", ends, calls, f"ret at 0x{a:08x}"
                if m in ("int3", "hlt", "ud2"):
                    ends.add(m)
                    break
                if m == "call":
                    op = ins.operands[0]
                    if op.type == x86.X86_OP_IMM:
                        t = op.imm & 0xffffffff
                        calls.add(t)
                        if t in proved:
                            ends.add(f"0x{t:08x}")
                            break
                    else:
                        nm = imp(ins)
                        if nm in NORETURN_IMPORTS:
                            ends.add(nm)
                            break
                    a = nxt
                    continue
                if m == "jmp":
                    op = ins.operands[0]
                    if op.type == x86.X86_OP_IMM:
                        t = op.imm & 0xffffffff
                        if t == a:
                            ends.add("jmp $")
                            break
                        if t in startset and t != f and not (f <= t < fend.get(f, f)):
                            calls.add(t)
                            if t in proved:
                                ends.add(f"0x{t:08x}")
                                break
                            return "unproved", ends, calls, f"tail jump to unproved 0x{t:08x} at 0x{a:08x}"
                        a = t
                        continue
                    nm = imp(ins)
                    if nm:
                        if nm in NORETURN_IMPORTS:
                            ends.add(nm)
                            break
                        return "unproved", ends, calls, f"tail jump to import {nm} at 0x{a:08x}"
                    if op.type == x86.X86_OP_MEM and op.mem.disp and (op.mem.disp & 0xffffffff) in jt:
                        work.extend(jt[op.mem.disp & 0xffffffff])
                        break
                    return "unproved", ends, calls, f"indirect jump at 0x{a:08x}"
                if x86.X86_GRP_JUMP in ins.groups and ins.operands and ins.operands[0].type == x86.X86_OP_IMM:
                    work.append(ins.operands[0].imm & 0xffffffff)  # jcc, loop, jecxz
                a = nxt
        return ("noreturn" if ends else "unproved"), ends, calls, "" if ends else "no path end found"

    proved = {}  # f -> ends
    info = {}
    callers_of = collections.defaultdict(set)
    todo = [fa for fa, _, _ in funcs]
    while todo:
        nxt_todo = set()
        for f in todo:
            if f in proved:
                continue
            v, ends, calls, reason = analyse(f, proved)
            info[f] = reason
            for c in calls:
                callers_of[c].add(f)
            if v == "noreturn":
                proved[f] = ends
                nxt_todo |= callers_of[f]
        todo = sorted(nxt_todo - proved.keys())

    def chain(f, depth=0):
        ends = sorted(proved[f])
        if depth > 6:
            return "..."
        parts = []
        for e in ends[:2]:
            if e.startswith("0x") and int(e, 16) in proved:
                parts.append(f"{e} -> {chain(int(e, 16), depth + 1)}" if depth < 6 else e)
            else:
                parts.append(e)
        s = " | ".join(parts) + (f" | +{len(ends) - 2}" if len(ends) > 2 else "")
        return s if len(ends) == 1 else f"({s})"

    by_callee = collections.defaultdict(list)
    for fa, (nb, mn, cls, tgt) in fall.items():
        if mn == "call" and tgt:
            by_callee[tgt].append(fa)
    rows = []
    for t, cs in sorted(by_callee.items(), key=lambda kv: (kv[0] not in proved, kv[0])):
        ok = t in proved
        rows.append(["candidate" if ok else "unproved", f"0x{t:08x}", len(cs), ",".join(f"0x{c:08x}" for c in sorted(cs)),
                     f"0x{t:08x} -> {chain(t)}" if ok else info.get(t, "not a ledger function"), state.get(t, ""),
                     scope(t)])
    return rows, set(proved)


if __name__ == "__main__":
    sys.exit(main())
