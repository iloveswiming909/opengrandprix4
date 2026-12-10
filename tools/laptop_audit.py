#!/usr/bin/env python3
"""Readability audit of the accepted sources (laptop L4). Read-only.

Reads src/gp4/{asm,c}/**.cpp, build/types/field-usage.tsv (`python tools/laptop_field_usage.py`),
docs/types/traced-bases.tsv, build/types/classes/*.json and the proposed headers in
include/gp4/types/proposed/. Writes docs/types/audit.md and build/types/audit-clusters.tsv.

1. Counts per region and track: files (and occurrences) that use `Unknown_<addr>` structs, `FUN_`
   names of other functions (the file's own `FUN_<addr>` is counted separately as unnamed), raw `GP4_GLOBAL(type, 0x...)` addresses and raw `GP4_FIELD(type, base, 0x...)` offsets.
2. Per-file struct layouts: every `struct Unknown_*` (or other per-file struct) with its declared
   fields {offset: width} (decl rows; padding arrays `uint8_t UnknownXX[n]`/`pad*` left out).
3. Ties: a struct is tied to a proposed header when
     class   it is the `this` struct of a method tied to the class (build/types/classes); a vtable
             slot also held by vtables outside the class family (a shared stub) does not count, or
     traced  its function has a traced car/sector base (docs/types/traced-bases.tsv) and at least
             half of its fields (3 or more) agree with that header's offsets and widths;
   otherwise `layout` when 6 or more fields and at least 80% of them agree with one header (two
   of them at offset 0x40 or more) and none conflicts with it, else none. A layout match is NOT a
   tie (owner ruling 2026-12-09 (2)): it never gives a cluster its header and never joins groups;
   it is counted separately and listed as a possible adopter only.
4. Clusters: structs joined when they share at least 3 (offset, width) fields, agree on at least
   half of the smaller layout, and have no offset declared with two different widths; groups tied
   to two different headers are never merged, and an untied struct joins a group with a header
   only if 3 or more of its fields, and at least half of them, agree with that header and none
   conflicts.
   Each cluster gets its proposed header (the class or traced tie of its members) or "no shared
   type yet"; its tied size is the number of files whose struct has that tie (the file count is an
   upper bound: clusters chain through shared fields). The top 20 clusters with no shared type, by
   file count, are the next headers.

    python tools/laptop_audit.py
"""
from __future__ import annotations

import collections
import csv
import json
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from laptop_class_status import MEMBER, size_of  # noqa: E402

from laptop_freshness import LABEL_NOW, LABEL_EXTENTS, LABEL_FROZEN  # noqa: E402  (tools/ is sys.path[0])

SRC = ROOT / "src" / "gp4"
FU = ROOT / "build" / "types" / "field-usage.tsv"
TRACED = ROOT / "docs" / "types" / "traced-bases.tsv"
CLS = ROOT / "build" / "types" / "classes"
HDR = ROOT / "include" / "gp4" / "types" / "proposed"
OUT = ROOT / "docs" / "types" / "audit.md"
TSV = ROOT / "build" / "types" / "audit-clusters.tsv"
REGIONS = [(0x401000, 0x446160, "R1"), (0x446160, 0x510000, "R2"), (0x510000, 0x560000, "R3"),
           (0x560000, 0x5a4000, "R4"), (0x5a4000, 0x5da800, "R5"), (0x5da800, 0x5f0000, "R6")]
UNK = re.compile(r"\bUnknown_[0-9A-Fa-f]{2,8}\w*")
FUN = re.compile(r"\bFUN_[0-9A-Fa-f]{6,8}\b")
RAW_G = re.compile(r"GP4_GLOBAL\(\s*[^,()]+(?:\([^)]*\))?[^,()]*,\s*0x[0-9A-Fa-f]+")
RAW_F = re.compile(r"GP4_FIELD\(\s*[^,()]+,\s*[^,()]+,\s*(?:0x[0-9A-Fa-f]+|\d+)\s*\)")
SELF = re.compile(r"__(?:fastcall|thiscall)\s+\w+\(\s*(?:const\s+)?(\w+)\s*\*\s*\w+")
PAD = re.compile(r"^(Unknown[0-9A-Fa-f]*|pad\w*|_pad\w*|Pad\w*|gap\w*|reserved\w*)$")
TRACE_HDR = {"car": "CarDynamicData", "sector": "TrackSector"}


