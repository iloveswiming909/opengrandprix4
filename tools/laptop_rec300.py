#!/usr/bin/env python3
"""The 0x300-byte records of the global array at 0x006380d8 (laptop session 15, read-only).

Inputs: build/types/field-usage.tsv (tools/laptop_field_usage.py), GP4.exe and the frozen ledger
(through tools/laptop_trace_bases.py's Tracer), progress/functions.tsv (extents). Nothing else.

1. Trace (kind `rec300`): for every register-passed R1 base in accepted code, walk back from the
   callers as laptop_trace_bases.py does, with one more origin: `mov/lea reg, 0x006380d8 + k*0x300`
   (an element start; an interior address is not an origin), and `add/sub reg, k*0x300` keeps walking
   (stepping the array). Written to docs/types/traced-rec300.tsv (its own file, so the car/sector
   outputs that the other tools read are untouched).
2. Car index check: every instruction in GP4.exe's live functions whose memory operand, `mov`/`lea`
   immediate or `add` immediate falls in 0x006380d8..0x00638cd7, and every `imul` by 0x300: printed
   with the function, so a car-indexed access would show (an index register, or a stride of 0x300
   applied to a value loaded from the car).
3. Evidence: field-usage rows tied to the array, by
     global   the group g:0x006380d8 (a GP4_ARRAY / constant base; offsets folded modulo 0x300),
     traced   a register base traced in step 1,
     alias    a per-file struct pointer bound in the same function only to the array (hand-checked,
              ALIASES below, with the line that binds it).
   Each row's element offset and width, and the per-file declarations (`decl`) of the structs those
   files use for the element.

4. Header (--header): include/gp4/types/proposed/Rec300_006380d8.h from the evidence file, with the
   status words of docs/types/README.md: confirmed (a tied use with the field's width), declared (only
   per-file declarations), no probable (every use found is tied). Signedness: the type most uses read.

    python tools/laptop_rec300.py            # writes traced-rec300.tsv, build/types/rec300-evidence.json
    python tools/laptop_rec300.py --header   # writes the header from the evidence file (no trace)
"""
from __future__ import annotations

import collections
import csv
import json
import pathlib
import re
import sys

from capstone import x86

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import laptop_field_usage as fu  # noqa: E402
import laptop_gen_gp4pp_type as gen  # noqa: E402
import laptop_trace_bases as tb  # noqa: E402

ARR, STRIDE, COUNT = 0x006380D8, 0x300, 4
END = ARR + STRIDE * COUNT  # 0x00638cd8: the next global (28 functions refer to it on its own)
OUT = ROOT / "docs/types/traced-rec300.tsv"
EVID = ROOT / "build/types/rec300-evidence.json"
GROUP = "g:0x006380d8"
# per-file struct pointers that a function binds only to the array (hand-checked, session 15)
ALIASES = {
    "0x004178e0": "a, b: processPair(self, &rec[0], &rec[1], ...) / (&rec[2], &rec[3]), rec = recordBase() = GP4_ARRAY(Unknown_006380d8, 0x006380d8)",
    "0x0041f805": "w = &rec[k], k = 0..3, rec = GP4_ARRAY(Unknown_006380d8, 0x006380d8)",
    "0x0041c145": "rec = records (+0x300), records = reinterpret_cast<Unknown_006380d8*>(c.ebx), c.ebx = 0x006380d8u",
    "0x004200a7": "rec = records; rec++ over k = 4..1, records = GP4_ARRAY(Unknown_006380d8, 0x006380d8)",
    "0x004190d7": "wheel = reinterpret_cast<const Unknown_004190d7_Wheel*>(0x006380d8u); ++wheel over i = 0..3",
}


def element_start(v: int) -> bool:
    return ARR <= v < END and (v - ARR) % STRIDE == 0


