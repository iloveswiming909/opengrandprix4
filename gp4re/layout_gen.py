"""Emulator input layouts generated from type headers (plan C1, phase 2).

    python -m gp4re.layout_gen gen [--check]     include/gp4/types/*.h -> specs/layouts/<name>.json
    python -m gp4re.layout_gen emit <name>       specs/layouts/<name>.json -> a header on stdout

The annotation grammar is in include/gp4/layout.h. `emit` and `parse_header` are inverses: for
every layout L, parse_header(emit(L)) == L (tests/test_layout_gen.py runs it over every layout in
specs/layouts/). `gen` writes only layouts whose header changed them; --check reports instead.
Headers in include/gp4/types/proposed/ (the laptop's proposals) are not read: they are adopted
by copying them into include/gp4/types/ at a phase 3 checkpoint.

An adopted type header with no `// gp4 layout:` annotation is read as plain C (struct_layouts):
each `struct X [: Base] {` becomes the layout `type_X`, its fields placed by the header's own
`static_assert(offsetof(X, f) == off)` lines, base fields first, nested struct members inlined,
scalar arrays as count/stride. `const uint32_t* vtable` at +0 takes the header's
`VTABLE: GP4 0x...` as its only value (the real vtable); other pointers become `ptr` buffers of the
pointee's size when the pointee is a known struct, else 0x100 bytes; `// gp4: k=json` at the end
of a member's comment adds or overrides attributes (lo/hi, values, nullable, size, ...).
"""
from __future__ import annotations

import json
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
TYPES_DIR = REPO / "include" / "gp4" / "types"
LAYOUT_DIR = REPO / "specs" / "layouts"
SDK_HEADERS = (REPO / "include" / "gp4" / "com.h", REPO / "include" / "gp4" / "d3d8.h")

C_TYPE = {"i8": "int8_t", "u8": "uint8_t", "i16": "int16_t", "u16": "uint16_t", "i32": "int32_t",
          "u32": "uint32_t", "f32": "float", "f64": "double", "ptr": "void*", "self": "gp4_self_t"}
FROM_C = {"int8_t": "i8", "char": "i8", "signed char": "i8", "uint8_t": "u8", "unsigned char": "u8", "bool": "u8",
          "int16_t": "i16", "short": "i16", "uint16_t": "u16", "unsigned short": "u16", "int32_t": "i32",
          "int": "i32", "long": "i32", "uint32_t": "u32", "unsigned": "u32", "unsigned int": "u32",
          "unsigned long": "u32", "float": "f32", "double": "f64", "gp4_self_t": "self"}
WIDTH = {"i8": 1, "u8": 1, "i16": 2, "u16": 2, "i32": 4, "u32": 4, "f32": 4, "f64": 8, "ptr": 4, "self": 4}


class LayoutError(ValueError):
    pass


# ------------------------------------------------------------------ key=<json> lists
def _dump(v) -> str:
    return json.dumps(v, separators=(",", ":"), ensure_ascii=False)


def fmt_attrs(d: dict) -> str:
    return " ".join(f"{k}={_dump(v)}" for k, v in d.items())


def parse_attrs(text: str) -> dict:
    out, i, dec = {}, 0, json.JSONDecoder()
    text = text.strip()
    while i < len(text):
        m = re.compile(r"\s*([A-Za-z_][A-Za-z0-9_]*)=").match(text, i)
        if not m:
            raise LayoutError(f"bad annotation near {text[i:i + 30]!r}")
        key, i = m.group(1), m.end()
        if key == "vtable" and re.match(r"0x[0-9a-fA-F]+", text[i:]):   # shorthand: a real GP4 vtable
            v = re.match(r"0x[0-9a-fA-F]+", text[i:]).group(0)
            out["values"] = [f"0x{int(v, 16):08x}"]
            i += len(v)
            continue
        try:
            val, j = dec.raw_decode(text, i)
        except json.JSONDecodeError as e:
            raise LayoutError(f"{key}: value is not JSON ({e})")
        out[key], i = val, j
    return out