def region(a):
    return next((r for s, e, r in REGIONS if s <= a < e), "-")


def header_layouts():
    out = {}
    for h in sorted(HDR.glob("*.h")):
        struct, lay = None, {}
        for ln in h.read_text().splitlines():
            sm = re.match(r"\s*struct\s+(\w+)\s*\{", ln)
            if sm:
                if struct and lay:
                    out[struct] = lay
                struct, lay = sm.group(1), {}
            m = MEMBER.match(ln)
            if m and struct:
                _, ctype, stars, _, arr, off, *_ = m.groups()
                w = size_of(ctype, stars, arr)
                if w:
                    lay[int(off, 16)] = w
        if struct and lay:
            out[struct] = lay
    return out


def agree(a, b):
    return sum(1 for o, w in a.items() if b.get(o) == w)


def conflict(a, b):
    return any(o in b and b[o] != w for o, w in a.items())


def adoption_section() -> list[str]:
    """Session 11: the summaries tools/laptop_adoption.py wrote (docs/types/adoption-<T>.json).
    Session 14: files and accesses split by kind (raw / member, owner answer 2026-12-10 (4)); the
    notes written under the table in docs/types/audit.md (re-run records) are kept."""
    rows = []
    for jp in sorted((ROOT / "docs" / "types").glob("adoption-*.json")):
        s = json.loads(jp.read_text())
        mism = ", ".join(f"{k} {n}" for k, n in s["mismatches"].items()) or "none"
        rows.append(f"| `{jp.stem[len('adoption-'):]}` | `{jp.with_suffix('.tsv').name}` | {s['files']} "
                    f"({s.get('files_raw', '-')} / {s.get('files_member', '-')}) | {s['accesses']} "
                    f"({s.get('accesses_raw', '-')} / {s.get('accesses_member', '-')}) | {s['offsets']} | "
                    f"{s['offsets_without_field']} | {s['header_fields_used']} / {s['header_fields']} | "
                    f"{s['files_with_mismatch']} | {mism} |")
    if not rows:
        return []
    end = "padding in the header)."
    old = OUT.read_text().splitlines() if OUT.exists() else []
    notes = []
    if end in old:
        notes = old[old.index(end) + 1:]
        while notes and not notes[0].strip():
            notes.pop(0)
        cut = next((i for i, ln in enumerate(notes) if ln.startswith("## ")), len(notes))
        notes = notes[:cut]
        while notes and not notes[-1].strip():
            notes.pop()
    return ["## 4. Adoption lists (phase 6 work list)", "",
            "Accepted files that reach a proposed type on a traced or class-tied base (`tools/laptop_adoption.py`;",
            "same evidence selection as the header generator). Each row of a TSV maps the offsets one file uses,",
            "of one kind, to the header fields they fall in (name, width, status), with any width mismatch. The",
            "`kind` column says how the file reaches them: *raw* (`GP4_FIELD` / `GP4_GLOBAL` at an address) or",
            "*member* (a per-file struct member); phase 6 replaces both with the header's members. A file with",
            "both kinds has two rows, so the raw and member file counts can add up to more than the total.", "",
            "| type | list | files (raw / member) | accesses (raw / member) | offsets | offsets with no header field | "
            "header fields used / named | files with a mismatch | mismatches |",
            "|---|---|---|---|---|---|---|---|---|"] + rows + [
            "", "Mismatch kinds: *narrower* (an interior or narrower read of a wider field, e.g. the high word of a",
            "16.16 value: adopt through the field, then shift or cast), *multi-field* (a wide access the owner ruled",
            "multi-field: keep a cast or a union-free helper), *straddle* (not yet ruled), *pad* (the offset is",
            end, ""] + (notes + [""] if notes else [])


