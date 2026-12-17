"""Readability lint for new accepts (phase 3, C3; AGENTS.md rule 3). Run on candidates only
(`work try` / `work accept`), never on regress of the existing accepted files.

1. **Shared type instead of a per-file struct.** A candidate fails when it declares a per-file
   struct named `Unknown_<addr>[_Suffix]` (its own object) for a function that is tied to an adopted type in
   include/gp4/types/ (it belongs to the type's class cluster, gp4re/clusters.py, or it is in
   the type's adoption list, docs/types/adoption-<Type>.tsv), and two or more of the struct's named
   members sit at offsets of fields of that type with the same widths: the shared type covers
   it. A layout-only match with no tie never counts (owner ruling 2026-12-09 (2)).
2. **Naming conventions** (in the spirit of isledecomp's ncc):
   - the GP4_IMPL name is the ledger's name for the function when it has one, else `FUN_<addr>`
     (8 lowercase hex digits);
   - type names (struct/class/union/enum, typedef/using) start with an upper-case letter or are
     `Unknown_*`; no identifier starts with `__` or `_` + upper case (reserved);
   - a per-file struct must not take the name of an adopted type (that is a redefinition).
"""
from __future__ import annotations

import csv
import re
from functools import lru_cache
from pathlib import Path

from .paths import REPO

TYPES_DIR = REPO / "include" / "gp4" / "types"
ADOPTION = REPO / "docs" / "types"
W = {"uint8_t": 1, "int8_t": 1, "char": 1, "bool": 1, "uint16_t": 2, "int16_t": 2, "uint32_t": 4,
     "int32_t": 4, "float": 4, "int": 4, "unsigned": 4, "double": 8, "uint64_t": 8, "int64_t": 8}

STRUCT_RE = re.compile(r"\b(?:struct|class)\s+(\w+)\s*(?::[^{]*)?\{(.*?)\};", re.S)
MEM_RE = re.compile(r"^\s*(?:const\s+)?([\w:]+(?:\s*\*+)?)\s+(\w+)\s*((?:\[[^\]]+\])*)\s*;")


def _num(s: str) -> int | None:
    try:
        return int(s.strip(), 0)
    except ValueError:
        return None


def _dim(s: str) -> int | None:
    """An array bound: a number, or + - * of numbers (`0x5d0 - 0x198`)."""
    s = s.strip()
    if not re.fullmatch(r"[0-9a-fA-FxX\s+*()-]+", s):
        return None
    try:
        return int(eval(s, {"__builtins__": {}}, {}))
    except Exception:
        return None


DECL_RE = re.compile(r"^\s*(?:const\s+)?([\w:]+)\s*(\**)\s*([^;]+);")


def struct_members(body: str) -> list[tuple[int, int, str]] | None:
    """(offset, width, name) of a packed per-file struct body; None when a member's size is unknown.
    Declarations may list several declarators (`int32_t a, b, *c, d[4];`)."""
    out, at = [], 0
    for line in re.sub(r"/\*.*?\*/", "", body, flags=re.S).replace(";", ";\n").splitlines():
        m = DECL_RE.match(line.split("//")[0])
        if not m or m.group(1) in ("struct", "class", "union", "enum", "using", "typedef", "return"):
            continue
        t, tstars = m.group(1), m.group(2)
        for k, decl in enumerate(m.group(3).split(",")):
            if k == 0 and tstars:
                decl = tstars + decl
            dm = re.fullmatch(r"\s*(\**)\s*(\w+)\s*((?:\[[^\]]+\])*)\s*", decl)
            if not dm:
                if "(" in decl:
                    break                         # a method declaration, not a member
                return None
            stars, name, dims = dm.groups()
            w = 4 if stars or t.endswith("*") else W.get(t)
            if w is None:
                return None
            n = 1
            for d in re.findall(r"\[([^\]]+)\]", dims or ""):
                k = _dim(d)
                if k is None:
                    return None
                n *= k
            filler = bool(dims) and w == 1 and re.match(r"(Unknown|unk|pad|_pad|Pad|field_)", name)
            if not filler:
                out.append((at, w, name))
            at += w * n
    return out


@lru_cache(maxsize=1)
def adopted() -> dict:
    """{type: {"header": file, "fields": {off: width}, "vtable": addr|None}} of include/gp4/types/*.h."""
    from .layout_gen import parse_structs, struct_fields
    known, owner, vts = {}, {}, {}
    for h in sorted(TYPES_DIR.glob("*.h")):
        st = parse_structs(h.read_text(encoding="utf-8"))
        known.update(st)
        for n, s in st.items():
            owner[n] = h.name
            if s["vtable"]:
                vts[n] = int(s["vtable"], 16)
    out = {}
    width = {"i8": 1, "u8": 1, "i16": 2, "u16": 2, "i32": 4, "u32": 4, "f32": 4, "f64": 8, "ptr": 4, "self": 4}
    for n in known:
        try:
            fl = struct_fields(known, n)
        except Exception:
            continue
        fields = {}
        for f in fl:
            for k in range(int(f.get("count", 1))):
                fields[f["off"] + k * int(f.get("stride", width[f["type"]]))] = width[f["type"]]
        out[n] = {"header": owner[n], "fields": fields, "vtable": vts.get(n)}
    return out


@lru_cache(maxsize=1)
def adoption_lists(root: Path | None = None) -> dict[int, set[str]]:
    """{function: {type}} from docs/types/adoption-*.tsv. The type is the row's `class` column
    when the file has one and the row fills it (adoption-R5.tsv lists SlotTable, FontManager, ...);
    otherwise the file stem (adoption-CarDynamicData.tsv, whose third column is `base`)."""
    out: dict[int, set[str]] = {}
    for p in sorted((root or ADOPTION).glob("adoption-*.tsv")):
        stem = p.stem[len("adoption-"):]
        with p.open(encoding="utf-8") as fh:
            for r in csv.DictReader(fh, delimiter="\t"):
                t = (r.get("class") or "").strip() or stem
                out.setdefault(int(r["function"], 16), set()).add(t)
    return out


