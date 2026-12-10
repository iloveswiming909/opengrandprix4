#!/usr/bin/env python3
"""Flag enums for the CarDynamicData and TrackSector flag fields, from GP4PP plus the original code (read-only).

Source: GP4PP's Utils/CarDynamicDataFlags.h (derived from René 'SDI' Smit's work, contributions by Paulo
'Prblanco' Blanco, modified by Diego Noriega), the same tree tools/laptop_gen_gp4pp_type.py reads.

For every `// offset 0xNN - <Type>::<field>` block it reads either a bitfield struct (one enumerator per named
bit run) or a value enum. A bitfield's mask is taken from its comment, "bit n (mask)". The run's position, counted
from the declared widths, is checked against it, and a disagreement is listed: GP4PP has a few, such as
CarLedsFlags.driverName and the 9-bit CarRaceFlagsFlags. A member without a mask comment takes the counted position.
Runs named reserved* or unused* are not enumerators.

Evidence comes from the original code, not the C++ sources. The functions are those on the type's adoption list
(docs/types/adoption-<Type>.tsv: accepted code on a traced base). In each of them the scan finds
`test/and/or/xor/cmp/mov` with an immediate on the field's byte, at the field width:
  - for a row with a register base, `[reg + off]` with that register;
  - for a car-array row, an absolute `0x0066fef0 + off (+ k*0x41c)`, with or without an index;
  - for any other row (a pointer loaded from a global), `[any + off]`, which is weaker, so the row is marked.
Wider or narrower accesses are skipped. An enumerator is **seen** when one of its bits is in a scanned mask (test,
and, or, xor) or, for value enums, when its value is compared or stored. Seen is a use of the mask in accepted code
on a traced base, and the header calls it "confirmed". Otherwise it is "provisional" (GP4PP only). Bits the code
tests that GP4PP does not name are listed as unnamed.

    python tools/laptop_gen_flags.py    # writes include/gp4/types/proposed/GP4PPFlags.h and docs/types/flags.md
"""
from __future__ import annotations

import collections
import csv
import pathlib
import re
import sys

from capstone import x86

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import laptop_class_scan as cs  # noqa: E402

SRC = pathlib.Path.home() / "ref/GP4PP/Utils/CarDynamicDataFlags.h"
HDR = ROOT / "include/gp4/types/proposed/GP4PPFlags.h"
MD = ROOT / "docs/types/flags.md"
CAR_ARRAY, CAR_STRIDE, N_CARS = 0x0066FEF0, 0x41C, 26
WIDTH = {"uint8_t": 1, "uint16_t": 2, "uint32_t": 4}
BLOCK = re.compile(r"//\s*offset\s+0x([0-9A-Fa-f]+)\s*-\s*(\w+)::(\w+)")
STRUCT = re.compile(r"^\s*struct\s+(\w+)\s*\{")
ENUM = re.compile(r"^\s*enum\s+(\w+)\s*:\s*(\w+)\s*\{")
BITF = re.compile(r"^\s*(uint\d+_t)\s+(\w+)\s*:\s*(\d+)\s*;\s*(?://\s*(.*))?$")
EVAL = re.compile(r"^\s*(\w+)\s*=\s*(0x[0-9A-Fa-f]+|\d+)\s*,?\s*(?://\s*(.*))?$")
MASKC = re.compile(r"bits?\s+[\d\-–�]+\s*\(([^)]*)\)")
OPS = {"test", "and", "or", "xor", "cmp", "mov"}


def comment_mask(c):
    m = MASKC.search(c or "")
    if not m:
        return None
    vals = re.findall(r"0x[0-9A-Fa-f]+|\b\d+\b", m.group(1))
    if not vals:
        return None
    out = 0
    for v in vals:
        out |= int(v, 0)
    return out