def main():
    # ---- 1. counts --------------------------------------------------------------------------
    files = sorted(p for p in SRC.glob("*/[0-9a-f][0-9a-f][0-9a-f][0-9a-f]/*.cpp") if p.parts[-3] in ("asm", "c"))
    cnt = collections.defaultdict(collections.Counter)   # (region, track) -> metric -> files
    occ = collections.defaultdict(collections.Counter)   # (region, track) -> metric -> occurrences
    for p in files:
        key = (region(int(p.stem, 16)), p.parts[-3])
        t = p.read_text(errors="replace")
        cnt[key]["files"] += 1
        if re.search(rf"\bFUN_{p.stem}\b", t, re.I):
            cnt[key]["self_unnamed"] += 1
        own = f"FUN_{p.stem}".lower()
        for name, rx in (("unknown_struct", UNK), ("fun_name", FUN), ("raw_global", RAW_G), ("raw_field", RAW_F)):
            hits = rx.findall(t)
            if name == "fun_name":  # the file's own function keeps FUN_ until it is named; count callees
                hits = [h for h in hits if h.lower() != own]
            n = len(hits)
            if n:
                cnt[key][name] += 1
                occ[key][name] += n

    # ---- 2. per-file struct layouts --------------------------------------------------------
    lay = collections.defaultdict(dict)      # (addr, struct) -> {off: width}
    used = collections.defaultdict(int)      # (addr, struct) -> member uses
    with open(FU, newline="") as fh:
        for r in csv.DictReader(fh, delimiter="\t"):
            if not r["struct"] or not re.fullmatch(r"0x[0-9a-fA-F]+", r["offset"]) or r.get("note") == "beyond size":
                continue
            k = (r["addr"], r["struct"])
            if r["rw"] == "decl":
                if PAD.match(r["base"]) and r["ctype"].replace("const ", "").startswith(("uint8_t[", "char[")):
                    continue
                w = size_of(r["ctype"])
                if w:
                    lay[k][int(r["offset"], 16)] = w
            else:
                used[k] += 1
    lay = {k: v for k, v in lay.items() if v}

    # ---- 3. ties -------------------------------------------------------------------------------
    hdrs = header_layouts()
    traced = collections.defaultdict(set)
    traced_struct = collections.defaultdict(set)
    with open(TRACED, newline="") as fh:
        for r in csv.DictReader(fh, delimiter="\t"):
            if r["status"] == "traced":
                # session 23 (owner answer 2026-12-10 (13.2)): a row that came only from per-file member bases names
                # its structs; it ties those structs, not the whole function (as the cluster traces below)
                if r.get("struct"):
                    for st in r["struct"].split("/"):
                        traced_struct[(r["func"], st)].add(TRACE_HDR.get(r["kind"], r["kind"]))
                else:
                    traced[r["func"]].add(TRACE_HDR.get(r["kind"], r["kind"]))
    # owner answer 2026-12-10 (12.2): cluster bases traced by tools/laptop_trace_clusters.py. Each row names the
    # per-file struct whose register was traced, so the tie is per (function, struct): 0x00427579 has a car in esi
    # (struct Mode) and a sector in edi (struct Pair), and each struct gets only its own register's kind.
    ctr = ROOT / "docs" / "types" / "cluster-traces.tsv"
    if ctr.exists():
        with open(ctr, newline="") as fh:
            for r in csv.DictReader(fh, delimiter="\t"):
                if r["status"] == "traced":
                    traced_struct[(r["func"], r["struct"])].add(TRACE_HDR.get(r["kind"], r["kind"]))
    # session 15: the 0x006380d8 array (tools/laptop_rec300.py): functions with a global, traced or
    # proved alias tie (session 16; was a hand-checked list) to Rec300_006380d8 count as traced ties too
    rec300 = ROOT / "build" / "types" / "rec300-evidence.json"
    if rec300.exists():
        for x in json.loads(rec300.read_text())["evidence"]:
            if x["tie"] != "untied":
                traced[x["addr"]].add("Rec300_006380d8")
    class_this = {}
    hdr_of_scan = {"HandleTable": "SlotTable", "VoiceManager": "VoiceSlotTable", "FontManager": "FontManager",
                   "ResourceCache": "ResourceCache", "V0x005f9a40": "CAAudioDriverDX8EAX",
                   "V0x005f9eb8": "CAAudioDriverDX8EAX", "V0x005f9c80": "CAAudioDriverDX8EAX"}
    # vtables holding each function (split vtables, read from GP4.exe); a slot shared with vtables
    # outside the class family (a generic stub such as 0x004aa530, in 20 vtables) is no tie
    import pefile
    import struct as st
    pe = pefile.PE(str(ROOT / "Grand-Prix-4" / "Grand Prix 4" / "GP4.exe"), fast_load=True)
    held = collections.defaultdict(set)
    for row in json.loads((CLS / "_vtables_split.json").read_text()):
        n, va = row[1], int(row[2], 16)
        off = pe.get_offset_from_rva(va - pe.OPTIONAL_HEADER.ImageBase)
        for k in range(n):
            held[f"0x{st.unpack_from('<I', pe.__data__, off + 4 * k)[0]:08x}"].add(f"0x{va:08x}")
    scans = []
    for j in sorted(CLS.glob("*.json")):
        d = json.loads(j.read_text())
        if isinstance(d, dict) and "methods" in d:
            scans.append(d)
    family = collections.defaultdict(set)
    for d in scans:
        if d.get("vtable"):
            family[hdr_of_scan.get(d["name"], d["name"])].add(d["vtable"])
    n_shared = 0
    for d in scans:
        h = hdr_of_scan.get(d["name"], d["name"])
        for m, info in d["methods"].items():
            if held.get(m) and not held[m] <= family[h]:
                n_shared += 1
                continue
            src = info.get("src")
            if src and (ROOT / src).exists():
                sm = SELF.search((ROOT / src).read_text(errors="replace"))
                if sm:
                    class_this[(m, sm.group(1))] = h
    tie = {}
    for k, v in lay.items():
        if k in class_this:
            tie[k] = ("class", class_this[k])
            continue
        best = None
        for h in sorted(traced.get(k[0], set()) | traced_struct.get(k, set())):
            if h in hdrs:
                a = agree(v, hdrs[h])
                if a >= 3 and a * 2 >= len(v):
                    best = ("traced", h)
        if not best and len(v) >= 6:
            cands = sorted(((agree(v, hl), h) for h, hl in hdrs.items() if not conflict(v, hl)), reverse=True)
            deep = lambda h: sum(1 for o, w in v.items() if o >= 0x40 and hdrs[h].get(o) == w)  # noqa: E731
            if cands and cands[0][0] >= 6 and cands[0][0] * 10 >= 8 * len(v) and deep(cands[0][1]) >= 2:
                best = ("layout", cands[0][1])
        tie[k] = best or ("none", "")

    # ---- 4. clusters ---------------------------------------------------------------------------
    keys = sorted(lay)
    idx = {k: i for i, k in enumerate(keys)}
    parent = list(range(len(keys)))

    def find(i):
        while parent[i] != i:
            parent[i] = parent[parent[i]]
            i = parent[i]
        return i

    inv = collections.defaultdict(list)
    for k in keys:
        for o, w in lay[k].items():
            if o:
                inv[(o, w)].append(idx[k])
    pairs = collections.Counter()
    for (o, w), members in inv.items():
        if len(members) > 300:  # too common to tell types apart (e.g. a dword at +4)
            continue
        for x in range(len(members)):
            for y in range(x + 1, len(members)):
                pairs[(members[x], members[y])] += 1
    TIED = ("class", "traced")  # layout-only matches are not ties
    ghdr = {idx[k]: tie[k][1] for k in keys if tie[k][0] in TIED}  # root -> header of the group
    for (x, y), n in sorted(pairs.items(), key=lambda kv: (-kv[1], kv[0])):
        if n < 3:
            continue
        a, b = lay[keys[x]], lay[keys[y]]
        if conflict(a, b) or agree(a, b) * 2 < min(len(a), len(b)):
            continue
        rx, ry = find(x), find(y)
        hx, hy = ghdr.get(rx), ghdr.get(ry)
        if rx == ry or (hx and hy and hx != hy):  # never merge groups tied to different headers
            continue
        h = hx or hy
        if h and h in hdrs and not hx == hy:  # an untied struct joins a header's group only if it fits it
            side = b if hx else a
            if conflict(side, hdrs[h]) or agree(side, hdrs[h]) < 3 or agree(side, hdrs[h]) * 2 < len(side):
                continue
        parent[rx] = ry
        if hx and not hy:
            ghdr[ry] = hx
    groups = collections.defaultdict(list)
    for k in keys:
        groups[find(idx[k])].append(k)

    clusters = []
    for g in groups.values():
        funcs = sorted({k[0] for k in g})
        ties = collections.Counter(tie[k][1] for k in g if tie[k][0] in TIED)
        kinds = collections.Counter(tie[k][0] for k in g if tie[k][0] in TIED)
        prop = ties.most_common(1)[0][0] if ties else ""
        tied_files = len({k[0] for k in g if tie[k][0] in TIED and tie[k][1] == prop}) if prop else 0
        tied_regions = collections.Counter(region(int(f, 16)) for f in {k[0] for k in g
                                           if tie[k][0] in TIED and tie[k][1] == prop})
        adopt = collections.Counter(tie[k][1] for k in g if tie[k][0] == "layout")
        union = collections.Counter()
        for k in g:
            union.update(lay[k].items())
        common = sorted((o, w) for (o, w), n in union.items() if n * 2 >= len(g))
        span = max((o + w for o, w in union), default=0)
        names = collections.Counter(re.sub(r"^Unknown_[0-9A-Fa-f]+_?", "", k[1]) or "-" for k in g)
        clusters.append({"files": len(funcs), "structs": len(g), "header": prop, "tied_files": tied_files,
                         "tied_regions": dict(tied_regions),
                         "adopters": ",".join(f"{h}:{n}" for h, n in adopt.most_common()),
                         "tie": ",".join(f"{t}:{n}" for t, n in sorted(kinds.items())),
                         "regions": dict(collections.Counter(region(int(f, 16)) for f in funcs)),
                         "role_names": ",".join(n for n, _ in names.most_common(3)),
                         "common_fields": len(common), "span": span, "uses": sum(used[k] for k in g),
                         "sample": funcs[:5], "layout": common[:12]})
    clusters.sort(key=lambda c: (-c["files"], c["sample"]))

    TSV.parent.mkdir(parents=True, exist_ok=True)
    with open(TSV, "w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["cluster", "files", "tied_files", "structs", "proposed_header", "tie", "possible_adopter",
                    "regions", "role_names", "common_fields", "span", "member_uses", "sample", "layout_common"])
        for i, c in enumerate(clusters):
            w.writerow([i, c["files"], c["tied_files"], c["structs"], c["header"] or "no shared type yet", c["tie"],
                        c["adopters"],
                        ",".join(f"{r}:{n}" for r, n in sorted(c["regions"].items())), c["role_names"],
                        c["common_fields"], f"0x{c['span']:x}", c["uses"], ",".join(c["sample"]),
                        " ".join(f"+0x{o:x}:{w_}" for o, w_ in c["layout"])])

    # ---- report --------------------------------------------------------------------------------
    regions_ = [r for _, _, r in REGIONS]
    L = ["# Readability audit (laptop L4)", "",
         "Generated by `tools/laptop_audit.py` (read-only; re-run after `python tools/laptop_field_usage.py`).",
         "Scope: accepted sources in `src/gp4/asm` and `src/gp4/c`. This is the work list for phase 6 of",
         "`docs/OPTIMISATION-PLAN.md`: replace per-file structs with shared types, `FUN_` callees with names,",
         "raw addresses and offsets with named globals and fields.",
         "Sources: the accepted files in git; class ties from `build/types/classes/` (function states: "
         f"{LABEL_NOW}); traced bases (`docs/types/traced-bases.tsv`), class scans and per-file field usage use "
         f"{LABEL_EXTENTS} and the {LABEL_FROZEN} for call edges.", "",
         "## 1. Raw names and addresses", "",
         "Files using each construct (occurrences in brackets), by region and track.", "",
         "| region | track | files | own name still `FUN_` | `Unknown_*` structs | `FUN_` callees | raw `GP4_GLOBAL` | raw `GP4_FIELD` |",
         "|---|---|---|---|---|---|---|---|"]
    tot, toto = collections.Counter(), collections.Counter()
    for r in regions_:
        for tr in ("asm", "c"):
            c, o = cnt.get((r, tr)), occ.get((r, tr), collections.Counter())
            if not c:
                continue
            tot.update(c)
            toto.update(o)
            L.append(f"| {r} | {tr} | {c['files']} | {c['self_unnamed']} | " + " | ".join(
                f"{c[m]} ({o[m]:,})" for m in ("unknown_struct", "fun_name", "raw_global", "raw_field")) + " |")
    L.append("| **all** | | **{}** | **{}** | ".format(tot["files"], tot["self_unnamed"]) + " | ".join(
        f"**{tot[m]}** ({toto[m]:,})" for m in ("unknown_struct", "fun_name", "raw_global", "raw_field")) + " |")
    ntie = collections.Counter(t for t, _ in tie.values())
    nh = collections.Counter(h for t, h in tie.values() if t != "none")
    L += ["", "## 2. Per-file structs and ties", "",
          f"{len(lay):,} per-file structs with declared fields, in {len({k[0] for k in lay}):,} files. Tied to a",
          f"proposed header: {ntie['class']} by class, {ntie['traced']} by a traced base. Counted separately, not ties:",
          f"{ntie['layout']} match a header by layout only (possible adopters; owner ruling 2026-12-09 (2): layout-only",
          f"ties stay out of the evidence). {ntie['none']:,} match nothing. {n_shared} scanned methods are vtable slots",
          "shared with vtables outside their class family (generic stubs) and give no class tie.", "",
          "| header | tied structs (class / traced) | layout only (possible adopters) |", "|---|---|---|"]
    for h in sorted(nh, key=lambda x: -nh[x]):
        c = collections.Counter(t for t, hh in tie.values() if hh == h)
        L.append(f"| {h} | {c['class'] + c['traced']} ({c['class']} / {c['traced']}) | {c['layout']} |")
    with_hdr = [c for c in clusters if c["header"]]
    no_hdr = [c for c in clusters if not c["header"] and c["files"] >= 2]
    single = sum(1 for c in clusters if not c["header"] and c["files"] < 2)
    L += ["", "## 3. Clusters", "",
          f"{len(clusters):,} clusters: {len(with_hdr)} with a proposed header, {len(no_hdr)} with no shared type yet",
          f"and two or more files, {single:,} single-file structs with no match. Full list:",
          "`build/types/audit-clusters.tsv` (regenerated, not committed).", "",
          "### Clusters a proposed header would replace", "",
          "Files: the cluster's size, an upper bound. Tied: files whose struct has a class or traced tie to",
          "the header (the evidence). Possible adopters: structs in the cluster matching a header by layout only.", "",
          "| files | tied files (by region) | structs | header | tie | possible adopters | regions | sample |",
          "|---|---|---|---|---|---|---|---|"]
    for c in with_hdr[:15]:
        L.append(f"| {c['files']} | {c['tied_files']} ({', '.join(f'{r}:{n}' for r, n in sorted(c['tied_regions'].items()))}) "
                 f"| {c['structs']} | {c['header']} | {c['tie']} | {c['adopters'] or '-'} | "
                 f"{', '.join(f'{r}:{n}' for r, n in sorted(c['regions'].items()))} | {', '.join(c['sample'][:3])} |")
    L += ["", "### Top 20 clusters with no shared type (candidates for the next headers)", "",
          "| # | files | structs | role names | possible adopters | regions | common fields | span | member uses | sample | common layout (offset:width) |",
          "|---|---|---|---|---|---|---|---|---|---|---|"]
    for i, c in enumerate(no_hdr[:20], 1):
        L.append(f"| {i} | {c['files']} | {c['structs']} | {c['role_names']} | {c['adopters'] or '-'} | "
                 f"{', '.join(f'{r}:{n}' for r, n in sorted(c['regions'].items()))} | {c['common_fields']} | "
                 f"0x{c['span']:x} | {c['uses']} | {', '.join(c['sample'][:3])} | "
                 f"{' '.join(f'+0x{o:x}:{w_}' for o, w_ in c['layout'][:8])} |")
    L += ["", "Method: clusters join structs that share 3 or more (offset, width) fields, agree on at least",
          "half of the smaller layout and never declare one offset with two widths; (offset, width) keys shared by",
          "more than 300 structs are ignored as too common, and groups tied to different headers are never merged. Clustering is evidence for a shared type, not proof:",
          "a header still needs a traced or class-tied base for its fields to be confirmed (evidence rule of",
          "2026-12-09). Large clusters can chain through shared fields, so treat their file counts as upper bounds",
          "and the tied counts as the evidence.", ""]
    cdd = next((c for c in clusters if c["header"] == "CarDynamicData"), None)
    if cdd:
        L += [f"**CarDynamicData cluster**: {cdd['files']} files (upper bound; session 6 reported 172, which included",
              f"R5 files), of which **{cdd['tied_files']}** are tied by a traced base or class "
              f"({', '.join(f'{r}:{n}' for r, n in sorted(cdd['tied_regions'].items()))}); cluster regions: "
              f"{', '.join(f'{r}:{n}' for r, n in sorted(cdd['regions'].items()))}.", ""]
    L += adoption_section()
    OUT.write_text("\n".join(L))
    print(f"{len(files)} files; {len(lay)} structs; ties {dict(ntie)}; {len(clusters)} clusters, "
          f"{len(with_hdr)} with header, {len(no_hdr)} multi-file without; totals {dict(tot)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
