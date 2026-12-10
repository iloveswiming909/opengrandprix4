#!/usr/bin/env python3
"""Draft a proposed type header from a GP4PP struct plus accepted-code evidence (read-only inputs).

GP4PP (github.com/Oggo87/GP4PP, MIT) ships `Utils/CarDynamicData.h` with CarDynamicData and
TrackSector for this exact GP4.exe build; that layout is credited to René 'SDI' Smit and Paulo
'Prblanco' Blanco, with modifications by Diego 'Öggo' Noriega. The clone lives outside the repo
(default ~/ref/GP4PP); nothing from it is copied verbatim beyond field names, offsets and the
short notes, each credited in the generated header.

Evidence comes from build/types/field-usage.tsv (tools/laptop_field_usage.py). A row counts for
the type when its group (see laptop_field_usage.group_key) is one of --group, or when it is a
member declaration of a per-file struct whose name matches --struct-re.

Per GP4PP field:
  confirmed    accepted code accesses that offset with the field's width through a base whose
               origin is traced: a g: group (car array 0x0066fef0, car pointer 0x00679d30, the
               sector pointer globals), --origin-re (car+0x1c / +0x1b8), or a register base that
               docs/types/traced-bases.tsv (tools/laptop_trace_bases.py) traces through a caller
  probable     the same, but every such base is only named car/seg/segment by its worker
  partial      accepted code accesses only part of it (narrower, or at an interior offset);
               kept with the GP4PP type and listed in conflicts.md
  provisional  named by GP4PP, not yet seen in accepted code
  (pad)        GP4PP placeholder (field_0x...) not seen in accepted code -> pad_<off>
A placeholder that accepted code reads with its exact width becomes `unk_<off>` (confirmed).
Accesses that cross a GP4PP field boundary are conflicts: a straddle until ruled, or a multi-field
access (rulings.json multi_field: accepted code uses the narrower fields, so the layout stays).
Rows that tools/laptop_field_usage.py marks `block copy` (one element of a run of same-width copies,
an inlined memcpy) are normal evidence when the element lies on one field of its width (owner answer
2026-12-10 (3)); an element that straddles or merges fields is a multi-field access and never evidence
of a field's width (rulings.json _block_copy, owner answer 2026-12-10 (2)).
Rows marked `variable index` (a loop over a per-file array member) whose range crosses a field boundary are
multi-field accesses with no width (rulings.json _variable_index, owner answer 2026-12-10 (3)).
Rows marked `array decay` (an array member used without an index) are address uses of their start:
at a field's start they confirm the field and give no width; elsewhere they count as another width
(owner answer 2026-12-10 (10.1)).
Owner rulings (renames, retyped fields, notes, excluded functions) come from
docs/types/rulings.json and are applied before the evidence is matched.

  python tools/laptop_gen_gp4pp_type.py CarDynamicData --group g:0x0066fef0 \
      --group name:R1:car --group name:R3:car --group g:0x00679d30 \
      --struct-re 'Unknown_0066fef0|_Car$' --stride-evidence '0x00408359 (record += 0x41c over 0x0066fef0)'
"""
from __future__ import annotations

import argparse
import bisect
import collections
import csv
import json
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import laptop_field_usage as fu  # noqa: E402

RULINGS = ROOT / "docs/types/rulings.json"
TRACED = ROOT / "docs/types/traced-bases.tsv"
REG = re.compile(r"\b(e[abcd]x|e[sd]i|ebp)\b")


# owner answer 2026-12-10 (12.2): the register bases of the audit's no-header clusters, traced by
# tools/laptop_trace_clusters.py with the same Tracer (laptop_trace_bases.py skips per-file struct members whose
# struct name does not say car). Read with the main trace file, except for a separate trace file (Rec300).
CLUSTER_TRACED = ROOT / "docs/types/cluster-traces.tsv"


def load_traced(kind: str | None = None):
    """(func, reg) pairs traced by tools/laptop_trace_bases.py (and, with the main trace file, by
    tools/laptop_trace_clusters.py), optionally only those of one kind."""
    files = [TRACED] + ([CLUSTER_TRACED] if TRACED.name == "traced-bases.tsv" else [])
    out = set()
    for fn in files:
        if not fn.exists():
            continue
        with open(fn, newline="") as fh:
            out |= {(r["func"], r["reg"]) for r in csv.DictReader(fh, delimiter="\t")
                    if r["status"] == "traced" and (kind is None or r["kind"] == kind)}
    return out


