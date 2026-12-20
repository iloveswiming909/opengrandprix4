#!/usr/bin/env python3
"""Field-usage evidence from accepted sources (read-only, streaming).

Scans every accepted reconstruction in src/gp4/{c,asm}/ for

  GP4_FIELD(type, base, off)   -> a field of the object at `base`
  GP4_GLOBAL(type, addr)       -> a global (base "GLOBAL", offset = addr)
  GP4_ARRAY(type, addr)        -> a global array (base "ARRAY")
  struct <Name> { ... }        -> a per-file struct (one row per member, offset computed, rw decl)
  v->member, v.member, &v->m  -> a use of a per-file struct member through a variable declared
                                 with that struct type (or a reinterpret_cast/static_cast to it):
                                 resolved to the member's offset, rw r/w/rw/a, kind "member"
  *(cast)<T*>(base + off)      -> a T use at base+off; `(cast)<T*>(base + off)` undereferenced or a
  base[k], base + const           bare `base + const` is an address use; `base[k]`/`base[expr]` are
                                 element uses scaled by base's pointee size; `T* x = cast<T*>(base +
                                 off)` aliases resolve to their base. kind "field" (session 33)

and writes build/types/field-usage.tsv (gitignored):

  addr  file  base  base_origin  offset  ctype  rw  struct  vtables  region  kind  idx  note

* kind is field (GP4_FIELD), global, array, decl (member declaration) or member (a use of a
  declared member). A declaration is not a use: only field and member rows are evidence of access.

* note `variable index` (session 13): a `member[expr]` use of an array member with a non-constant
  index (owner answer 2026-12-10 (3): multi-field when the range overlaps fields used at another type).
* idx is the constant k of a `member[k]` use of a per-file array member (the row's offset is then
  the element's: member offset + k * element size, whatever bound the struct declared; owner answer
  2026-12-10 (2)). A variable index stays an array access at the member's offset (empty idx).
* note is `beyond size` when such a constant index lands at or beyond the object's known size: a
  proposed header tied to the row's vtable or static instance (its sizeof), the car (0x41c) or
  sector (0x160) element, or a global object at G (the next global the original references after G,
  frozen ledger). The row may be the next object, so it is not evidence: the generators skip it.
  With no known size, note is empty and the row counts.
  note is `block copy` for both sides of a run of consecutive same-width copy statements
  (`dst = src;`, MIN_COPY_RUN or more, offsets stepping by the width): an inlined memcpy is a
  multi-field access, never a field width (owner answer 2026-12-10 (2)); the generators list such
  rows as multi-field and take no width from them.
  note is `array decay` (rw a) for an array member used without an index, i.e. passed or assigned as a
  pointer (owner answer 2026-12-10 (10.1)): an address use of the member's start offset. It confirms
  the member exists there and gives no width evidence (the declared type stands).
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
import bisect
import collections
import csv
import json
import pathlib
import re
import sqlite3
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
SRC = ROOT / "src" / "gp4"
DB = ROOT / "state" / "backups" / "gp4re.20261208-laptop-frozen.sqlite"  # frozen laptop ledger, read-only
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


def type_size(ctype: str):
    """Size of a scalar pointee/member type, ignoring cv qualification.

    Pointer arithmetic in C scales by the pointee type.  `const uint8_t *car` is still byte
    arithmetic: dropping the qualifier here keeps `car[0x40]` at +0x40 rather than falling
    back to the dword default.
    """
    text = " ".join((ctype or "").split())
    text = " ".join(part for part in text.split() if part not in ("const", "volatile"))
    return TYPE_SIZE.get(text.replace("*", "").strip())

CALL_RE = re.compile(r"\bGP4_(FIELD|GLOBAL|ARRAY)\s*\(")
STRUCT_RE = re.compile(r"(?m)^[ \t]*struct\s+([A-Za-z_]\w*)\s*\{")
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
    bodies = {}
    for m in STRUCT_RE.finditer(text):
        name, i, depth = m.group(1), m.end(), 1
        j = i
        while j < len(text) and depth:
            depth += {"{": 1, "}": -1}.get(text[j], 0)
            j += 1
        members = []
        for line in text[i:j - 1].split(";"):
            mm = MEMBER_RE.match(line.strip() + ";")
            if not mm:
                continue
            members.append((" ".join(mm.group(1).split()) + mm.group(2), mm.group(3), mm.group(4)))
        bodies[name] = members

    sizes = {}

    def size_of_type(ctype, stack=()):
        """Width of a member type: a scalar, a pointer, or a per-file struct (session 33: members
        like `Queued_* q[0x100]` used to poison every offset that followed them)."""
        if ctype.endswith("*"):
            return 4
        if ctype in TYPE_SIZE:
            return TYPE_SIZE[ctype]
        if ctype in sizes:
            return sizes[ctype]
        members = bodies.get(ctype)
        if members is None or ctype in stack:
            return None
        total = 0
        for mt, _mn, mc in members:
            s = size_of_type(mt, stack + (ctype,))
            n = eval_int(mc) if mc else 1
            if s is None or n is None:
                total = sizes[ctype] = None
                break
            total += s * n
        else:
            sizes[ctype] = total
        return sizes[ctype]

    for name, members in bodies.items():
        off, ok = 0, True
        for ctype, member, count_s in members:
            size = size_of_type(ctype)
            count = eval_int(count_s) if count_s else 1
            if size is None or count is None:
                ok = False
            yield name, (off if ok else None), ctype + (f"[{count_s}]" if count_s else ""), member
            if ok:
                off += size * count


TYPES = ROOT / "include" / "gp4" / "types"
HDR_STRUCT = re.compile(r"struct\s+([A-Za-z_]\w*)\s*(?::\s*(?:(?:public|private|protected)\s+)?([A-Za-z_]\w*)\s*)?\{")
OFFSETOF_RE = re.compile(
    r"offsetof\s*\(\s*([A-Za-z_]\w*)\s*,\s*([A-Za-z_]\w*)\s*\)\s*==\s*(0x[0-9a-fA-F]+|\d+)")


def header_structs():
    """member -> (offset, ctype) for every struct in the adopted and proposed type headers.

    Sources re-accepted with an adopted type (`Class_005fa138* self` instead of a per-file
    `Unknown_005fa138`) have no in-file struct to carry member offsets; the headers are the same
    information. Offsets come from the offsetof static_asserts, or accumulate from the member
    types where an assert is missing (the headers are pack 1). A derived struct's table starts
    with its base's members (same offsets)."""
    bodies, asserts = {}, collections.defaultdict(dict)
    for path in sorted(TYPES.rglob("*.h")):
        text_nc = re.sub(r"//[^\n]*", "", path.read_text(errors="replace"))
        for m in HDR_STRUCT.finditer(text_nc):
            name, base, i, depth = m.group(1), m.group(2), m.end(), 1
            j = i
            while j < len(text_nc) and depth:
                depth += {"{": 1, "}": -1}.get(text_nc[j], 0)
                j += 1
            members = []
            for line in text_nc[i:j - 1].split(";"):
                mm = MEMBER_RE.match(line.strip() + ";")
                if mm:
                    members.append((" ".join(mm.group(1).split()) + mm.group(2), mm.group(3), mm.group(4)))
            bodies[name] = (base, members)
        for a in OFFSETOF_RE.finditer(text_nc):
            asserts[a.group(1)][a.group(2)] = int(a.group(3), 0)

    sizes = {}

    def size_of(ctype, stack=()):
        if ctype.endswith("*"):
            return 4
        if ctype in TYPE_SIZE:
            return TYPE_SIZE[ctype]
        if ctype in sizes:
            return sizes[ctype]
        b = bodies.get(ctype)
        if b is None or ctype in stack:
            return None
        total = (size_of(b[0], stack + (ctype,)) or 0) if b[0] else 0
        for mt, _mn, mc in b[1]:
            s = size_of(mt, stack + (ctype,))
            n = eval_int(mc) if mc else 1
            if s is None or n is None:
                sizes[ctype] = total = None
                break
            total += s * n
        else:
            sizes[ctype] = total
        return total

    tables = {}

    def table(name, stack=()):
        if name in tables:
            return tables[name]
        t = {}
        tables[name] = t
        b = bodies.get(name)
        if b is None or name in stack:
            return t
        base, members = b
        if base:
            t.update(table(base, stack + (name,)))
        off = (size_of(base) or 0) if base else 0
        for mt, mn, mc in members:
            a = asserts.get(name, {}).get(mn)
            if a is not None:
                off = a
            t[mn] = (off, mt + (f"[{mc}]" if mc else ""))
            s = size_of(mt)
            n = eval_int(mc) if mc else 1
            off = None if off is None or s is None or n is None else off + s * n
        return t

    for name in bodies:
        table(name)
    return tables