# ------------------------------------------------------------------ layout -> header
def _ident(name: str) -> str:
    s = re.sub(r"[^A-Za-z0-9_]", "_", name)
    return "Layout_" + s


def _member_form(fields: list) -> bool:
    """Real struct members when every field is a single, non-overlapping scalar at an integer offset
    in ascending order (what a C struct can say); otherwise every field is a `gp4 field:` line."""
    at = 0
    for f in fields:
        off, t = f.get("off"), f.get("type")
        if not isinstance(off, int) or t not in WIDTH or "count" in f or "stride" in f or off < at:
            return False
        at = off + WIDTH[t]
    return True


def emit(name: str, layout: dict) -> str:
    lines = [f"// gp4 layout: {name}"]
    for key, val in layout.items():
        if key == "_evidence":
            lines.append(f"// gp4 evidence: {val}")
        elif key == "_about":
            lines.append(f"// gp4 about: {val}")
        elif key not in ("size", "fields", "globals"):
            lines.append(f"// gp4 top: {key}={_dump(val)}")
    if "fields" in layout or "size" in layout:
        fields = layout.get("fields", [])
        size = layout.get("size")
        lines.append(f"struct {_ident(name)} {{" + (f"  // gp4 size: {_dump(size)}" if "size" in layout else ""))
        if _member_form(fields):
            at = 0
            for f in fields:
                off, t = f["off"], f["type"]
                if off > at:
                    lines.append(f"    uint8_t _pad_{at:04x}[0x{off - at:x}];")
                rest = {k: v for k, v in f.items() if k not in ("off", "type")}
                note = f" // gp4: {fmt_attrs(rest)}" if rest else ""
                lines.append(f"    /* +0x{off:04x} */ {C_TYPE[t]} f_{off:04x};{note}")
                at = off + WIDTH[t]
            if isinstance(size, int) and size > at:
                lines.append(f"    uint8_t _pad_{at:04x}[0x{size - at:x}];")
        else:
            if isinstance(size, int) and size > 0:
                lines.append(f"    uint8_t raw[0x{size:x}];")
            for f in fields:
                lines.append(f"    // gp4 field: {fmt_attrs(f)}")
        lines.append("};")
    if "globals" in layout:
        for g in layout["globals"]:
            t, addr = g.get("type"), g.get("addr")
            canon = isinstance(addr, str) and re.fullmatch(r"0x[0-9a-f]{8}", addr) is not None
            if t in C_TYPE and canon:
                rest = {k: v for k, v in g.items() if k not in ("type", "addr")}
                note = f" // gp4: {fmt_attrs(rest)}" if rest else ""
                lines.append(f"GP4_LAYOUT_GLOBAL({C_TYPE[t]}, {addr});{note}")
            else:
                lines.append(f"// gp4 global: {fmt_attrs(g)}")
    return "\n".join(lines) + "\n"


# ------------------------------------------------------------------ header -> layouts
_MEMBER = re.compile(r"^\s*(?:/\*\s*\+(0x[0-9a-fA-F]+|\d+)\s*\*/)?\s*([A-Za-z_][\w\s]*?\**)\s*\b([A-Za-z_]\w*)\s*"
                     r"(?:\[(0x[0-9a-fA-F]+|\d+)\])?\s*;\s*(?://\s*gp4:\s*(.*))?$")
_GLOBAL = re.compile(r"^\s*GP4_LAYOUT_GLOBAL\(\s*([\w\s]+?\**)\s*,\s*(0x[0-9a-fA-F]+)\s*\)\s*;\s*(?://\s*gp4:\s*(.*))?$")


def _ltype(ctype: str) -> str:
    c = " ".join(ctype.split())
    if c.endswith("*"):
        return "ptr"
    if c in FROM_C:
        return FROM_C[c]
    raise LayoutError(f"type {c!r} has no layout type (use a // gp4 field: line)")