def parse():
    """[{type, field, off, name, kind: flags|enum, width, members: [(name, mask, note, pos_mask)]}]"""
    blocks, cur, pend = [], None, None
    for line in SRC.read_text(errors="replace").splitlines():
        b = BLOCK.search(line)
        if b:
            pend = (int(b.group(1), 16), b.group(2), b.group(3))
            continue
        s, e = STRUCT.match(line), ENUM.match(line)
        if (s or e) and pend:
            cur = {"off": pend[0], "type": pend[1], "field": pend[2], "name": (s or e).group(1),
                   "kind": "flags" if s else "enum", "width": WIDTH.get(e.group(2), 1) if e else None,
                   "members": [], "pos": 0}
            blocks.append(cur)
            pend = None
            continue
        if cur is None:
            continue
        if line.strip().startswith("};"):
            cur = None
            continue
        if line.strip().startswith("//"):
            continue
        if cur["kind"] == "flags":
            m = BITF.match(line)
            if m:
                ty, nm, w, c = m.group(1), m.group(2), int(m.group(3)), (m.group(4) or "").strip()
                cur["width"] = WIDTH[ty]
                pm = ((1 << w) - 1) << cur["pos"]
                cur["pos"] += w
                if re.match(r"(reserved|unused)", nm):
                    continue
                cm = comment_mask(c)
                cur["members"].append((nm, cm if cm is not None else pm, c, pm))
        else:
            m = EVAL.match(line)
            if m:
                cur["members"].append((m.group(1), int(m.group(2), 0), (m.group(3) or "").strip(), None))
    return [b for b in blocks if b["members"]]


def adoption(typ):
    """function -> set of base keys: a register name, 'car-array', or 'any'."""
    out = collections.defaultdict(set)
    path = ROOT / f"docs/types/adoption-{typ}.tsv"
    with open(path, newline="") as fh:
        for r in csv.DictReader(fh, delimiter="\t"):
            m = re.search(r"\((e[abcd]x|e[sd]i|ebp)\)\s*$", r["base"])
            if m:
                out[int(r["function"], 16)].add(m.group(1))
            elif "0x0066fef0" in r["base"]:
                out[int(r["function"], 16)].add("car-array")
            else:
                out[int(r["function"], 16)].add("any")
    return out


def scan(s, funcs, off, width):
    """[(func, addr, mnemonic, imm, how)] for immediate operations on the field."""
    hits = []
    for f, keys in sorted(funcs.items()):
        for ins in s.insns(f):
            if ins.mnemonic not in OPS or len(ins.operands) != 2:
                continue
            mem, imm = ins.operands
            if mem.type != x86.X86_OP_MEM or imm.type != x86.X86_OP_IMM or mem.size != width:
                continue
            base = ins.reg_name(mem.mem.base) if mem.mem.base else None
            disp = mem.mem.disp & 0xffffffff
            how = None
            if base and disp == off:
                if base in keys:
                    how = base
                elif "any" in keys:
                    how = "any"
            elif "car-array" in keys and CAR_ARRAY <= disp < CAR_ARRAY + N_CARS * CAR_STRIDE \
                    and (disp - CAR_ARRAY) % CAR_STRIDE == off:
                how = "car-array"
            if how:
                hits.append((f, ins.address, ins.mnemonic, imm.imm & ((1 << (8 * width)) - 1), how))
    return hits