FIRST_PARAM = re.compile(r"__(?:fastcall|thiscall)\s+\w+\(\s*(?:const\s+)?(\w+)\s*\*\s*(\w+)")
CAST_USE = r"(?:reinterpret_cast|static_cast)<\s*(?:const\s+)?{s}\s*\*\s*>\s*\(((?:[^()]|\([^()]*\))*)\)\s*->\s*([A-Za-z_]\w*)"


def skip_index(text: str, j: int) -> int:
    """Index after any `[...]` subscripts that follow position j."""
    while True:
        k = j
        while k < len(text) and text[k] in " \t":
            k += 1
        if k >= len(text) or text[k] != "[":
            return j
        depth = 0
        while k < len(text):
            depth += {"[": 1, "]": -1}.get(text[k], 0)
            k += 1
            if depth == 0:
                break
        j = k


def member_rows(text: str, structs: dict):
    """Uses of per-file struct members: yields (base, origin, struct, member, rw, const index, position)."""
    if not structs:
        return
    names = "|".join(map(re.escape, sorted(structs, key=len, reverse=True)))
    var_type, origins = {}, {}
    # parameter names inside a typedef (function-pointer types) are not variables: skip them, so a
    # typedef's `T* self` cannot type the method's own `self` (class-scan finding, session 18; owner answer
    # 2026-12-10 (9c))
    typedefs = [(m.start(), m.end()) for m in re.finditer(r"\btypedef\b[^;]*;", text)]
    for m in re.finditer(r"\b(" + names + r")\b\s*(?:const\s*)?(\*+|&)?\s*(?:const\s+)?([A-Za-z_]\w*)\s*(?=[=,);\[]|$)",
                         text, re.M):
        if any(a <= m.start() < b for a, b in typedefs):
            continue
        if m.group(3) not in structs and m.group(3) not in ("const", "operator"):
            var_type.setdefault(m.group(3), m.group(1))
    for m in FIRST_PARAM.finditer(text):
        if m.group(1) in structs:
            origins[m.group(2)] = "param1:ecx"
            var_type[m.group(2)] = m.group(1)  # the method's own first parameter wins
    for var, sname in var_type.items():
        origin = origins.get(var) or origin_of(text, var)
        for u in re.finditer(r"(?<![\w.>])" + re.escape(var) + r"\s*(?:->|\.)\s*([A-Za-z_]\w*)", text):
            if u.group(1) in structs[sname]:
                yield (var, origin, sname, u.group(1), classify_rw(text, u.start(), skip_index(text, u.end())),
                       const_index(text, u.end()), u.start(), variable_index(text, u.end()))
    for sname in structs:
        for u in re.finditer(CAST_USE.format(s=re.escape(sname)), text):
            if u.group(2) in structs[sname]:
                inner = compact(u.group(1))
                yield (inner, inner, sname, u.group(2), classify_rw(text, u.start(), skip_index(text, u.end())),
                       const_index(text, u.end()), u.start(), variable_index(text, u.end()))
    for u in GLOBAL_MEMBER.finditer(text):
        sname, member = u.group(1).strip(), u.group(3)
        if sname in structs and member in structs[sname]:
            base = f"GP4_GLOBAL({sname}*,{u.group(2)})"  # the object the pointer global holds
            yield (base, base, sname, member, classify_rw(text, u.start(), skip_index(text, u.end())),
                   const_index(text, u.end()), u.start(), variable_index(text, u.end()))