def parse_header(text: str) -> dict[str, dict]:
    """Every layout annotated in a header: {name: layout dict} (key order as emit writes it)."""
    out: dict[str, dict] = {}
    cur = None
    in_struct, at, pad_names = False, 0, re.compile(r"^(_pad_[0-9a-f]+|raw)$")
    for n, raw in enumerate(text.splitlines(), 1):
        line = raw.strip()
        try:
            m = re.match(r"//\s*gp4 layout:\s*(\S+)", line)
            if m:
                cur = out.setdefault(m.group(1), {})
                continue
            if cur is None:
                continue
            m = re.match(r"//\s*gp4 evidence:\s?(.*)$", raw.lstrip().rstrip("\r\n"))
            if m:
                cur["_evidence"] = (cur["_evidence"] + " " + m.group(1)) if "_evidence" in cur else m.group(1)
                continue
            m = re.match(r"//\s*gp4 about:\s?(.*)$", raw.lstrip().rstrip("\r\n"))
            if m:
                cur["_about"] = m.group(1)
                continue
            m = re.match(r"//\s*gp4 top:\s*(.*)$", line)
            if m:
                cur.update(parse_attrs(m.group(1)))
                continue
            m = re.match(r"struct\s+\w+\s*\{\s*(?://\s*gp4 size:\s*(.*))?$", line)
            if m:
                in_struct, at = True, 0
                if m.group(1) is not None:
                    sz = m.group(1).strip()
                    cur["size"] = int(sz, 16) if re.fullmatch(r"0x[0-9a-fA-F]+", sz) else json.loads(sz)
                cur["fields"] = []
                continue
            if in_struct and line.startswith("}"):
                in_struct = False
                continue
            m = re.match(r"//\s*gp4 field:\s*(.*)$", line)
            if m and in_struct:
                cur["fields"].append(parse_attrs(m.group(1)))
                continue
            m = re.match(r"//\s*gp4 global:\s*(.*)$", line)
            if m:
                cur.setdefault("globals", []).append(parse_attrs(m.group(1)))
                continue
            m = _GLOBAL.match(line)
            if m:
                g = {"addr": f"0x{int(m.group(2), 16):08x}", "type": _ltype(m.group(1))}
                g.update(parse_attrs(m.group(3) or ""))
                cur.setdefault("globals", []).append({"addr": g.pop("addr"), "type": g.pop("type"), **g})
                continue
            if in_struct:
                m = _MEMBER.match(line)
                if not m:
                    continue                      # comments, blank lines
                off_s, ctype, mname, count_s, attrs = m.groups()
                t = "u8" if pad_names.match(mname) else _ltype(ctype)
                count = int(count_s, 0) if count_s else 1
                off = int(off_s, 0) if off_s else (at + WIDTH[t] - 1) // WIDTH[t] * WIDTH[t]
                at = off + WIDTH[t] * count
                if pad_names.match(mname):
                    continue
                f = {"off": off, "type": t}
                if count > 1:
                    f.update(count=count, stride=WIDTH[t])
                extra = parse_attrs(attrs or "")
                if "type" in extra:                 # an explicit layout type wins over the C type
                    f["type"] = extra.pop("type")
                f.update(extra)
                cur["fields"].append(f)
        except LayoutError as e:
            raise LayoutError(f"line {n}: {e}") from None
    return out


# ------------------------------------------------------------------ SDK value structs
# include/gp4/d3d8.h is real C++, not an adopted type header: no offsetof asserts, several
# declarators on one line, and interface structs mixed in with the value types.  The layouts
# only need the value types, whose offsets follow the 32-bit MSVC layout rules.
_SDK_STRUCT = re.compile(r"\bstruct\s+(\w+)\s*(?::\s*[^\{]+)?\{(.*?)\}\s*;", re.S)
_SDK_TYPES = sorted(set(FROM_C) | {"void"}, key=len, reverse=True)


def _comma_parts(text: str) -> list[str]:
    """Comma-separated pieces at bracket nesting 0 (C declarators; no function types here)."""
    out, start, depth = [], 0, 0
    for i, ch in enumerate(text):
        if ch == "[":
            depth += 1
        elif ch == "]":
            depth -= 1
        elif ch == "," and depth == 0:
            out.append(text[start:i])
            start = i + 1
    out.append(text[start:])
    return out


