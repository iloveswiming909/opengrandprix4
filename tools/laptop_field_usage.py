#!/usr/bin/env python3
"""Field-usage evidence from accepted sources (read-only, streaming).

Scans every accepted reconstruction in src/gp4/{c,asm}/ for

  GP4_FIELD(type, base, off)   -> a field of the object at `base`
  GP4_GLOBAL(type, addr)       -> a global (base "GLOBAL", offset = addr)
  GP4_ARRAY(type, addr)        -> a global array (base "ARRAY")
  struct Unknown_<x> { ... }   -> a per-file struct (one row per member, offset computed)

and writes build/types/field-usage.tsv (gitignored):

  addr  file  base  base_origin  offset  ctype  rw  struct  vtables  region

* rw is read from the text around the access: w (plain `=`), rw (compound assignment, ++/--),
  a (address taken with `&`), r (anything else), decl (a struct member declaration).
* base_origin is the right-hand side of the first assignment to the base variable in the file,
  compacted (e.g. `reinterpret_cast<uint8_t*>(r->esi)` or `GP4_ARRAY(uint8_t,0x0066fef0)+i*0x41c`):
  it is what lets rows from different files be grouped as "the same base object". A base
  assigned more than once in the file is prefixed `multi|` and never grouped by its origin.
* vtables lists the vtables (from tools/t3/boundaries.py's scan) that contain the function as a
  method; docs/t3/vtables.json caches that scan (vtable address -> methods).

With --groups it also writes docs/types/field-usage-groups.tsv, one row per (group, offset):
the group is the global address the base comes from when base_origin names one (e.g.
`g:0x0066fef0`), else `vt:<vtable>` for methods of one vtable using `this`/`self`/ecx, else
`name:<region>:<base name>`.

Files are read one at a time; memory stays small. Only `src/` and the frozen ledger (read-only,
for regions) are read.
"""
from __future__ import annotations

import argparse
import collections
import csv
import json
import pathlib
import re
import sqlite3
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
SRC = ROOT / "src" / "gp4"
DB = ROOT / "state" / "gp4re.sqlite"
OUT = ROOT / "build" / "types" / "field-usage.tsv"  # gitignored; regenerate with this tool
GROUPS = ROOT / "docs" / "types" / "field-usage-groups.tsv"
VTCACHE = ROOT / "docs" / "t3" / "vtables.json"

TYPE_SIZE = {
    "int8_t": 1, "uint8_t": 1, "char": 1, "signed char": 1, "unsigned char": 1, "bool": 1,
    "int16_t": 2, "uint16_t": 2, "short": 2, "unsigned short": 2, "wchar_t": 2,
    "int32_t": 4, "uint32_t": 4, "int": 4, "unsigned": 4, "unsigned int": 4, "long": 4,
    "unsigned long": 4, "float": 4, "uintptr_t": 4, "intptr_t": 4, "size_t": 4,
    "int64_t": 8, "uint64_t": 8, "double": 8, "long double": 8,
}

CALL_RE = re.compile(r"\bGP4_(FIELD|GLOBAL|ARRAY)\s*\(")
STRUCT_RE = re.compile(r"\bstruct\s+(Unknown_\w+)\s*\{")
MEMBER_RE = re.compile(r"^\s*([A-Za-z_][\w:\s]*?[\w*])\s*(\*?)\s*([A-Za-z_]\w*)\s*(?:\[([^\]]+)\])?\s*;")


def split_args(text: str, i: int):
    """text[i] is just after '('. Return (args, index after ')')."""
    depth, cur, args = 0, [], []
    while i < len(text):
        ch = text[i]
        if ch in "([{<" and not (ch == "<" and text[i:i + 2] in ("<<", "<=")):
            depth += 1 if ch != "<" or re.match(r"<\s*[\w:]", text[i:i + 3]) else 0
            cur.append(ch)
        elif ch in ")]}>" and not (ch == ">" and (text[i:i + 2] in (">>", ">=") or text[i - 1] == "-")):
            if ch == ")" and depth == 0:
                args.append("".join(cur).strip())
                return args, i + 1
            depth -= 1 if ch != ">" else (1 if depth > 0 else 0)
            cur.append(ch)
        elif ch == "," and depth == 0:
            args.append("".join(cur).strip())
            cur = []
        else:
            cur.append(ch)
        i += 1
    return args, i


