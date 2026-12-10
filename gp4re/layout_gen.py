"""Emulator input layouts generated from type headers (plan C1, phase 2).

    python -m gp4re.layout_gen gen [--check]     include/gp4/types/*.h -> specs/layouts/<name>.json
    python -m gp4re.layout_gen emit <name>       specs/layouts/<name>.json -> a header on stdout

The annotation grammar is in include/gp4/layout.h. `emit` and `parse_header` are inverses: for
every layout L, parse_header(emit(L)) == L (tests/test_layout_gen.py runs it over every layout in
specs/layouts/). `gen` writes only layouts whose header changed them; --check reports instead.
Headers in include/gp4/types/proposed/ (the laptop's proposals) are not read: they are adopted
by copying them into include/gp4/types/ at a phase 3 checkpoint.
"""
from __future__ import annotations

import json
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
TYPES_DIR = REPO / "include" / "gp4" / "types"
LAYOUT_DIR = REPO / "specs" / "layouts"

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


# ------------------------------------------------------------------ files
def header_layouts(types_dir: Path = TYPES_DIR) -> dict[str, tuple[Path, dict]]:
    out = {}
    for h in sorted(types_dir.glob("*.h")):            # not proposed/: the laptop's, adopted in phase 3
        for name, lay in parse_header(h.read_text(encoding="utf-8")).items():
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