CONST_INDEX = re.compile(r"\s*\[\s*(0x[0-9a-fA-F]+|\d+)u?\s*\]")


def variable_index(text: str, j: int) -> bool:
    """True for a `[expr]` subscript right after position j whose expr is not a constant (session 13,
    owner answer 2026-12-10 (3): a loop or variable index over an array member)."""
    return bool(re.match(r"\s*\[", text[j:j + 4])) and const_index(text, j) is None


def const_index(text: str, j: int):
    """The constant k of a `[k]` subscript right after position j, else None (session 11: a
    constant index into a per-file array member is an element access at member offset + k*size)."""
    m = CONST_INDEX.match(text, j)
    return int(m.group(1), 0) if m else None


def element_access(off, ctype, idx):
    """(offset, element ctype) for member[idx] of an array member `T[N]`; unchanged otherwise."""
    am = re.fullmatch(r"(.+?)\[(.+)\]", ctype or "")
    if idx is None or off is None or not am or type_size(am.group(1).strip()) is None:
        return off, ctype
    return off + idx * type_size(am.group(1).strip()), am.group(1).strip()


CAST_PTR = re.compile(
    r"(?:reinterpret_cast|static_cast)\s*<\s*(?:const\s+)?([A-Za-z_][\w: ]*?)\s*(\*+)\s*>"
    r"\s*\(\s*([A-Za-z_]\w*)\s*(?:(\+|-)\s*([^()]*(?:\([^()]*\)[^()]*)*))?\)"
    r"|\(\s*(?:const\s+)?([A-Za-z_][\w: ]*?)\s*(\*+)\s*\)"
    r"\s*\(?\s*([A-Za-z_]\w*)\s*(?:(\+|-)\s*([^()]*(?:\([^()]*\)[^()]*)*))?\s*\)?")