def apply_rulings(fields, rul):
    """Retype / rename / annotate GP4PP fields in place (see docs/types/rulings.json)."""
    for off_s, (ctype, note) in rul.get("retype", {}).items():
        off, s = int(off_s, 16), BASIC[ctype]
        i = next(k for k, f in enumerate(fields) if f["off"] == off)
        f = fields[i]
        end = f["off"] + f["size"]
        while i + 1 < len(fields) and fields[i + 1]["off"] < off + s:
            end = fields[i + 1]["off"] + fields[i + 1]["size"]
            del fields[i + 1]
        f.update(type=ctype, arr="", size=s, ruling=note)
        if end > off + s:
            fields.insert(i + 1, {"off": off + s, "type": "uint8_t", "name": f"field_0x{off + s:x}", "arr": "",
                                  "note": "", "size": end - off - s})
    for off_s, (name, note) in rul.get("rename", {}).items():
        f = next(f for f in fields if f["off"] == int(off_s, 16))
        f.update(name=name, renamed=note)
    for off_s, note in rul.get("note", {}).items():
        f = next(f for f in fields if f["off"] == int(off_s, 16))
        f["ruling"] = (f.get("ruling", "") + "; " if f.get("ruling") else "") + note
    # straddle rule (owner answer 2026-12-10): a wide access over fields that accepted code uses
    # at their own width is a multi-field access; the layout stays, the comment says so
    for off_s, mf in rul.get("multi_field", {}).items():
        f = next(f for f in fields if f["off"] == int(off_s, 16))
        f["ruling"] = (f.get("ruling", "") + "; " if f.get("ruling") else "") + mf["note"]

BASIC = {"int8_t": 1, "uint8_t": 1, "char": 1, "int16_t": 2, "uint16_t": 2, "int32_t": 4,
         "uint32_t": 4, "float": 4, "double": 8, "int64_t": 8, "uint64_t": 8}
UINT = {1: "uint8_t", 2: "uint16_t", 4: "uint32_t", 8: "uint64_t"}
PLACEHOLDER = re.compile(r"^field_0x[0-9A-Fa-f]+$")
CREDIT = ("// Layout lead: GP4PP Utils/CarDynamicData.h (github.com/Oggo87/GP4PP, MIT), derived from\n"
          "// original work by René 'SDI' Smit, with contributions by Paulo 'Prblanco' Blanco and\n"
          "// modifications by Diego 'Öggo' Noriega. Field names marked GP4PP are theirs.\n")


def parse_gp4pp(path: pathlib.Path, struct: str):
    t = path.read_text(encoding="latin-1")
    i = t.index(f"struct {struct}\n")
    j = t.index("};", i)
    rows = []
    for line in t[i:j].splitlines():
        m = re.match(r"\s*/\* (0x[0-9A-Fa-f]+) \*/\s*(.+?)\s+([A-Za-z_]\w*)(\[[^\]]*\])?\s*;\s*(?://\s*(.*))?$", line)
        if m:
            rows.append({"off": int(m.group(1), 16), "type": " ".join(m.group(2).split()),
                         "name": m.group(3), "arr": m.group(4) or "", "note": (m.group(5) or "").strip()})
    size = int(re.search(rf"sizeof\({struct}\)\s*==\s*(0x[0-9A-Fa-f]+)", t).group(1), 16)
    for a, b in zip(rows, rows[1:] + [{"off": size}]):
        a["size"] = b["off"] - a["off"]
    return rows, size


def ctype_size(ctype: str):
    c = ctype.replace("const ", "").replace("volatile ", "").strip()
    if c.endswith("*"):
        return 4
    return BASIC.get(c) or fu.TYPE_SIZE.get(c)


DISP = re.compile(r"GP4_(?:GLOBAL|ARRAY)\([^()]*\)\)*\s*([+-])\s*(0x[0-9a-fA-F]+|\d+)u?\)*$")