class RecTracer(tb.Tracer):
    def classify(self, ins, reg, kind):
        if kind != "rec300":
            return super().classify(ins, reg, kind)
        m, ops = ins.mnemonic, ins.operands
        writes = ops and ops[0].type == x86.X86_OP_REG and ins.reg_name(ops[0].reg) == reg
        if m == "popal" or (m in ("pop", "xchg") and writes):
            return ("stop",)
        if not writes or m in ("cmp", "test", "push"):
            return ("pass",)
        src = ops[1] if len(ops) > 1 else None
        here = f"0x{ins.address:08x} {m} {ins.op_str}"
        if src is None:
            return ("stop",)
        if m in ("add", "sub") and src.type == x86.X86_OP_IMM and src.imm % STRIDE == 0:
            return ("pass",)
        if m == "mov" and src.type == x86.X86_OP_REG:
            r2 = ins.reg_name(src.reg)
            return ("follow", r2, kind, here) if r2 in tb.REG32 else ("stop",)
        if m == "mov" and src.type == x86.X86_OP_IMM and element_start(src.imm & 0xFFFFFFFF):
            return ("ev", f"{here} (array 0x006380d8, element {((src.imm & 0xFFFFFFFF) - ARR) // STRIDE})")
        if m == "lea" and src.type == x86.X86_OP_MEM and src.mem.base == 0 and src.mem.index == 0 \
                and element_start(src.mem.disp & 0xFFFFFFFF):
            return ("ev", f"{here} (array 0x006380d8)")
        return ("stop",)


def candidates():
    out = set()
    with open(fu.OUT, newline="") as fh:
        for r in csv.DictReader(fh, delimiter="\t"):
            if r["rw"] == "decl" or r["region"] != "R1" or fu.group_key(r).startswith("g:"):
                continue
            m = tb.WANT.search(r["base_origin"])
            if m:
                out.add((int(r["addr"], 16), m.group(1)))
    return out