def tied_types(con, addr: int) -> set[str]:
    from . import clusters
    types = set(adoption_lists().get(addr, ()))
    vt = clusters.build(con)["of"].get(addr)
    if vt is not None:
        types |= {n for n, t in adopted().items() if t["vtable"] == vt}
    return {t for t in types if t in adopted()}


def check(con, addr: int, text: str) -> list[str]:
    probs = []
    code = re.sub(r"//[^\n]*", "", text)
    ad = adopted()
    # 2a. the GP4_IMPL name
    m = re.search(r"GP4_IMPL\(\s*0x[0-9a-fA-F]+\s*,\s*(\w+)", text)
    if m:
        row = con.execute("SELECT name FROM names WHERE addr=?", (addr,)).fetchone()
        want = row[0] if row and row[0] and not row[0].startswith("FUN_") else f"FUN_{addr:08x}"
        if m.group(1) != want:
            probs.append(f"naming: GP4_IMPL name {m.group(1)} should be {want}"
                         + (" (the ledger's name)" if want != f"FUN_{addr:08x}" else " (8 lowercase hex digits)"))
    # 2b. type names and reserved identifiers
    for kw, name in re.findall(r"\b(struct|class|union|enum)\s+(\w+)\s*[:{]", code):
        if not (name[0].isupper() or name.startswith("Unknown_")):
            probs.append(f"naming: {kw} {name} should start with an upper-case letter")
        if name in ad:
            probs.append(f"naming: per-file {kw} {name} redefines the adopted type in include/gp4/types/{ad[name]['header']}")
    for name in re.findall(r"\b(?:typedef\s+[^;]*?\b(\w+)\s*;|using\s+(\w+)\s*=)", code):
        n = name[0] or name[1]
        if n and not n[0].isupper():
            probs.append(f"naming: type alias {n} should start with an upper-case letter")
    imports = {re.sub(r"@\d+$", "", r[0].split("!")[-1]).lstrip("_")
               for r in con.execute("SELECT DISTINCT import FROM func_imports")}
    for ident in sorted(set(re.findall(r"\b(__\w+|_[A-Z]\w*)\b", code))):
        if ident.lstrip("_") in imports or ident.lstrip("_").split("@")[0] in imports:
            continue                                   # an imported symbol keeps its own spelling
        if ident not in ("__cdecl", "__stdcall", "__fastcall", "__thiscall", "__declspec", "__int64", "__int32",
                         "__int16", "__int8", "__forceinline", "__inline", "__restrict", "__assume",
                         "__debugbreak", "__noop", "__FUNCTION__", "__LINE__", "__FILE__") \
                and not ident.startswith(("__builtin", "_M_", "__cpuid", "__readeflags", "__writeeflags", "_Bit")):
            probs.append(f"naming: identifier {ident} is reserved (leading __ or _ + upper case)")
    # 1. Unknown_ struct where a tied adopted type covers the offsets
    tied = tied_types(con, addr)
    this_types = set(re.findall(r"\b(?:__fastcall|__thiscall)\s+\w+\s*\(\s*(?:const\s+)?(\w+)\s*\*", code))-{"void", "uint8_t", "char"}
    if tied:
        for sname, body in STRUCT_RE.findall(text):
            # only the per-file struct for this function's own object (`Unknown_<addr>[_Suffix]`);
            # `Unknown_<other address>` describes that global or object, not the tied type
            if not re.fullmatch(rf"Unknown_{addr:08x}(_\w+)?", sname, re.I):
                continue
            # only the struct the function's `this` points to (the first parameter of a
            # __fastcall/__thiscall definition); without such a definition, the suffix-less name.
            # Another argument's record (`Unknown_<addr>_Sample`) is a different object (p3b01).
            if this_types:
                if sname not in this_types:
                    continue
            elif sname.lower() != f"unknown_{addr:08x}":
                continue
            mem = struct_members(body)
            if not mem:
                continue
            for t in sorted(tied):
                f = ad[t]["fields"]
                hit = [(o, w, n) for o, w, n in mem if f.get(o) == w]
                if len(hit) >= 2:
                    o, w, n = hit[0]
                    probs.append(f"readability: struct {sname} redeclares {t} (include/gp4/types/{ad[t]['header']}): "
                                 f"{n} at +{o:#x} ({w} bytes) is its field there; use the shared type"
                                 + (f" (and {len(hit) - 1} more)" if len(hit) > 1 else ""))
                    break
    # 3. GP4_FIELD on a pointer of an adopted type, at an offset where that type names a field of
    #    the same width: use the member (rule 3); padding offsets stay GP4_FIELD
    var_type = {}
    for t, v in re.findall(r"\b(\w+)\s*\*\s*(?:const\s+)?(\w+)\s*[,)=;]", code):
        if t in ad:
            var_type[v] = t
    seen = set()
    for ty, base, off in re.findall(r"GP4_FIELD\(\s*([\w:]+)\s*,\s*(\w+)\s*,\s*(0x[0-9a-fA-F]+|\d+)\s*\)", code):
        t = var_type.get(base)
        o = _num(off)
        if t is None or o is None or (base, o) in seen:
            continue
        if ad[t]["fields"].get(o) == W.get(ty):
            seen.add((base, o))
            probs.append(f"readability: GP4_FIELD({ty}, {base}, {off}) - {t} "
                         f"(include/gp4/types/{ad[t]['header']}) has a field at +{o:#x}; use the member")
    return probs