def _sdk_declarations(body: str) -> list[str]:
    """Semicolon-terminated member declarations of a simple struct body, comments removed."""
    decls, cur = [], ""
    for raw in body.splitlines():
        line = re.sub(r"//.*", "", raw).strip()
        if not line:
            continue
        cur = f"{cur} {line}".strip()
        while ";" in cur:
            one, cur = cur.split(";", 1)
            if one.strip():
                decls.append(" ".join(one.split()))
            cur = cur.strip()
    return decls


def _sdk_members(decls: list[str], names: set[str], struct: str) -> list[tuple[str, str, list[int]]]:
    """(ctype, name, dims) triples of simple declarations, including multi-declarator lines."""
    types = sorted(set(_SDK_TYPES) | names, key=len, reverse=True)
    type_re = "|".join(re.escape(t) for t in types)
    out = []
    for decl in decls:
        m = re.match(rf"^(const\s+)?({type_re})\b(.+)$", decl)
        if not m:
            raise LayoutError(f"{struct}: cannot parse member declaration {decl!r}")
        base = " ".join(((m.group(1) or "") + m.group(2)).split())
        rest = m.group(3)
        pieces = _comma_parts(rest)
        first = True
        stars = ""
        for piece in pieces:
            piece = piece.strip()
            if first:
                pm = re.match(r"^(\s*\*+\s*)?(.*)$", piece)
                stars, piece = (pm.group(1) or "").replace(" ", ""), pm.group(2).strip()
            dm = re.match(r"^(\**)\s*(\w+)\s*((?:\[[^\]]+\])*)$", piece)
            if not dm:
                raise LayoutError(f"{struct}: cannot parse declarator {piece!r} in {decl!r}")
            dstar, name, dims_s = dm.groups()
            dims = [int(d, 0) for d in re.findall(r"\[\s*(0x[0-9a-fA-F]+|\d+)\s*\]", dims_s or "")]
            ctype = " ".join((base + " " + stars + dstar).split())
            out.append((ctype, name, dims))
            first = False
    return out


def parse_c_structs(text: str) -> dict[str, dict]:
    """Plain value structs of the SDK headers, in parse_structs' shape, with inferred offsets.

    Interface structs (a base or virtual methods) are skipped.  Member alignment is the 32-bit
    MSVC default: scalars and pointers align to their width (capped by the type width, all SDK
    value types here are at most 8 bytes), arrays to their element, structs to their widest member.
    """
    raw: dict[str, list[str]] = {}
    for m in _SDK_STRUCT.finditer(text):
        name, body = m.groups()
        if "virtual" in body or re.search(r"\bstruct\s+" + re.escape(name) + r"\s*:", text[m.start():m.start() + 200]):
            continue
        raw[name] = _sdk_declarations(body)
    out = {name: {"base": None, "size": None, "vtable": None, "members": [], "_align": 1}
           for name in raw}
    names = set(raw)
    for name, decls in raw.items():
        out[name]["_decls"] = _sdk_members(decls, names, name)

    def type_width_align(ctype: str, owner: str, stack: tuple[str, ...]) -> tuple[int, int]:
        if ctype.endswith("*"):
            return 4, 4
        if ctype in FROM_C:
            t = FROM_C[ctype]
            return WIDTH[t], WIDTH[t]
        if ctype not in out:
            raise LayoutError(f"{owner}: member type {ctype!r} is not an SDK value struct")
        finish(ctype, stack)
        return out[ctype]["size"], out[ctype]["_align"]

    def finish(name: str, stack: tuple[str, ...] = ()) -> None:
        if out[name]["size"] is not None:
            return
        if name in stack:
            raise LayoutError(f"recursive SDK struct {' -> '.join(stack + (name,))}")
        at, align = 0, 1
        members = []
        for ctype, mem_name, dims in out[name]["_decls"]:
            width, mem_align = type_width_align(ctype, name, stack + (name,))
            count = 1
            for d in dims:
                count *= d
            at = (at + mem_align - 1) // mem_align * mem_align
            members.append({"name": mem_name, "ctype": ctype, "dims": dims, "attrs": {}, "off": at})
            at += width * count
            align = max(align, mem_align)
        out[name]["members"] = members
        out[name]["size"] = (at + align - 1) // align * align
        out[name]["_align"] = align

    for name in out:
        finish(name)
    for s in out.values():
        s.pop("_decls", None)
        s.pop("_align", None)
    return out