def load_evidence(groups: set[str], struct_re: re.Pattern | None, origin_re: re.Pattern | None = None,
                  stride: int | None = None, exclude: set[str] = frozenset(), traced_kind: str | None = None):
    acc, decl = [], []
    # session 10: --traced-kind car also takes rows of any base name whose register the tracer
    # traces as that kind (R1 `record`/`rec`/`body`...); untraced rows of those names never count.
    # Session 23: with --traced-kind, a register base is traced only when it is traced as that kind (the
    # trace files now ask every R1 member base as a car and as a sector, owner answer 2026-12-10 (13.2))
    traced_k = load_traced(traced_kind) if traced_kind else set()
    traced = traced_k if traced_kind else load_traced()
    with open(fu.OUT, newline="") as fh:
        rows = list(csv.DictReader(fh, delimiter="\t"))
    # session 23 (owner answer 2026-12-10 (13.1), cluster #7): `<base>+1` is the next record of a per-file
    # struct pointer whose own origin matches --origin-re in the same function (0x0050ba49: `rec+1` after
    # `rec = (Rec_0050ba49*)0x008943a0 + index`); it has the same origin, one record on
    next_of = set()
    if origin_re:
        for r in rows:
            if r["rw"] != "decl" and r.get("kind") == "member" and origin_re.search(r["base_origin"]):
                next_of.add((r["addr"], r["struct"], f"{r['base']}+1"))
    for r in rows:
        if r.get("note") == "beyond size":  # constant index past the known size: maybe the next object
            continue
        if r["rw"] == "decl":
            if struct_re and struct_re.search(r["struct"]) and r["offset"] != "?":
                decl.append(r)
            continue
        if r["base"] in ("GLOBAL", "ARRAY"):
            continue
        if r["addr"] in exclude:
            continue
        by_origin = bool(origin_re and (origin_re.search(r["base_origin"])
                                        or (r["addr"], r["struct"], r["base_origin"]) in next_of))
        # a use of a member of a per-file struct that describes this type (kind "member")
        by_struct = bool(r.get("kind") == "member" and struct_re and struct_re.search(r["struct"])
                         and r["offset"] != "?")
        mk = REG.search(r["base_origin"])
        by_trace = bool(traced_k and not fu.group_key(r).startswith("g:") and mk
                        and (r["addr"], mk.group(1)) in traced_k)
        if fu.group_key(r) in groups or by_origin or by_struct or by_trace:
            m = REG.search(r["base_origin"])
            r["traced"] = (fu.group_key(r).startswith("g:") or by_origin
                           or bool(m and (r["addr"], m.group(1)) in traced))
            try:
                r["o"] = int(r["offset"], 16)
            except ValueError:
                continue
            # base = global +/- K: the field offset is off +/- K; rows of record-array groups
            # (g:...) are folded modulo the record stride (neighbouring records).
            m = DISP.search(r["base_origin"])
            if m:
                r["o"] += int(m.group(2), 0) * (1 if m.group(1) == "+" else -1)
            if stride and fu.group_key(r).startswith("g:"):
                r["o"] %= stride
            r["w"] = ctype_size(r["ctype"])
            am = re.fullmatch(r"(.+?)\[(.+)\]", r["ctype"])
            if am and ctype_size(am.group(1)) and fu.eval_int(am.group(2)):
                # a per-file array member (kind "member"): its whole extent, used as one unit
                r["w"] = ctype_size(am.group(1)) * fu.eval_int(am.group(2))
                r["whole"] = True
            acc.append(r)
    return acc, decl


def fmt_ev(rows, limit=3):
    by = collections.OrderedDict()
    for r in sorted(rows, key=lambda r: r["addr"]):
        by.setdefault(r["addr"], set()).add(r["rw"])
    items = [f"{a} ({''.join(sorted(v))})" for a, v in by.items()]
    more = f" +{len(items) - limit}" if len(items) > limit else ""
    return ", ".join(items[:limit]) + more, len(items)