GLOBAL_MEMBER = re.compile(
    r"GP4_(?:GLOBAL|ARRAY)\s*\(\s*([A-Za-z_][\w: ]*?)\s*\*+\s*,\s*(0x[0-9a-fA-F]+)\s*\)"
    r"\s*->\s*([A-Za-z_]\w*)")
PTRVAR = re.compile(
    r"(?<![\w.>}])([A-Za-z_][\w: ]*?)\s*\*+\s*(?:const\s+)?([A-Za-z_]\w*)\s*(?=[=;,)\[])")
PTRSET = re.compile(
    r"(?<![\w.>:])([A-Za-z_]\w*)\s*=(?!=)\s*"
    r"(?:reinterpret_cast|static_cast)\s*<[^>]*\*+\s*>\s*"
    r"\(\s*([A-Za-z_]\w*)\s*(?:(\+|-)\s*([^()]*(?:\([^()]*\)[^()]*)*))?\)")
SUBSCRIPT = re.compile(r"(?<![\w.>])([A-Za-z_]\w*)\s*(\[)")
BARE_ADD = re.compile(r"(?<![\w.>*&])([A-Za-z_]\w*)\s*\+\s*(0x[0-9a-fA-F]+|\d+)\b")


def raw_use_rows(text, addr, rel, vt, reg, origins):
    """Field uses written as raw pointer arithmetic the struct/macro paths miss (session 33): a
    `*cast<T*>(base + off)` dereference is a T use at base+off; the same cast undereferenced is an
    address use; `base[k]`/`base[expr]` element uses; `T* x = cast<T*>(base + off)` aliases resolve
    through to their base; and a bare `base + const` is an address use at +const. Offsets scale by
    the base variable's pointee size. Same row shape as the GP4_FIELD rows (kind `field`)."""
    pvars = {}   # name -> pointee ctype
    for m in FIRST_PARAM.finditer(text):
        pvars[m.group(2)] = m.group(1)
    for m in PTRVAR.finditer(text):
        pvars.setdefault(m.group(2), m.group(1).strip())
    aliases = {}  # name -> (base name, byte offset)
    for m in PTRSET.finditer(text):
        name, base, sign, offx = m.groups()
        o = eval_int(offx or "0")
        if name in pvars and base in pvars and o is not None:
            aliases[name] = (base, o * (type_size(pvars[base]) or 4) * (-1 if sign == "-" else 1))
    rows, spans = [], []

    def emit(pos, base, off, ctype, rw, note=""):
        if base not in origins:
            origins[base] = origin_of(text, base)
        rows.append([pos, [f"0x{addr:08x}", rel, compact(base), origins[base],
                           f"0x{off:x}" if off >= 0 else f"-0x{-off:x}",
                           ctype, rw, "", vt, reg, "field", "", note]])

    for m in CAST_PTR.finditer(text):
        if m.group(1) is not None:  # reinterpret_cast/static_cast<T*>(base + off)
            ctype, stars, base, sign, offx = m.group(1), m.group(2), m.group(3), m.group(4), m.group(5)
            argno = 3
        else:                       # C-style (T*)(base + off) or (T*)base
            ctype, stars, base, sign, offx = m.group(6), m.group(7), m.group(8), m.group(9), m.group(10)
            argno = 8
        o = eval_int(offx or "0")
        if base not in pvars or o is None:
            continue
        spans.append(m.span(argno))
        off = o * (type_size(pvars[base]) or 4) * (-1 if sign == "-" else 1)
        base, extra = aliases.get(base, (base, 0))
        off += extra
        j = len(text[:m.start()].rstrip()) - 1
        if j >= 0 and text[j] == "*":  # `*(T*)(base + off)`: a use of the pointee
            emit(j, base, off, (ctype + " " + stars[:-1]).strip(), classify_rw(text, j, m.end()))
        else:                          # `(T*)(base + off)`: the address taken
            emit(m.start(), base, off, ctype, "a")
    for m in SUBSCRIPT.finditer(text):
        name = m.group(1)
        if name not in pvars:
            continue
        base, extra = aliases.get(name, (name, 0))
        elem = pvars[name]
        idx, at = const_index(text, m.start(2)), m.end(2)
        while at < len(text) and text[at] in " \t":
            at += 1
        if at < len(text) and text[at] == "[":
            idx = None  # multi-subscript: not a constant element offset
        end = skip_index(text, m.start(2))
        if idx is None:
            if variable_index(text, m.start(2)):
                emit(m.start(), base, extra, f"{elem}[?]",
                     classify_rw(text, m.start(), end), "variable index")
            continue
        emit(m.start(), base, extra + idx * (type_size(elem) or 4), elem,
             classify_rw(text, m.start(), end))
    for m in BARE_ADD.finditer(text):
        name = m.group(1)
        if name not in pvars or any(a <= m.start() < b for a, b in spans):
            continue
        base, extra = aliases.get(name, (name, 0))
        emit(m.start(), base, extra + int(m.group(2), 0) * (type_size(pvars[name]) or 4),
             pvars[name], "a")
    return rows