def sdk_structs(headers: tuple[Path, ...] = SDK_HEADERS) -> dict[str, dict]:
    return parse_c_structs("\n".join(h.read_text(encoding="utf-8") for h in headers))


# ------------------------------------------------------------------ plain adopted structs
_S_STRUCT = re.compile(r"^struct\s+(\w+)\s*(?::\s*(?:public\s+)?(\w+))?\s*\{")
_S_MEMBER = re.compile(r"^\s+((?:const\s+)?[\w:]+(?:\s+const)?\s*\**)\s*(\w+)((?:\[[^\]]+\])*)\s*;\s*(?://(.*))?$")
_S_OFF = re.compile(r"static_assert\(\s*offsetof\(\s*(\w+)\s*,\s*(\w+)\s*\)\s*==\s*(0x[0-9a-fA-F]+|\d+)")
_S_SIZE = re.compile(r"static_assert\(\s*sizeof\(\s*(\w+)\s*\)\s*==\s*(0x[0-9a-fA-F]+|\d+)")


def parse_structs(text: str) -> dict[str, dict]:
    """{struct: {"base", "size", "vtable", "members": [{name, ctype, dims, attrs, off}]}} of a plain header."""
    out: dict[str, dict] = {}
    cur = None
    vt = None
    for line in text.splitlines():
        m = re.search(r"VTABLE:\s*GP4\s+(0x[0-9a-fA-F]{8})", line)
        if m and vt is None:
            vt = f"0x{int(m.group(1), 16):08x}"
        m = _S_STRUCT.match(line)
        if m:
            cur = out.setdefault(m.group(1), {"base": m.group(2), "size": None, "vtable": None, "members": []})
            continue
        if cur is not None and line.startswith("}"):
            cur = None
            continue
        if cur is not None:
            mm = _S_MEMBER.match(line)
            if mm:
                ctype, name, dims, comment = mm.groups()
                attrs = {}
                g = re.search(r"\bgp4:\s*(.*)$", comment or "")
                if g:
                    attrs = parse_attrs(g.group(1))
                cur["members"].append({"name": name, "ctype": " ".join(ctype.replace("const", " ").split()),
                                       "dims": [int(d, 0) for d in re.findall(r"\[\s*(0x[0-9a-fA-F]+|\d+)\s*\]", dims or "")],
                                       "attrs": attrs, "off": None})
    for sname, f, off in _S_OFF.findall(text):
        for mem in out.get(sname, {}).get("members", []):
            if mem["name"] == f:
                mem["off"] = int(off, 0)
    for sname, n in _S_SIZE.findall(text):
        if sname in out:
            out[sname]["size"] = int(n, 0)
    # a header's VTABLE line belongs to its outermost struct (the one no other struct here derives from
    # or embeds); FontManager-style headers without one keep None
    if vt and out:
        used = {s["base"] for s in out.values() if s["base"]} | {m["ctype"] for s in out.values() for m in s["members"]}
        tops = [k for k in out if k not in used]
        if len(tops) == 1:
            out[tops[0]]["vtable"] = vt
    return out