def eval_int(expr: str):
    e = expr.strip().replace("u", "").replace("U", "")
    if re.fullmatch(r"[0-9a-fA-FxX+\-*() ]+", e):
        try:
            return int(eval(e, {"__builtins__": {}}, {}))  # noqa: S307 - digits and + - * only
        except Exception:
            return None
    return None


def classify_rw(text: str, start: int, end: int) -> str:
    before = text[max(0, start - 3):start].rstrip()
    after = text[end:end + 4].lstrip()
    if before.endswith("++") or before.endswith("--") or after.startswith(("++", "--")):
        return "rw"
    if re.match(r"(<<|>>|[-+*/%&|^])=", after):
        return "rw"
    if after.startswith("=") and not after.startswith("=="):
        return "w"
    if before.endswith("&") and not before.endswith("&&"):
        return "a"
    return "r"


def compact(s: str) -> str:
    return re.sub(r"\s+", "", s)[:160]


def origin_of(text: str, base: str) -> str:
    name = re.match(r"[A-Za-z_]\w*$", base)
    if not name:
        return compact(base)
    ms = re.findall(r"(?<![\w.>])" + re.escape(base) + r"\s*=(?!=)\s*([^;]+);", text)
    if not ms:
        return ""
    # A base assigned more than once may point at different objects: marked, not grouped by origin.
    return ("multi|" if len(set(map(compact, ms))) > 1 else "") + compact(ms[0])


def struct_rows(text: str):
    for m in STRUCT_RE.finditer(text):
        name, i, depth = m.group(1), m.end(), 1
        j = i
        while j < len(text) and depth:
            depth += {"{": 1, "}": -1}.get(text[j], 0)
            j += 1
        off, ok = 0, True
        for line in text[i:j - 1].split(";"):
            mm = MEMBER_RE.match(line.strip() + ";")
            if not mm:
                continue
            ctype = " ".join(mm.group(1).split()) + mm.group(2)
            size = 4 if ctype.endswith("*") else TYPE_SIZE.get(ctype)
            count = eval_int(mm.group(4)) if mm.group(4) else 1
            if size is None or count is None:
                ok = False
            yield name, (off if ok else None), ctype + (f"[{mm.group(4)}]" if mm.group(4) else ""), mm.group(3)
            if ok:
                off += size * count


def load_vtables(refresh: bool):
    if VTCACHE.exists() and not refresh:
        return {int(k, 16): [int(m, 16) for m in v] for k, v in json.loads(VTCACHE.read_text()).items()}
    sys.path.insert(0, str(ROOT / "tools" / "t3"))
    import boundaries  # noqa: E402  (existing tool, used read-only)
    import objects  # noqa: E402
    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    starts = {a for (a,) in con.execute("SELECT addr FROM functions")}
    vts = {va: meths for va, meths in boundaries.vtables(objects.EXE, starts)}
    VTCACHE.parent.mkdir(parents=True, exist_ok=True)
    VTCACHE.write_text(json.dumps({f"0x{k:08x}": [f"0x{m:08x}" for m in v] for k, v in sorted(vts.items())},
                                  indent=0) + "\n")
    return vts


def load_regions():
    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    return sorted((s, e, lab) for s, e, lab in con.execute("SELECT start, end_addr, label FROM regions"))


def region_of(addr, regions):
    for s, e, lab in regions:
        if s <= addr < e:
            return lab.split("-")[0]
    return ""