def load_vtables(refresh: bool):
    if VTCACHE.exists() and not refresh:
        return {int(k, 16): [int(m, 16) for m in v] for k, v in json.loads(VTCACHE.read_text()).items()}
    sys.path.insert(0, str(ROOT / "tools" / "t3"))
    import boundaries  # noqa: E402  (existing tool, used read-only)
    import objects  # noqa: E402
    from laptop_freshness import functions_now  # noqa: E402  (starts per progress/functions.tsv)
    starts = set(functions_now())
    vts = {va: meths for va, meths in boundaries.vtables(objects.EXE, starts)}
    VTCACHE.parent.mkdir(parents=True, exist_ok=True)
    VTCACHE.write_text(json.dumps({f"0x{k:08x}": [f"0x{m:08x}" for m in v] for k, v in sorted(vts.items())},
                                  indent=0) + "\n")
    return vts


def load_regions(db=DB):
    con = sqlite3.connect(f"file:{db}?mode=ro", uri=True)
    return sorted((s, e, lab) for s, e, lab in con.execute("SELECT start, end_addr, label FROM regions"))


def region_of(addr, regions):
    for s, e, lab in regions:
        if s <= addr < e:
            return lab.split("-")[0]
    return ""


CAR_ARRAY, CAR_STRIDE, CAR_PTR, SECTOR_SIZE = 0x0066fef0, 0x41c, 0x00679d30, 0x160
SECTOR_PTRS = {0x00866ec0, 0x00866ecc, 0x00866ed0, 0x00866ed4, 0x00866ef0, 0x00866ef8, 0x00866f00,
               0x00866f04, 0x00866f08}
HEADERS = ROOT / "include" / "gp4" / "types" / "proposed"