def struct_fields(structs: dict, name: str, at: int = 0, depth: int = 0) -> list[dict]:
    s = structs[name]
    fields: list[dict] = []
    if s["base"]:
        if s["base"] not in structs:
            raise LayoutError(f"{name}: base {s['base']} is not in the adopted headers")
        fields += struct_fields(structs, s["base"], at, depth + 1)
    for mem in s["members"]:
        if mem["name"].startswith(("pad", "_pad")) or mem["off"] is None:
            continue
        off = at + mem["off"]
        ct, dims = mem["ctype"], mem["dims"]
        count = 1
        for d in dims:
            count *= d
        if ct.endswith("*"):
            if mem["name"] == "vtable" and mem["off"] == 0:
                f = {"off": off, "type": "u32"}
            else:
                pointee = ct.rstrip("*").strip()
                size = structs[pointee]["size"] if pointee in structs and structs[pointee]["size"] else 0x100
                f = {"off": off, "type": "ptr", "size": size, "fill": "bytes"}
            if count > 1:
                f.update(count=count, stride=4)
            f.update(mem["attrs"])
            fields.append(f)
        elif ct in structs:
            ssize = structs[ct]["size"]
            for k in range(count):
                fields += struct_fields(structs, ct, off + k * (ssize or 0), depth + 1)
        elif ct in FROM_C:
            t = FROM_C[ct]
            f = {"off": off, "type": t}
            if count > 1:
                f.update(count=count, stride=WIDTH[t])
            f.update(mem["attrs"])
            fields.append(f)
        else:
            raise LayoutError(f"{name}.{mem['name']}: type {ct!r} is neither a scalar nor an adopted struct")
    return fields


def struct_layouts(text: str, known: dict[str, dict]) -> dict[str, dict]:
    """The `type_<Struct>` layouts of a plain adopted header; `known` holds every adopted header's
    structs (bases and members may come from other headers)."""
    mine = parse_structs(text)
    out = {}
    for name, s in mine.items():
        fields = sorted(struct_fields(known, name), key=lambda f: f["off"])
        if s["vtable"]:                                # the real vtable of the most derived class
            for f in fields:
                if f["off"] == 0 and f["type"] == "u32":
                    f["values"] = [s["vtable"]]
        lay = {"_evidence": f"generated by gp4re/layout_gen.py from the adopted header's struct {name} "
                            f"(offsets from its static_asserts)"}
        if s["size"] is not None:
            lay["size"] = s["size"]
        lay.update(fill="bytes", fields=fields)
        out[f"type_{name}"] = lay
    return out


# ------------------------------------------------------------------ files
def header_layouts(types_dir: Path = TYPES_DIR) -> dict[str, tuple[Path, dict]]:
    out = {}
    headers = sorted(types_dir.glob("*.h"))            # not proposed/: the laptop's, adopted in phase 3
    known: dict[str, dict] = sdk_structs()
    for h in headers:
        known.update(parse_structs(h.read_text(encoding="utf-8")))
    for h in headers:
        text = h.read_text(encoding="utf-8")
        lays = parse_header(text) or struct_layouts(text, known)
        for name, lay in lays.items():
            if name in out:
                raise LayoutError(f"layout {name} annotated in both {out[name][0].name} and {h.name}")
            out[name] = (h, lay)
    return out


def gen(check: bool = False, types_dir: Path = TYPES_DIR, layout_dir: Path = LAYOUT_DIR) -> list[str]:
    changed = []
    for name, (h, lay) in header_layouts(types_dir).items():
        p = layout_dir / f"{name}.json"
        text = json.dumps(lay, indent=1, ensure_ascii=False) + "\n"
        old = json.loads(p.read_text(encoding="utf-8")) if p.exists() else None
        if old != lay:
            changed.append(f"{p.name} (from {h.name})")
            if not check:
                p.write_text(text, encoding="utf-8")
    return changed


def main(argv: list[str]) -> int:
    if argv[:1] == ["gen"]:
        ch = gen(check="--check" in argv)
        for c in ch:
            print(("differs: " if "--check" in argv else "wrote ") + c)
        print(f"{len(ch)} layout(s) {'differ' if '--check' in argv else 'written'}")
        return 1 if ch and "--check" in argv else 0
    if argv[:1] == ["emit"] and len(argv) == 2:
        p = LAYOUT_DIR / f"{argv[1]}.json"
        sys.stdout.write('#pragma once\n#include <gp4/layout.h>\n\n' + emit(argv[1], json.loads(p.read_text(encoding="utf-8"))))
        return 0
    print(__doc__)
    return 2


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
