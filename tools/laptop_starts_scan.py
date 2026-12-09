#!/usr/bin/env python3
"""Function-boundary evidence for GP4.exe (laptop L3, one of C4's three sources). Read-only.

Reads Grand-Prix-4/GP4.exe (pefile + capstone; nothing is copied into git), the frozen laptop
ledger (`?mode=ro`), the split vtables (build/types/classes/_vtables_split.json), the accepted
sources and the committed upstream snapshot progress/ledger.txt. Writes, under docs/t3/:

  starts-scan.tsv     every candidate start: sources, xref counts per kind, the ledger function
                      that contains it (if it falls inside one), ledger state
  disagreements.tsv   one row per case, kind = missing | inside | fallthrough | upstream-only |
                      ledger-only, with evidence addresses
  fallthrough-14.md   the 14 fall-through cases of docs/laptop/REQUESTS.md (2026-12-07), classified
                      false start / real second entry, plus the same counts over every fallthrough row

Sources of a candidate start (strongest first):
  call    direct `call rel32` targets, from every ledger extent
  tail    `jmp`/`jcc` targets outside the jumping function's extent (tail calls)
  vtable  slots of the 196 split vtables
  src     original-address calls written into accepted sources (AGENTS.md rule 6)
  table   dwords in .rdata/.data pointing into .text, in runs of two or more (callback and
          dispatch tables; weaker than vtables), vtable ranges excluded
  dptr    a single such dword (a function-pointer global; weakest)
  imm     an immediate operand (push/mov imm32) equal to an address in .text, from ledger extents
  jtab    an entry of a switch jump table (the ledger's jtables, or a run of three or more aligned
          .text dwords pointing into .text): a case label, evidence against a start

Extents: where a function's end_addr exceeds addr + size (its farthest chunk lies elsewhere), the
contiguous extent [addr, addr + size) is used. Disassembly runs one ledger extent at a time (all kinds, library included, so library calls into
game code count); bytes outside every extent are not swept. The scan is deterministic and costs
no model tokens; it streams its rows and keeps memory to the image plus the per-address counters.

    python tools/laptop_starts_scan.py            # about 90 s; peak RSS about 600 MB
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
KINDS = ["call", "tail", "vtable", "src", "table", "dptr", "imm", "jtab"]
STRONG = {"call", "tail", "vtable", "src"}
FALL14 = [0x005b4bd0, 0x005b4cc0, 0x005b4e30, 0x005c0050, 0x005bd760, 0x005bd9c0, 0x005bff30,
          0x005c5150, 0x005cd420, 0x005cd4d0, 0x005ced00, 0x005d2af0, 0x005d4910, 0x005d6fe0]
SRC_CALL = re.compile(r"(?:cdecl_|thiscall_|stdcall_|fastcall_)\s*<\s*(0x[0-9a-fA-F]+)|call_regs\s*\(\s*(0x[0-9a-fA-F]+)")
TERMINAL = {"ret", "retf", "jmp", "ljmp", "hlt", "ud2"}
PAD_RE = re.compile(r"^(\w+), (?:dword ptr )?\[\1(?: \+ 0)?\]$")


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
    base = pe.OPTIONAL_HEADER.ImageBase
    secs = {s.Name.rstrip(b"\0").decode(): s for s in pe.sections}
    text = secs[".text"]
    t0, t1 = base + text.VirtualAddress, base + text.VirtualAddress + text.Misc_VirtualSize
    tbytes = text.get_data()
    in_text = lambda a: t0 <= a < t1  # noqa: E731

    con = sqlite3.connect(f"file:{LEDGER}?mode=ro", uri=True)
    # end_addr is the end of a function's farthest chunk; where it exceeds addr + size the function
    # is not contiguous, and the scan uses its contiguous extent [addr, addr + size)
    raw = sorted(con.execute("SELECT addr, end_addr, size, kind FROM functions"))
    n_chunked = sum(1 for a, e, s, _ in raw if s and e - a > s)
    funcs = [(a, a + s if s and e - a > s else e, k) for a, e, s, k in raw]
    starts = [f[0] for f in funcs]
    startset = set(starts)
    state = dict(con.execute("SELECT addr, state FROM ledger"))
    regions = sorted(con.execute("SELECT start, end_addr, label FROM regions"))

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

    ev = collections.defaultdict(lambda: collections.defaultdict(list))  # target -> kind -> [from]

    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    md.skipdata = True
    last_insn = {}  # func -> (mnemonic, end)
    for fa, fe, _ in funcs:
        if not (in_text(fa) and fa < fe <= t1):
            continue
        code = tbytes[fa - t0:fe - t0]
        last = None
        end_seen = fa
        for ins in md.disasm(code, fa):
            end_seen = ins.address + ins.size
            if not is_pad(ins):
                last = ins
            if ins.id == 0:  # skipdata
                continue
            g = ins.groups
            ops = ins.operands
            if (x86.X86_GRP_CALL in g or x86.X86_GRP_JUMP in g) and ops and ops[0].type == x86.X86_OP_IMM:
                tgt = ops[0].imm & 0xffffffff
                if x86.X86_GRP_CALL in g:
                    if in_text(tgt):
                        ev[tgt]["call"].append(ins.address)
                elif not (fa <= tgt < fe) and in_text(tgt):
                    ev[tgt]["tail"].append(ins.address)
                continue
            if ins.mnemonic in ("push", "mov") and ops:
                for op in ops:
                    if op.type == x86.X86_OP_IMM and op.size == 4 and in_text(op.imm & 0xffffffff):
                        ev[op.imm & 0xffffffff]["imm"].append(ins.address)
        if last is not None:
            tgt = last.operands[0].imm & 0xffffffff if (last.mnemonic == "call" and last.operands
                                                        and last.operands[0].type == x86.X86_OP_IMM) else None
            # (last real mnemonic, end of decoding, address of the last real insn, direct call target)
            last_insn[fa] = (last.mnemonic, end_seen, last.address, tgt)

    # vtables (split)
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

    # other dword tables in .rdata / .data
    for name in (".rdata", ".data"):
        s = secs.get(name)
        if not s:
            continue
        data = s.get_data()
        sva = base + s.VirtualAddress
        run = []

        def flush():
            kind = "table" if len(run) >= 2 else "dptr"
            for va, tgt in run:
                ev[tgt][kind].append(va)
            run.clear()
        for k in range(0, len(data) - 3, 4):
            va = sva + k
            tgt = struct.unpack_from("<I", data, k)[0]
            if in_text(tgt) and not in_vt(va):
                if run and run[-1][0] != va - 4:
                    flush()
                run.append((va, tgt))
            elif run:
                flush()
        if run:
            flush()

    # switch jump tables: the ledger's jtables, and runs of >= 3 aligned .text dwords into .text
    for ta, n in con.execute("SELECT table_addr, n FROM jtables"):
        if in_text(ta):
            for k in range(n or 0):
                if ta + 4 * k + 4 <= t1:
                    tgt = struct.unpack_from("<I", tbytes, ta + 4 * k - t0)[0]
                    if in_text(tgt):
                        ev[tgt]["jtab"].append(ta + 4 * k)
    run = []
    for k in range(0, len(tbytes) - 3, 4):
        tgt = struct.unpack_from("<I", tbytes, k)[0]
        if in_text(tgt):
            run.append((t0 + k, tgt))
            continue
        if len(run) >= 3:
            for va, tg in run:
                if va not in ev[tg]["jtab"]:
                    ev[tg]["jtab"].append(va)
        run = []

    # accepted sources
    for f in sorted((ROOT / "src" / "gp4").glob("*/[0-9a-f][0-9a-f][0-9a-f][0-9a-f]/*.cpp")):
        caller = int(f.stem, 16)
        for m in SRC_CALL.finditer(f.read_text(errors="replace")):
            tgt = int(m.group(1) or m.group(2), 16)
            if in_text(tgt):
                ev[tgt]["src"].append(caller)

    # A start candidate is any target with a strong source, or a table/dptr/imm target that is a
    # ledger start or lies in no extent (imm/table values that land mid-function are mostly data
    # such as jump-table entries and are not starts).
    def is_candidate(a, kinds):
        return bool(STRONG & kinds.keys()) or a in startset or container(a) is None

    OUT.mkdir(parents=True, exist_ok=True)
    cand = {a for a, k in ev.items() if is_candidate(a, k)}
    fmt = lambda xs, n=4: ",".join(f"0x{x:08x}" for x in sorted(set(xs))[:n]) + (f",+{len(set(xs)) - n}" if len(set(xs)) > n else "")  # noqa: E731
    with open(OUT / "starts-scan.tsv", "w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["start", "sources"] + [f"n_{k}" for k in KINDS] + ["in_ledger", "inside", "ledger_state", "region"])
        for a in sorted(cand):
            k = ev[a]
            c = container(a)
            w.writerow([f"0x{a:08x}", ",".join(x for x in KINDS if k.get(x))] + [len(set(k.get(x, []))) for x in KINDS]
                       + ["yes" if a in startset else "no", f"0x{c:08x}" if c else "", state.get(a, ""), region(a)])

    upstream = {}
    for ln in UPSTREAM.read_text().splitlines():
        p = ln.split()
        if p and p[0].startswith("0x"):
            upstream[int(p[0], 16)] = p[1] if len(p) > 1 else ""

    rows = []

    def ev_str(a, kinds=KINDS):
        return "; ".join(f"{x}: {fmt(ev[a][x])}" for x in kinds if ev[a].get(x))

    for a in sorted(cand):
        if a in startset:
            continue
        c = container(a)
        k = ev[a]
        if c is None:
            rows.append(("missing", a, "", ",".join(x for x in KINDS if k.get(x)), ev_str(a), region(a), state.get(a, "")))
        elif STRONG & k.keys():
            rows.append(("inside", a, f"0x{c:08x}", ",".join(x for x in KINDS if k.get(x)), ev_str(a), region(a),
                         state.get(c, "")))
    # ledger starts that lie inside the previous function's extent (an extent runs past a start)
    for i, (fa, fe, _) in enumerate(funcs[:-1]):
        j = i + 1
        while j < len(funcs) and funcs[j][0] < fe:
            nb = funcs[j][0]
            k = {x for x, v in ev[nb].items() if v}
            rows.append(("inside", nb, f"0x{fa:08x}", "ledger start inside this extent (end "
                         f"0x{fe:08x}); " + (",".join(x for x in KINDS if x in k) or "no xref"),
                         ev_str(nb), region(nb), f"{state.get(fa, '')}/{state.get(nb, '')}"))
            j += 1
    nxt = {fa: starts[i + 1] for i, (fa, fe, _) in enumerate(funcs[:-1])}
    fall = {}
    for fa, fe, kind in funcs:
        li = last_insn.get(fa)
        if li and fa in nxt and fe == nxt[fa] and li[1] == fe and li[0] not in TERMINAL:
            nb = nxt[fa]
            other = {x: v for x, v in ev[nb].items() if v}
            real = bool(STRONG & other.keys())
            if li[0] == "call":  # most likely a callee that never returns; not a real fall-through
                cls = "ends in call" + (f" 0x{li[3]:08x}" if li[3] else "")
            else:
                cls = "real second entry" if real else "false start"
            fall[fa] = (nb, li[0], cls)
            rows.append(("fallthrough", fa, f"0x{nb:08x}", f"last insn {li[0]} at 0x{li[2]:08x}; {cls}",
                         ev_str(nb) or "next start: no xref", region(fa), f"{state.get(fa, '')}/{state.get(nb, '')}"))
    for a, st in sorted(upstream.items()):
        if a not in startset:
            found = "scan: " + (",".join(x for x in KINDS if ev[a].get(x)) or "none")
            c = container(a)
            rows.append(("upstream-only", a, f"0x{c:08x}" if c else "", f"upstream {st}; {found}", ev_str(a),
                         region(a), st))
    jtab_only = 0
    for fa, fe, kind in funcs:
        ks = {x for x, v in ev[fa].items() if v}
        if not ks:
            rows.append(("ledger-only", fa, "", f"kind {kind}; no xref of any kind", "", region(fa), state.get(fa, "")))
        elif ks == {"jtab"}:
            jtab_only += 1
            rows.append(("ledger-only", fa, "", f"kind {kind}; only a jump-table case label (jtab)", ev_str(fa),
                         region(fa), state.get(fa, "")))

    order = {k: i for i, k in enumerate(["missing", "inside", "fallthrough", "upstream-only", "ledger-only"])}
    rows.sort(key=lambda r: (order[r[0]], r[1]))
    with open(OUT / "disagreements.tsv", "w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["kind", "addr", "related", "detail", "evidence", "region", "ledger_state"])
        for r in rows:
            w.writerow([r[0], f"0x{r[1]:08x}"] + list(r[2:]))

    # summary
    per = collections.Counter((r[0], r[5]) for r in rows)
    kinds = collections.Counter(r[0] for r in rows)
    fall_cls = collections.Counter(v[2].split(" 0x")[0] for v in fall.values())
    up = [r for r in rows if r[0] == "upstream-only"]
    up_found = sum(1 for r in up if not r[3].endswith("scan: none"))
    up_state = collections.Counter(r[6] for r in up)
    summary = {"candidates": len(cand), "kinds": dict(kinds), "per_region": {f"{k}|{r}": n for (k, r), n in sorted(per.items())},
               "fallthrough": dict(fall_cls), "upstream_only": {"total": len(up), "scan_finds": up_found, "states": dict(up_state)},
               "ledger_only_by_kind": dict(collections.Counter(r[3].split(";")[0] for r in rows if r[0] == "ledger-only")),
               "ledger_jtab_only": jtab_only, "noncontiguous_extents": n_chunked}
    (OUT / "starts-scan-summary.json").write_text(json.dumps(summary, indent=1) + "\n")

    # the 14 cases
    lines = ["# The 14 fall-through cases of REQUESTS.md (2026-12-07)", "",
             "Generated by `tools/laptop_starts_scan.py` (deterministic). **false start**: the next start is",
             "reached only by the fall-through (no call, tail jump, vtable slot or source call), so the desktop",
             "could absorb it into this function. **real second entry**: the next start also has a call, jump,",
             "vtable or source xref, so it needs a modelling rule (an entry that falls into a shared body).",
             "Table/dptr/imm xrefs are listed but do not by themselves make a second entry. Recommendations only:",
             "the desktop makes the rulings.", "",
             "| function | ledger state | next start | state | last insn | class | xrefs of the next start |",
             "|---|---|---|---|---|---|---|"]
    for fa in FALL14:
        if fa in fall:
            nb, mn, cls = fall[fa]
        else:
            i = bisect.bisect_left(starts, fa)
            nb = starts[i + 1] if i + 1 < len(starts) else 0
            li = last_insn.get(fa, ("?", 0))
            kind2 = "real second entry" if STRONG & {x for x, v in ev[nb].items() if v} else "false start"
            if funcs[i][1] > nb:
                mn, cls = "(extended)", f"{kind2}; the frozen extent already runs past it (end 0x{funcs[i][1]:08x})"
            else:
                mn, cls = li[0], f"not a fall-through: ends in `{li[0]}`; next start: {kind2}"
        lines.append(f"| 0x{fa:08x} | {state.get(fa, '')} | 0x{nb:08x} | {state.get(nb, '')} | `{mn}` | **{cls}** | "
                     f"{ev_str(nb) or 'none'} |")
    c14 = collections.Counter(re.search(r"real second entry|false start|ends in call", ln).group(0)
                              for ln in lines if ln.startswith("| 0x"))
    lines += ["", f"Of the 14: {dict(c14)}.", "",
              f"Across every `fallthrough` row of `disagreements.tsv` ({len(fall)}): {dict(fall_cls)}.", ""]
    (OUT / "fallthrough-14.md").write_text("\n".join(lines))
    print(json.dumps(summary, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