class KnownSizes:
    """The known size of the object a base points at (owner answer 2026-12-10 (2), limit (b))."""

    def __init__(self, db=DB):
        self.vt, self.inst = {}, {}
        for h in sorted(HEADERS.glob("*.h")):
            text = h.read_text(errors="replace")
            ev = re.search(r"laptop_class_scan\.py[^\n]*", text)
            sz = re.search(r"static_assert\(sizeof\(" + re.escape(h.stem) + r"\)\s*==\s*(0x[0-9a-fA-F]+|\d+)", text)
            if not ev or not sz:
                continue
            size = int(sz.group(1), 0)
            for v in re.findall(r"(?:--vtable |V)(0x[0-9a-fA-F]{8})", ev.group(0)):
                self.vt[int(v, 16)] = max(size, self.vt.get(int(v, 16), 0))
            for i in re.findall(r"--instance (0x[0-9a-fA-F]{8})", ev.group(0)):
                self.inst[int(i, 16)] = size
        con = sqlite3.connect(f"file:{db}?mode=ro", uri=True)
        self.globals = sorted(g for (g,) in con.execute("SELECT DISTINCT gaddr FROM func_globals"))

    def next_global(self, g):
        i = bisect.bisect_right(self.globals, g)
        return self.globals[i] - g if i < len(self.globals) else None

    def known(self, origin, base, vt):
        if not origin.startswith("multi|"):
            m = re.search(r"GP4_ARRAY\([^,]+,(0x[0-9a-fA-F]+)\)|&GP4_GLOBAL\([^,*]+,(0x[0-9a-fA-F]+)\)(?!\[)", origin)
            if m:  # the object sits at the global itself (not at an element a pointer global points to)
                g = int(m.group(1) or m.group(2), 16)
                return CAR_STRIDE if g == CAR_ARRAY else self.inst.get(g) or self.next_global(g)
            m = re.search(r"GP4_GLOBAL\([^,]*\*[^,]*,(0x[0-9a-fA-F]+)\)", origin)
            if m:  # a pointer loaded from a global
                g = int(m.group(1), 16)
                if g in SECTOR_PTRS:
                    return SECTOR_SIZE
                if g == CAR_PTR:
                    return CAR_STRIDE
        if vt and (base in ("this", "self", "obj", "object") or "ecx" in origin or "ecx" in base):
            ks = [self.vt.get(int(v, 16)) for v in vt.split(",")]
            if all(k is not None for k in ks):
                return max(ks)
        return None


MIN_COPY_RUN = 3  # consecutive copy statements that make a block copy
COPY_STMT = re.compile(r"[^;{}]*;")


def mark_block_copies(text: str, rows) -> int:
    """Owner answer 2026-12-10 (2): a run of consecutive same-width copies from one object to another
    (an inlined memcpy) is a multi-field access, never a field width. A copy statement is
    `dst = src;` whose left side is exactly one written field/member access and whose right side is
    exactly one read access of the same width. MIN_COPY_RUN or more such statements in a row, with the
    destination offsets and the source offsets each stepping by that width, mark both sides' rows
    `block copy` (note column). Returns the number of rows marked."""
    acc = sorted((r for r in rows if r[0] is not None and r[1][10] in ("field", "member")
                  and r[1][6] in ("r", "w")), key=lambda r: r[0])
    if len(acc) < 2 * MIN_COPY_RUN:
        return 0
    stmts = []  # (start, end, write row, read row)
    for m in COPY_STMT.finditer(text):
        inside = [r for r in acc if m.start() <= r[0] < m.end()]
        if len(inside) != 2 or inside[0][1][6] != "w" or inside[1][1][6] != "r":
            continue
        body = m.group(0)
        eq = [k for k in range(len(body)) if body[k] == "=" and body[k - 1:k] not in ("=", "!", "<", ">")
              and body[k + 1:k + 2] != "=" and body[k - 1:k] not in "+-*/%&|^"]
        if len(eq) != 1 or not (inside[0][0] < m.start() + eq[0] < inside[1][0]):
            continue
        w, r = inside[0][1], inside[1][1]
        if fu_width(w[5]) is None or fu_width(w[5]) != fu_width(r[5]):
            continue
        stmts.append((m.start(), m.end(), inside[0], inside[1]))
    marked, i = 0, 0
    while i < len(stmts):
        j = i
        while j + 1 < len(stmts):
            a, b = stmts[j], stmts[j + 1]
            wd = fu_width(a[2][1][5])
            if text[a[1]:b[0]].strip() or not all(
                    x[1][2] == y[1][2] and re.match(r"-?0x", x[1][4]) and re.match(r"-?0x", y[1][4])
                    and offval(y[1][4]) - offval(x[1][4]) == wd for x, y in ((a[2], b[2]), (a[3], b[3]))):
                break
            j += 1
        if j - i + 1 >= MIN_COPY_RUN:
            for st in stmts[i:j + 1]:
                for r in (st[2], st[3]):
                    r[1][12] = (r[1][12] + "; " if r[1][12] else "") + "block copy"
                    marked += 1
        i = j + 1
    return marked


def offval(s: str):
    """Signed hex offset: the GP4_FIELD rows spell negatives `0x-1c`, the raw rows `-0x1c`."""
    return -int(s[3:], 16) if s.startswith("0x-") else int(s, 16)


def fu_width(ctype: str):
    return 4 if ctype.endswith("*") else type_size(ctype)