def main():
    blocks = parse()
    s = cs.Scan()
    adopt = {t: adoption(t) for t in ("CarDynamicData", "TrackSector")}
    H = ["// GP4PPFlags: proposed flag enums (laptop draft, not yet compiled; see docs/types/flags.md).",
         "// Generated by tools/laptop_gen_flags.py from GP4PP's Utils/CarDynamicDataFlags.h (derived from René 'SDI'",
         "// Smit's work, contributions by Paulo 'Prblanco' Blanco) and the original code of the accepted functions on",
         "// the CarDynamicData / TrackSector adoption lists. One enum per flag field. An enumerator is `confirmed` when",
         "// its bit (or value) is tested, set, cleared or compared on the field in one of those functions (the",
         "// functions are named), and `provisional` when only GP4PP gives it. That status is about the mask only: the",
         "// enumerator names and meanings are GP4PP's (a community source), so as names they stay provisional",
         "// (AGENTS.md rule 8) until behaviour confirms them.",
         "// Function states: state per progress/ledger.txt; extents per progress/functions.tsv.",
         "#ifndef GP4_TYPES_PROPOSED_GP4PPFLAGS_H", "#define GP4_TYPES_PROPOSED_GP4PPFLAGS_H", "", "#include <stdint.h>", ""]
    M = ["# Flag enums (GP4PP flag types, session 22)", "",
         "Generated by `tools/laptop_gen_flags.py` (method in its docstring). Header: "
         "`include/gp4/types/proposed/GP4PPFlags.h`. For each flag field it gives the GP4PP enumerators with their "
         "masks and evidence, the masks the original code uses on the field, and the bits GP4PP does not name.", "",
         "| field | enum | enumerators (confirmed / all) | masks in the code (functions) | unnamed bits used | GP4PP comment vs position |",
         "|---|---|---|---|---|---|"]
    tot = collections.Counter()
    for b in blocks:
        typ = b["type"] if b["type"] in adopt else None
        hits = scan(s, adopt[typ], b["off"], b["width"]) if typ else []
        utype = {1: "uint8_t", 2: "uint16_t", 4: "uint32_t"}[b["width"]]
        full = (1 << (8 * b["width"])) - 1

        def bits(h):
            """The bits an operation picks out: the immediate (test/or/xor) or the cleared bits (and). A mask that
            covers more than half the field (`test 0xffffffff`, a nonzero check; `and 0x80`, clearing seven bits)
            says nothing about single bits and gives none."""
            m = (~h[3] & full) if h[2] == "and" else h[3]
            return m if 0 < bin(m).count("1") <= 4 * b["width"] else 0
        bitmask_ops = [h for h in hits if h[2] in ("test", "and", "or", "xor") and bits(h)]
        value_ops = [h for h in hits if h[2] in ("cmp", "mov")]
        used_bits = 0
        for h in bitmask_ops:
            used_bits |= bits(h)
        named = 0
        H.append(f"// {b['type']}::{b['field']} (+0x{b['off']:03x}), GP4PP {b['kind']} type {b['name']}")
        H.append(f"enum {b['name']} : {utype} {{")
        conf = 0
        lines = []
        for nm, mask, note, pm in b["members"]:
            if b["kind"] == "flags":
                named |= mask
                fs = sorted({h[0] for h in bitmask_ops if bits(h) & mask})
            else:
                fs = sorted({h[0] for h in value_ops if h[3] == mask})
            st = "confirmed" if fs else "provisional"
            conf += bool(fs)
            ev = ", ".join(f"0x{f:08x}" for f in fs[:3]) + (f" +{len(fs) - 3}" if len(fs) > 3 else "")
            warn = f"; GP4PP's position gives 0x{pm:x}" if pm is not None and pm != mask else ""
            note = note.replace("*/", "").strip()
            lines.append(f"    {b['name']}_{nm} = 0x{mask:x},  // {st}{': ' + ev if ev else ''} | {note}{warn}")
        H += lines + ["};", ""]
        tot["fields"] += 1
        tot["enumerators"] += len(b["members"])
        tot["confirmed"] += conf
        masks = collections.defaultdict(set)
        for h in hits:
            masks[f"{h[2]} 0x{h[3]:x}"].add(h[0])
        mtxt = "; ".join(f"{k} ({len(v)})" for k, v in sorted(masks.items())) or "-"
        unnamed = used_bits & ~named if b["kind"] == "flags" else 0
        if b["kind"] == "enum" and bitmask_ops:
            tot["enums used as bits"] += 1
        if unnamed:
            tot["unnamed fields"] += 1
        diffs = [f"{nm}: 0x{mask:x} vs 0x{pm:x}" for nm, mask, _, pm in b["members"] if pm is not None and pm != mask]
        tot["position conflicts"] += len(diffs)
        M.append(f"| {b['type']}::{b['field']} +0x{b['off']:x} | `{b['name']}` | {conf} / {len(b['members'])} | {mtxt} | "
                 f"{('0x%x' % unnamed) if unnamed else '-'} | {'; '.join(diffs) or '-'} |")
    H += ["#endif  // GP4_TYPES_PROPOSED_GP4PPFLAGS_H", ""]
    M += ["", f"Totals: {tot['fields']} fields, {tot['enumerators']} enumerators, {tot['confirmed']} confirmed; "
          f"{tot['unnamed fields']} fields with unnamed bits in use; {tot['position conflicts']} GP4PP comment/position "
          f"conflicts (the comment's mask is used); {tot['enums used as bits']} GP4PP value enums that the code tests "
          "bit by bit instead (no compare or store of a value).", "",
          "Bit evidence counts only masks covering at most half the field's bits: `test 0xffffffff` (a nonzero "
          "check) or `and 0x80` (clearing seven bits) name no single bit. They still appear in the masks column.", ""]
    HDR.write_text("\n".join(H))
    MD.write_text("\n".join(M))
    print(dict(tot))
    return 0


if __name__ == "__main__":
    sys.exit(main())