def scan_index(t: RecTracer):
    """Every live instruction that addresses the array or multiplies by its stride."""
    hits = []
    for f in sorted(t.ext):
        for ins in t.insns(f):
            for o in ins.operands:
                v = None
                if o.type == x86.X86_OP_MEM and o.mem.base == 0 and ARR <= (o.mem.disp & 0xFFFFFFFF) < END:
                    v = o.mem.disp & 0xFFFFFFFF
                    idx = ins.reg_name(o.mem.index) if o.mem.index else ""
                elif o.type == x86.X86_OP_MEM and ARR <= (o.mem.disp & 0xFFFFFFFF) < END:
                    v, idx = o.mem.disp & 0xFFFFFFFF, ins.reg_name(o.mem.index) if o.mem.index else ins.reg_name(o.mem.base)
                elif o.type == x86.X86_OP_IMM and ARR <= (o.imm & 0xFFFFFFFF) < END:
                    v, idx = o.imm & 0xFFFFFFFF, ""
                if v is not None:
                    hits.append(dict(func=f"0x{f:08x}", at=f"0x{ins.address:08x}", ins=f"{ins.mnemonic} {ins.op_str}",
                                     element=(v - ARR) // STRIDE, off=f"0x{(v - ARR) % STRIDE:x}", index=idx))
            if ins.mnemonic == "imul" and any(o.type == x86.X86_OP_IMM and o.imm == STRIDE for o in ins.operands):
                hits.append(dict(func=f"0x{f:08x}", at=f"0x{ins.address:08x}", ins=f"{ins.mnemonic} {ins.op_str}",
                                 element=None, off=None, index="imul 0x300"))
    return hits


HEADER = ROOT / "include/gp4/types/proposed/Rec300_006380d8.h"
PADNAME = re.compile(r"^(?:Unknown|Pad|pad|_pad|reserved)", re.I)
WIDTH_T = {1: "uint8_t", 2: "uint16_t", 4: "uint32_t", 8: "double"}


def write_header() -> int:
    e = json.loads(EVID.read_text())
    uses = collections.defaultdict(list)
    for x in e["evidence"]:
        uses[x["o"]].append(x)
    fields = {}
    for o, xs in uses.items():
        ws = {x["w"] for x in xs}
        assert len(ws) == 1, f"0x{o:x}: widths {ws}"
        types = collections.Counter(x["ctype"].replace("const ", "") for x in xs)
        by = collections.OrderedDict()
        for x in sorted(xs, key=lambda x: x["addr"]):
            by.setdefault(x["addr"], [set(), x["tie"]])[0].add(x["rw"])
        items = [f"{a} ({''.join(sorted(v[0]))}, {v[1]})" for a, v in by.items()]
        more = f" +{len(items) - 3}" if len(items) > 3 else ""
        other = [f"{t} ({n} use{'s' if n > 1 else ''})" for t, n in types.most_common()[1:]]
        note = f"also read as {', '.join(other)}" if other else ""
        fields[o] = dict(w=ws.pop(), ctype=types.most_common(1)[0][0], status="confirmed",
                         ev=", ".join(items[:3]) + more, note=note)
    decl = collections.defaultdict(set)
    for d in e["decl"]:
        if PADNAME.match(d["member"]) and "[" in d["ctype"]:
            continue  # a filler array
        if d["o"] not in fields and d["o"] < STRIDE:
            decl[(d["o"], d["ctype"])].add((d["addr"], d["member"]))
    for (o, ctype), fs in sorted(decl.items()):
        w = gen.ctype_size(ctype)
        if not w:
            continue
        fields[o] = dict(w=w, ctype=ctype, status="declared",
                         ev=", ".join(f"{a} (decl {m})" for a, m in sorted(fs)), note="")
    # no field may overlap another
    offs = sorted(fields)
    for a, b in zip(offs, offs[1:]):
        assert a + fields[a]["w"] <= b, f"overlap 0x{a:x}/0x{b:x}"
    tied = sorted({x["addr"] for x in e["evidence"]})
    ties = collections.Counter(x["tie"] for x in e["evidence"])
    tie_files = {k: len({x["addr"] for x in e["evidence"] if x["tie"] == k}) for k in ties}
    traced = e["traced"]
    L = []
    L += ["// Rec300_006380d8: proposed shared type (laptop draft, not yet compiled; see docs/types/README.md).",
          "// Generated by tools/laptop_rec300.py --header (laptop session 15). Function states: progress/ledger.txt;",
          "// extents: progress/functions.tsv; call edges: frozen ledger, 2026-12-08 (tools/laptop_freshness.py).",
          "//",
          "// One element of the global array at 0x006380d8: Rec300_006380d8[4].",
          "//   size 0x300   the original steps the array by 0x300 (12 `add ebx, 0x300` in tied functions, e.g.",
          "//                0x004121c7 at 0x004122fd); accepted code uses constant offsets k*0x300 + off up to",
          "//                0xbc8; 16 accepted files assert `sizeof(<per-file struct>) == 0x300`",
          "//   count 4      the next global any function refers to is 0x00638cd8 = 0x006380d8 + 4*0x300 (28",
          "//                functions use it on its own); 0x006383d8 / 0x006386d8 / 0x006389d8 (elements 1-3)",
          "//                are referred to directly; accepted loops run k = 0..3 (0x0041f805, 0x004190d7, 0x004200a7)",
          "// Ties (evidence rule of 2026-12-09):",
          f"//   global  the base is GP4_ARRAY / a constant at 0x006380d8 (+ k*0x300), constant offsets ({tie_files.get('global', 0)} files)",
          f"//   traced  a register base whose callers load `mov ebx, 0x6380d8` (docs/types/traced-rec300.tsv, {len(traced)} bases,",
          f"//           {tie_files.get('traced', 0)} files)",
          f"//   alias   a per-file struct pointer bound in the same function only to the array ({tie_files.get('alias', 0)} files;",
          "//           hand-checked, ALIASES in tools/laptop_rec300.py)",
          "// Car: no traced car index reaches the array. The only computed index (0x0041e069, `imul edx, edx,",
          "//   0x300` then [edx + 0x6383a4]) is the global [0x0062789c], checked < 4. It is not merged with",
          "//   CarDynamicData. Behaviour pairs element i with wheel i: 0x0041062a writes elements 2/3 at",
          "//   +0x2c4/+0x2c8 when it clears the car's GP4PP per-wheel tyreLoad_0x2EC wheels 2/3, and elements",
          "//   0/1 with wheels 0/1; 0x004190d7 pairs element i with byte i of car +0x240. Name: none with a",
          "//   string; `low` proposal WheelState (README), not applied.",
          "// Status words: confirmed = used with this width through a tie above (function (rw, tie));",
          "//   declared = declared by a per-file struct and never used (a declaration is not a use).",
          "#ifndef GP4_TYPES_PROPOSED_REC300_006380D8_H",
          "#define GP4_TYPES_PROPOSED_REC300_006380D8_H",
          "",
          "#include <stddef.h>",
          "#include <stdint.h>",
          "",
          "#pragma pack(push, 1)",
          "// SIZE 0x300",
          "struct Rec300_006380d8 {"]
    pos, names = 0, []
    for o in sorted(fields):
        f = fields[o]
        if o > pos:
            L.append(f"    uint8_t pad_{pos:03x}[0x{o - pos:x}];")
        name = f"unk_{o:03x}"
        names.append((name, o))
        decl_t = f"{f['ctype']} {name};"
        tail = f" | {f['note']}" if f["note"] else ""
        L.append(f"    {decl_t:<26}// 0x{o:03x} {f['status']}: {f['ev']}{tail}")
        pos = o + f["w"]
    if pos < STRIDE:
        L.append(f"    uint8_t pad_{pos:03x}[0x{STRIDE - pos:x}];")
    L += ["};", "#pragma pack(pop)", ""]
    for name, o in names:
        L.append(f'static_assert(offsetof(Rec300_006380d8, {name}) == 0x{o:x}, "Rec300_006380d8::{name}");')
    L += ['static_assert(sizeof(Rec300_006380d8) == 0x300, "sizeof Rec300_006380d8 (stride)");',
          'static_assert(sizeof(Rec300_006380d8) * 4 == 0x00638cd8 - 0x006380d8, "four elements up to the next global");',
          "", "#endif  // GP4_TYPES_PROPOSED_REC300_006380D8_H", ""]
    HEADER.write_text("\n".join(L))
    c = collections.Counter(f["status"] for f in fields.values())
    print(f"{HEADER.relative_to(ROOT)}: {len(fields)} fields {dict(c)}; tied files {len(tied)} {tie_files}")
    return 0


def main() -> int:
    if "--header" in sys.argv:
        return write_header()
    t = RecTracer()
    rows = []
    for f, reg in sorted(candidates()):
        t.why = ""
        ev = t.entry(f, reg, "rec300")
        t.memo = {k: v for k, v in t.memo.items() if v}
        if ev:
            rows.append((f"0x{f:08x}", reg, "rec300", "traced", ev))
    with open(OUT, "w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["func", "reg", "kind", "status", "evidence"])
        w.writerows(rows)
    print(f"{OUT.relative_to(ROOT)}: {len(rows)} traced (function, register) bases "
          f"of {len(candidates())} R1 register bases tried")

    car = gen.load_traced("car")
    sec = gen.load_traced("sector")
    both = sorted({(f, r) for f, r, *_ in rows} & (car | sec))
    print("also traced as car/sector:", both or "none")

    hits = scan_index(t)
    indexed = [h for h in hits if h["index"]]
    print(f"array references in GP4.exe: {len(hits)} in {len({h['func'] for h in hits})} functions; "
          f"indexed or imul 0x300: {len(indexed)}")
    for h in indexed:
        print("  ", h)

    # evidence rows
    gen.TRACED = OUT
    acc, decl = gen.load_evidence({GROUP}, re.compile(r"Unknown_006380d8|_Wheel$"), None, STRIDE, set(), "rec300")
    ev = []
    for r in acc:
        tie = None
        if fu.group_key(r) == GROUP:
            tie = "global"
        elif r["traced"]:
            tie = "traced"
        elif r["addr"] in ALIASES and r.get("kind") == "member":
            tie = "alias"
        if not tie:
            tie = "untied"
        ev.append(dict(addr=r["addr"], file=r["file"], kind=r["kind"], base=r["base"], struct=r["struct"],
                       o=r["o"] % STRIDE, w=r["w"], ctype=r["ctype"], rw=r["rw"], tie=tie,
                       note=r.get("note", ""), whole=bool(r.get("whole"))))
    dl = [dict(addr=d["addr"], file=d["file"], struct=d["struct"], o=int(d["offset"], 16), ctype=d["ctype"],
               member=d["base"]) for d in decl if d["offset"] != "?"]
    EVID.parent.mkdir(parents=True, exist_ok=True)
    EVID.write_text(json.dumps(dict(evidence=ev, decl=dl, hits=hits, traced=rows), indent=0))
    c = collections.Counter(e["tie"] for e in ev)
    print("evidence rows by tie:", dict(c), "files:", {k: len({e['addr'] for e in ev if e['tie'] == k}) for k in c})
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