def scan(out_path, vts, regions, db=DB):
    sizes = KnownSizes(db)
    headers = header_structs()
    n_beyond = n_copy = n_decay = 0
    meth = collections.defaultdict(list)
    for va, ms in vts.items():
        for m in ms:
            if f"0x{va:08x}" not in meth[m]:
                meth[m].append(f"0x{va:08x}")
    n_files = n_rows = 0
    with open(out_path, "w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["addr", "file", "base", "base_origin", "offset", "ctype", "rw", "struct",
                    "vtables", "region", "kind", "idx", "note"])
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
            origins, rows = {}, []  # rows: [position, row]; decl rows have no position
            for m in CALL_RE.finditer(text_nc):
                kind = m.group(1)
                args, end = split_args(text_nc, m.end())
                if kind == "FIELD" and len(args) == 3:
                    ctype, base, off = args
                    if base not in origins:
                        origins[base] = origin_of(text_nc, base)
                    o = eval_int(off)
                    rows.append([m.start(), [f"0x{addr:08x}", rel, compact(base), origins[base],
                                f"0x{o:x}" if o is not None else compact(off), " ".join(ctype.split()),
                                classify_rw(text_nc, m.start(), end), "", vt, reg, "field", "", ""]])
                elif kind in ("GLOBAL", "ARRAY") and len(args) == 2:
                    ctype, ga = args
                    o = eval_int(ga)
                    rows.append([m.start(), [f"0x{addr:08x}", rel, kind, "",
                                f"0x{o:08x}" if o is not None else compact(ga), " ".join(ctype.split()),
                                classify_rw(text_nc, m.start(), end), "", vt, reg, kind.lower(), "", ""]])
            structs = {}
            for sname, off, ctype, member in struct_rows(text_nc):
                rows.append([None, [f"0x{addr:08x}", rel, member, "", f"0x{off:x}" if off is not None else "?",
                                    ctype, "decl", sname, vt, reg, "decl", "", ""]])
                structs.setdefault(sname, {})[member] = (off, ctype)
            for sname in headers:
                if sname not in structs and sname in text_nc:
                    structs[sname] = headers[sname]  # adopted/proposed types (session 34+ sources)
            for base, origin, sname, member, rw, idx, pos, var in member_rows(text_nc, structs):
                off, ctype = element_access(*structs[sname][member], idx)
                note = "variable index" if var and "[" in (ctype or "") else ""
                if idx is None and not var and "[" in (ctype or "") and rw == "r":
                    # owner answer 2026-12-10 (10.1): an array member used without an index (array-to-pointer
                    # decay, passed or assigned as a pointer) is an address use of the member's start: it
                    # confirms the member exists there and gives no width evidence
                    rw, note, n_decay = "a", "array decay", n_decay + 1
                if idx is not None and off is not None:
                    known = sizes.known(origin, base, vt)
                    if known is not None and off >= known:
                        note, n_beyond = "beyond size", n_beyond + 1
                rows.append([pos, [f"0x{addr:08x}", rel, compact(base), origin,
                                   f"0x{off:x}" if off is not None else "?", ctype, rw, sname, vt, reg, "member",
                                   "" if idx is None else str(idx), note]])
            rows += raw_use_rows(text_nc, addr, rel, vt, reg, origins)
            n_copy += mark_block_copies(text_nc, rows)
            for _, row in rows:
                w.writerow(row)
            n_rows += len(rows)
    print(f"array decay (address use, no width): {n_decay} rows")
    return n_files, n_rows, n_beyond, n_copy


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
            if row["base"] in ("GLOBAL", "ARRAY") or row["rw"] == "decl" or row.get("note") == "beyond size":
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
    ap.add_argument("--db", type=pathlib.Path, default=DB,
                    help="read-only ledger override (desktop regeneration; the laptop uses the frozen default)")
    a = ap.parse_args()
    a.out.parent.mkdir(parents=True, exist_ok=True)
    vts = load_vtables(a.refresh_vtables)
    n_files, n_rows, n_beyond, n_copy = scan(a.out, vts, load_regions(a.db), a.db)
    print(f"scanned {n_files} files, {n_rows} rows -> {a.out.relative_to(ROOT)}; "
          f"{n_beyond} constant-index rows flagged beyond size; {n_copy} rows in block copies")
    if a.groups:
        print(f"{groups(a.out, GROUPS)} (group, offset) rows -> {GROUPS.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