def scan(out_path, vts, regions):
    meth = collections.defaultdict(list)
    for va, ms in vts.items():
        for m in ms:
            if f"0x{va:08x}" not in meth[m]:
                meth[m].append(f"0x{va:08x}")
    n_files = n_rows = 0
    with open(out_path, "w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["addr", "file", "base", "base_origin", "offset", "ctype", "rw", "struct",
                    "vtables", "region"])
        for f in sorted(SRC.glob("*/[0-9a-f][0-9a-f][0-9a-f][0-9a-f]/*.cpp")):
            try:
                addr = int(f.stem, 16)
            except ValueError:
                continue
            text = f.read_text(errors="replace")
            text_nc = re.sub(r"//[^\n]*", "", text)
            rel = str(f.relative_to(ROOT))
            vt, reg = ",".join(meth.get(addr, [])), region_of(addr, regions)
            n_files += 1
            origins = {}
            for m in CALL_RE.finditer(text_nc):
                kind = m.group(1)
                args, end = split_args(text_nc, m.end())
                if kind == "FIELD" and len(args) == 3:
                    ctype, base, off = args
                    if base not in origins:
                        origins[base] = origin_of(text_nc, base)
                    o = eval_int(off)
                    w.writerow([f"0x{addr:08x}", rel, compact(base), origins[base],
                                f"0x{o:x}" if o is not None else compact(off), " ".join(ctype.split()),
                                classify_rw(text_nc, m.start(), end), "", vt, reg])
                    n_rows += 1
                elif kind in ("GLOBAL", "ARRAY") and len(args) == 2:
                    ctype, ga = args
                    o = eval_int(ga)
                    w.writerow([f"0x{addr:08x}", rel, kind, "", f"0x{o:08x}" if o is not None else compact(ga),
                                " ".join(ctype.split()), classify_rw(text_nc, m.start(), end), "", vt, reg])
                    n_rows += 1
            for sname, off, ctype, member in struct_rows(text_nc):
                w.writerow([f"0x{addr:08x}", rel, member, "", f"0x{off:x}" if off is not None else "?",
                            ctype, "decl", sname, vt, reg])
                n_rows += 1
    return n_files, n_rows


GLOBAL_IN_ORIGIN = re.compile(r"GP4_(?:ARRAY|GLOBAL)\([^,]+,(0x[0-9a-fA-F]+)\)|\b(0x00[5-9a-b][0-9a-fA-F]{5})\b")


def group_key(row):
    o = row["base_origin"]
    m = None if o.startswith("multi|") else GLOBAL_IN_ORIGIN.search(o)
    if m:
        return f"g:0x{int(m.group(1) or m.group(2), 16):08x}"
    if row["vtables"] and (row["base"] in ("this", "self", "obj", "object") or "ecx" in o or "ecx" in row["base"]):
        return f"vt:{row['vtables'].split(',')[0]}"
    return f"name:{row['region']}:{row['base']}"


def groups(in_path, out_path):
    agg = {}
    with open(in_path, newline="") as fh:
        for row in csv.DictReader(fh, delimiter="\t"):
            if row["base"] in ("GLOBAL", "ARRAY") or row["rw"] == "decl":
                continue
            k = (group_key(row), row["offset"])
            a = agg.setdefault(k, {"types": collections.Counter(), "rw": collections.Counter(),
                                   "funcs": set()})
            a["types"][row["ctype"]] += 1
            a["rw"][row["rw"]] += 1
            a["funcs"].add(row["addr"])

    def okey(k):
        try:
            return (k[0], int(k[1], 16))
        except ValueError:
            return (k[0], 1 << 40)
    with open(out_path, "w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["group", "offset", "n_funcs", "types", "rw", "sample_funcs"])
        for k in sorted(agg, key=okey):
            a = agg[k]
            w.writerow([k[0], k[1], len(a["funcs"]),
                        ",".join(f"{t}:{n}" for t, n in a["types"].most_common()),
                        ",".join(f"{t}:{n}" for t, n in sorted(a["rw"].items())),
                        ",".join(sorted(a["funcs"])[:8])])
    return len(agg)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--out", type=pathlib.Path, default=OUT)
    ap.add_argument("--groups", action="store_true")
    ap.add_argument("--refresh-vtables", action="store_true")
    a = ap.parse_args()
    a.out.parent.mkdir(parents=True, exist_ok=True)
    vts = load_vtables(a.refresh_vtables)
    n_files, n_rows = scan(a.out, vts, load_regions())
    print(f"scanned {n_files} files, {n_rows} rows -> {a.out.relative_to(ROOT)}")
    if a.groups:
        print(f"{groups(a.out, GROUPS)} (group, offset) rows -> {GROUPS.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