def c_decl(f):
    """(ctype, name suffix, comment type note) for a GP4PP field."""
    t, n, size = f["type"], f["size"], f["size"]
    if f["arr"]:
        cnt = fu.eval_int(f["arr"][1:-1]) or 1
        base = t if t in BASIC else UINT.get(size // cnt, "uint8_t")
        return base, f["arr"], ("" if t in BASIC else f"GP4PP type {t}")
    if t.startswith("struct ") and t.endswith("*"):
        return t[len("struct "):], "", ""
    if t.endswith("*"):
        return t, "", ""
    if t in BASIC and BASIC[t] == size:
        return t, "", ""
    if size in UINT:
        return UINT[size], "", f"GP4PP type {t}"
    return "uint8_t", f"[0x{size:x}]", f"GP4PP type {t} (layout not imported)"


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("struct")
    ap.add_argument("--gp4pp", type=pathlib.Path, default=pathlib.Path.home() / "ref/GP4PP/Utils/CarDynamicData.h")
    ap.add_argument("--group", action="append", default=[])
    ap.add_argument("--struct-re")
    ap.add_argument("--stride", type=lambda x: int(x, 0), help="fold g: group offsets modulo this record size")
    ap.add_argument("--origin-re", help="also count rows whose base_origin matches (e.g. car+0x1c)")
    ap.add_argument("--traced-kind", help="also take rows whose register base the tracer traces as this kind")
    ap.add_argument("--name", help="output type name (default: the GP4PP name)")
    ap.add_argument("--stride-evidence", default="", help="evidence for the size (array stride etc.)")
    ap.add_argument("--vtable", default="")
    ap.add_argument("--forward", action="append", default=[], help="types to forward-declare")
    ap.add_argument("--summary", type=pathlib.Path, default=ROOT / "docs/types/summary.json")
    a = ap.parse_args()

    name = a.name or a.struct
    fields, size = parse_gp4pp(a.gp4pp, a.struct)
    rul = json.loads(RULINGS.read_text()).get(name, {}) if RULINGS.exists() else {}
    apply_rulings(fields, rul)
    acc, decl = load_evidence(set(a.group), re.compile(a.struct_re) if a.struct_re else None,
                              re.compile(a.origin_re) if a.origin_re else None, a.stride,
                              set(rul.get("exclude_funcs", [])), a.traced_kind)
    starts = [f["off"] for f in fields]

    per = collections.defaultdict(list)
    conflicts = []
    beyond = []
    for r in acc:
        if r["o"] >= size:
            beyond.append(r)
            continue
        i = bisect.bisect_right(starts, r["o"]) - 1
        f = fields[i]
        if "block copy" in r.get("note", ""):
            # block-copy rule (rulings.json _block_copy): an element that lies on one field of its
            # width is normal evidence (owner answer 2026-12-10 (3)); one that straddles or merges
            # fields is a multi-field access, listed, not evidence (2026-12-10 (2))
            cnt = (fu.eval_int(f["arr"][1:-1]) or 1) if f["arr"] else 1
            ew = f["size"] // cnt
            if not (r["w"] == ew and (r["o"] - f["off"]) % ew == 0):
                conflicts.append(("multi-field", f, r))
                continue
        if "variable index" in r.get("note", "") and "[" in r["ctype"] and r["w"] \
                and r["o"] + r["w"] > f["off"] + f["size"]:
            # rulings.json _variable_index (owner answer 2026-12-10 (3)): a loop or variable index over a
            # range that crosses fields is a multi-field access with no width (first GP4PP cases: session 23)
            conflicts.append(("multi-field", f, r))
            continue
        if "array decay" in r.get("note", ""):
            # owner answer 2026-12-10 (10.1): an array member used without an index is an address use of
            # its start: it confirms a field there and gives no width (the declared type stands)
            r = dict(r, w=None, decay=True)
        per[i].append(r)
        if r["w"] and r["o"] + r["w"] > f["off"] + f["size"]:
            mf = rul.get("multi_field", {}).get(f"0x{r['o']:x}", {})
            conflicts.append(("multi-field" if r["addr"] in mf.get("funcs", ()) else "straddle", f, r))
    decl_by = collections.defaultdict(list)
    for d in decl:
        decl_by[int(d["offset"], 16)].append(d)

    out, asserts = [], []
    counts = collections.Counter()
    pad_start = None

    def flush_pad(upto):
        nonlocal pad_start
        if pad_start is not None:
            out.append(f"    uint8_t pad_{pad_start:03x}[0x{upto - pad_start:x}];  // unknown")
            pad_start = None

    used = set()
    for i, f in enumerate(fields):
        rows = per.get(i, [])
        exact = [r for r in rows if r["o"] == f["off"] and r["w"] == f["size"] // (fu.eval_int(f["arr"][1:-1]) or 1 if f["arr"] else 1)]
        if f["arr"]:  # arrays: any element access at element width is exact
            cnt = fu.eval_int(f["arr"][1:-1]) or 1
            ew = f["size"] // cnt
            exact = [r for r in rows if ((r["o"] - f["off"]) % ew == 0 and r["w"] == ew)
                     or (r.get("whole") and r["o"] == f["off"] and r["w"] == f["size"])]
        exact += [r for r in rows if r.get("decay") and r["o"] == f["off"] and r not in exact]
        other = [r for r in rows if r not in exact]
        placeholder = bool(PLACEHOLDER.match(f["name"]))
        if not rows and placeholder:
            if pad_start is None:
                pad_start = f["off"]
            counts["pad"] += 1
            continue
        flush_pad(f["off"])
        ctype, suffix, tnote = c_decl(f)
        fname = f"unk_{f['off']:03x}" if placeholder else f["name"]
        if fname in used:
            fname = f"{fname}_{f['off']:03x}"
        used.add(fname)
        traced_exact = [r for r in exact if r["traced"]]
        if exact:
            status = "confirmed" if traced_exact else "probable"
        elif other:
            status = "partial"
        elif decl_by.get(f["off"]):
            status = "declared"  # declared in a per-file struct, never used: a declaration is not a use
        else:
            status = "provisional"
        if other:
            for r in other:
                if not any(c[2] is r for c in conflicts):
                    conflicts.append(("narrower" if r["w"] and r["w"] < f["size"] else "width", f, r))
        counts[status] += 1
        parts = [f"0x{f['off']:03x} {status}"]
        if traced_exact:
            ev, _ = fmt_ev(traced_exact)
            parts.append(ev)
        elif exact:
            ev, _ = fmt_ev(exact)
            parts.append(f"base only named by its worker: {ev}")
        if other:
            ev, _ = fmt_ev(other)
            widths = sorted({f"{r['ctype']}@+0x{r['o'] - f['off']:x}" for r in other})
            parts.append(f"also as {', '.join(widths[:3])}: {ev}")
        src = "GP4PP" if not placeholder else "GP4PP placeholder"
        if f["note"]:
            src += f" ({f['note']})"
        if f.get("renamed"):
            src = f"renamed (owner ruling 2026-12-08): {f['renamed']}"
        if f.get("ruling"):
            src += f"; {f['ruling']}"
        if tnote:
            src += f"; {tnote}"
        if decl_by.get(f["off"]):
            ds = decl_by[f["off"]]
            src += f"; per-file {ds[0]['struct']}.{ds[0]['base']} in {len({d['addr'] for d in ds})} file(s)"
        out.append(f"    {ctype} {fname}{suffix};  // {': '.join(parts[:1])}: " + " | ".join(parts[1:] + [src])
                   if len(parts) > 1 else f"    {ctype} {fname}{suffix};  // {parts[0]} | {src}")
        asserts.append(f'static_assert(offsetof({name}, {fname}) == 0x{f["off"]:x}, "{name}::{fname}");')
    flush_pad(size)

    guard = f"GP4_TYPES_PROPOSED_{name.upper()}_H"
    hdr = [f"// {name}: proposed shared type (laptop draft, not yet compiled; see docs/types/README.md).",
           CREDIT.rstrip("\n"),
           "// Evidence: build/types/field-usage.tsv (tools/laptop_field_usage.py). Status per field:",
           "//   confirmed   = accessed with this width in accepted code, through a base whose origin is traced",
           "//                 (array/pointer global, car+0x1c/+0x1b8, or a caller: docs/types/traced-bases.tsv)",
           "//   probable    = accessed with this width, but only through bases the worker named car/seg/segment",
           "//   partial     = only part of the field is accessed in accepted code (see conflicts.md)",
           "//   declared    = declared at this offset by a per-file struct in accepted code, never used",
           "//   provisional = GP4PP only",
           f"// Evidence groups: {', '.join(a.group)}" + (f"; per-file structs /{a.struct_re}/" if a.struct_re else "")
           + (f"; base origins /{a.origin_re}/" if a.origin_re else ""),
           "// Owner rulings: docs/types/rulings.json" + (f"; not evidence: {', '.join(rul['exclude_funcs'])}"
                                                       if rul.get("exclude_funcs") else ""),
           f"// Generated by tools/laptop_gen_gp4pp_type.py; checked by tools/laptop_check_layout.py.",
           f"#ifndef {guard}", f"#define {guard}", "", "#include <stddef.h>", "#include <stdint.h>", ""]
    for fw in a.forward:
        hdr.append(f"struct {fw};")
    if a.forward:
        hdr.append("")
    hdr.append("#pragma pack(push, 1)")
    hdr.append(f"// SIZE 0x{size:x}" + (f"  (array stride: {a.stride_evidence})" if a.stride_evidence else "  (GP4PP static_assert)"))
    if a.vtable:
        hdr.append(f"// VTABLE: GP4 {a.vtable}")
    hdr.append(f"struct {name} {{")
    text = "\n".join(hdr + out + ["};", "#pragma pack(pop)", ""] + asserts +
                     [f'static_assert(sizeof({name}) == 0x{size:x}, "sizeof {name}");', "", f"#endif  // {guard}", ""])
    path = ROOT / "include/gp4/types/proposed" / f"{name}.h"
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text)

    # conflicts section
    cpath = ROOT / "docs/types/conflicts.md"
    ctext = cpath.read_text() if cpath.exists() else "# Type conflicts (open)\n\nGenerated sections are rewritten by tools/laptop_gen_gp4pp_type.py; hand-written sections stay.\n"
    sec = [f"<!-- BEGIN {name} (generated) -->", f"## {name}: accepted code vs GP4PP widths", ""]
    kinds = collections.Counter(k for k, _, _ in conflicts)
    sec.append(f"{len(conflicts)} accesses: " + ", ".join(f"{k} {n}" for k, n in sorted(kinds.items()))
               + f"; {len(beyond)} accesses beyond 0x{size:x} on the same bases (other objects or a larger record).")
    sec.append("")
    sec.append("| kind | GP4PP field | accepted access | functions |")
    sec.append("|---|---|---|---|")
    grouped = collections.defaultdict(list)
    for k, f, r in conflicts:
        grouped[(k, f["off"], f["name"], f"{r['ctype']} @0x{r['o']:x}")].append(r)
    order = {"straddle": 0, "multi-field": 1, "width": 2, "narrower": 3}
    for (k, off, fname, accd), rs in sorted(grouped.items(), key=lambda kv: (order.get(kv[0][0], 9), kv[0][1])):
        ev, _ = fmt_ev(rs, 4)
        fobj = fields[starts.index(off)]
        sec.append(f"| {k} | 0x{off:03x} {fobj['type']} {fname} ({fobj['size']} B) | {accd} | {ev} |")
    if beyond:
        sec.append("")
        b = collections.Counter(f"0x{r['o']:x}" for r in beyond)
        sec.append("Beyond the record: " + ", ".join(f"{o} x{n}" for o, n in sorted(b.items(), key=lambda kv: int(kv[0], 16))[:20]))
    sec.append(f"<!-- END {name} (generated) -->")
    block = "\n".join(sec)
    pat = re.compile(rf"<!-- BEGIN {re.escape(name)} \(generated\) -->.*?<!-- END {re.escape(name)} \(generated\) -->", re.S)
    ctext = pat.sub(block, ctext) if pat.search(ctext) else ctext.rstrip("\n") + "\n\n" + block + "\n"
    cpath.write_text(ctext)

    # summary for the README
    summ = json.loads(a.summary.read_text()) if a.summary.exists() else {}
    funcs = sorted({r["addr"] for r in acc if r["o"] < size} | {d["addr"] for d in decl})
    summ[name] = {"header": str(path.relative_to(ROOT)), "size": f"0x{size:x}", "fields": dict(counts),
                  "conflicts": dict(kinds), "beyond": len(beyond), "functions": len(funcs),
                  "sample": funcs[:8], "groups": a.group, "struct_re": a.struct_re, "origin_re": a.origin_re}
    a.summary.write_text(json.dumps(summ, indent=1, sort_keys=True) + "\n")
    print(f"{path.relative_to(ROOT)}: {dict(counts)}; conflicts {dict(kinds)}; beyond {len(beyond)}; "
          f"{len(funcs)} functions")


if __name__ == "__main__":
    sys.exit(main())
