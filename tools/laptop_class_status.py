#!/usr/bin/env python3
"""Re-derive the status words of the hand-written R5 class headers (evidence rule of 2026-12-09).

The class headers in include/gp4/types/proposed/ are written by hand from
tools/laptop_class_scan.py's JSON (build/types/classes/). This tool rewrites only the
`// 0x<off> <status>: <evidence>` part of each member comment, keeping the note after " | ":

  confirmed  used (r, w, rw or a) with the member's width by an accepted method tied to the class
             (a vtable slot, a constructor that stores the vtable, ecx = the static instance) or at
             static instance + offset. Every method laptop_class_scan.py lists is tied this way.
  probable   used with the member's width, but not by a tied method (none today for top-level
             class members; see nested types below)
  declared   declared at this offset by a tied method's per-file `this` struct, never used
  partial    only used with another width (kept when the header already says partial)
  (block copies, owner answer 2026-12-10 (2): an element of an inlined memcpy, which
  laptop_class_scan.py records as rw copy-r/copy-w, is a multi-field access: it is named in the
  evidence as "multi-field: block copy by ..." and never confirms a width)
  (an array member counts uses of any element at the element width; an embedded struct such as a
  base-class subobject counts any use at its start)
  provisional no accepted use or declaration (disassembly, specs/ or community source only)

`partial` and `provisional` members are left as they are.

Nested types (owner ruling 2026-12-09): a struct that is not the class itself (FontNode,
ResourceRecord, listed in NESTED with the parent field its base is loaded from) is confirmed only
when the chain is shown: the member is used by a method tied to the parent class that also reads
the parent field, and that parent field is itself confirmed. The evidence names the method and
the parent field. If the parent field is only probable (or the use is not by such a method), the
nested member is probable at most. Decl-only evidence becomes `declared`.

Static-instance globals (owner ruling 2026-12-09): a GP4_GLOBAL at instance + k is tied only if
k is below the instance's size evidence (the next global the original references);
tools/laptop_class_scan.py applies this when it writes the JSON.

    python tools/laptop_class_status.py            # rewrite every class header, print counts
    python tools/laptop_class_status.py --check    # print what would change, write nothing
"""
from __future__ import annotations

import argparse
import collections
import json
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
HDR = ROOT / "include" / "gp4" / "types" / "proposed"
CLS = ROOT / "build" / "types" / "classes"

D31 = "005fa138 005fa228 005fa2f8 005fa754 005fa7d4 005fa850 005fa8cc 005fa958 005fa9d4 005faa50 005faacc".split()
# header -> (class struct, scan JSONs of its vtables / instance)
HEADERS = {
    "SlotTable.h": ("SlotTable", ["HandleTable"]),
    "VoiceSlotTable.h": ("VoiceSlotTable", ["VoiceManager"]),
    "FontManager.h": ("FontManager", ["FontManager"]),
    "ResourceCache.h": ("ResourceCache", ["ResourceCache"]),
    "CAAudioDriverDX8EAX.h": ("CAAudioDriverDX8EAX", ["V0x005f9a40", "V0x005f9eb8", "V0x005f9c80"]),
    "CGP4Shader.h": ("CGP4Shader", ["CGP4Shader"]),
    "CGP4CarShadowShader.h": ("CGP4CarShadowShader", ["CGP4CarShadowShader"]),
    "CGP4AdvancedCarShader.h": ("CGP4AdvancedCarShader", ["CGP4AdvancedCarShader"]),
    "CGP4CarShader.h": ("CGP4CarShader", ["CGP4CarShader"]),
    "CGP4CockpitShader.h": ("CGP4CockpitShader", ["CGP4CockpitShader"]),
    "CGP4HeatShader.h": ("CGP4HeatShader", ["CGP4HeatShader"]),
    "CGP4LightMapShader.h": ("CGP4LightMapShader", ["CGP4LightMapShader"]),
    "CGP4ReflectionShader.h": ("CGP4ReflectionShader", ["CGP4ReflectionShader"]),
    "CGP4ShadowShader.h": ("CGP4ShadowShader", ["CGP4ShadowShader"]),
    "CGP4SingleTextureShader.h": ("CGP4SingleTextureShader", ["CGP4SingleTextureShader"]),
    "CGP4SteeringWheelShader.h": ("CGP4SteeringWheelShader", ["CGP4SteeringWheelShader"]),
    "CGP4TexGenShader.h": ("CGP4TexGenShader", ["CGP4TexGenShader"]),
    "CGP4TrackShader.h": ("CGP4TrackShader", ["CGP4TrackShader"]),
    "CGP4VertexBlendShader.h": ("CGP4VertexBlendShader", ["CGP4VertexBlendShader"]),
    "CGP4WorldShader.h": ("CGP4WorldShader", ["CGP4WorldShader"]),
    "Class_005fa374.h": ("Class_005fa374", ["V0x005fa374"]),
    "Class_005fa3e8.h": ("Class_005fa3e8", ["V0x005fa3e8"]),
    "Class_005fa45c.h": ("Class_005fa45c", ["V0x005fa45c"]),
    "Class_005fa4d0.h": ("Class_005fa4d0", ["V0x005fa4d0"]),
    "Class_005fa544.h": ("Class_005fa544", ["V0x005fa544"]),
    "Class_005fa5b8.h": ("Class_005fa5b8", ["V0x005fa5b8"]),
    "Class_005fa62c.h": ("Class_005fa62c", ["V0x005fa62c"]),
    # the 31-slot base takes the uses of its derived classes' tied methods too (a derived object
    # contains the base; session 12): only offsets below 0xe0 are base members
    "Class_005fa6b0.h": ("Class_005fa6b0", ["V0x005fa6b0"] + [f"V0x{v}" for v in D31]),
    "Class_005fa138.h": ("Class_005fa138", ["V0x005fa138"]),
    "Class_005fa228.h": ("Class_005fa228", ["V0x005fa228"]),
    "Class_005fa2f8.h": ("Class_005fa2f8", ["V0x005fa2f8"]),
    "Class_005fa754.h": ("Class_005fa754", ["V0x005fa754"]),
    "Class_005fa7d4.h": ("Class_005fa7d4", ["V0x005fa7d4"]),
    "Class_005fa850.h": ("Class_005fa850", ["V0x005fa850"]),
    "Class_005fa8cc.h": ("Class_005fa8cc", ["V0x005fa8cc"]),
    "Class_005fa958.h": ("Class_005fa958", ["V0x005fa958"]),
    "Class_005fa9d4.h": ("Class_005fa9d4", ["V0x005fa9d4"]),
    "Class_005faa50.h": ("Class_005faa50", ["V0x005faa50"]),
    "Class_005faacc.h": ("Class_005faacc", ["V0x005faacc"]),
}
# nested struct -> (parent class struct, parent field offset its base is loaded from)
NESTED = {
    "FontNode": ("FontManager", 0x000),          # FontManager.fonts, the list head
    "ResourceRecord": ("ResourceCache", 0x210),  # ResourceCache.records, 1-based array
}
SIZES = {"int8_t": 1, "uint8_t": 1, "char": 1, "bool": 1, "int16_t": 2, "uint16_t": 2, "wchar_t": 2,
         "int32_t": 4, "uint32_t": 4, "float": 4, "int": 4, "unsigned": 4, "double": 8,
         "int64_t": 8, "uint64_t": 8}
MEMBER = re.compile(r"^(\s*(?:const\s+)?([A-Za-z_][\w:]*)\s*(\**)\s*([A-Za-z_]\w*)\s*((?:\[[^\]]+\])*)\s*;\s*//\s*)"
                    r"(0x[0-9a-fA-F]+)\s+(confirmed|probable|declared|partial|provisional)\b(.*)$")
USE = re.compile(r"\((?!decl)[^)]*\b(r|w|a|rw|rr|ww|rrw|rww|rrww|wa|ra)\b")


def size_of(ctype: str, stars: str = "", arr: str = ""):
    ctype = ctype.replace("const ", "").strip()
    m = re.fullmatch(r"(.+?)\s*((?:\[[^\]]+\])+)", ctype)  # array suffix first: `void*[4]` (session 10)
    if m:
        ctype, arr = m.group(1).strip(), m.group(2) + arr
    if ctype.endswith("*"):
        ctype, stars = ctype.rstrip("*").strip(), stars + "*"
    s = 4 if stars else SIZES.get(ctype)
    for n in re.findall(r"\[([^\]]+)\]", arr):
        try:
            s = s * int(eval(n, {"__builtins__": {}}, {})) if s else None  # noqa: S307 - literals
        except Exception:
            return None
    return s


def evidence(names):
    per = collections.defaultdict(lambda: {"use": collections.defaultdict(set), "decl": set(),
                                           "other": collections.defaultdict(set), "copy": set()})
    for n in names:
        d = json.loads((CLS / f"{n}.json").read_text())
        for off, entries in d["fields"].items():
            for e in entries:
                parts = e.rsplit(" ", 2)
                if len(parts) < 3:
                    continue
                if " decl " in f" {e} ":
                    ctype, _, rest = e.partition(" decl ")
                    per[int(off, 16)]["decl"].add((rest.split()[-1], ctype.strip()))
                else:
                    ctype, rw, addr = parts
                    if rw.startswith("copy-"):  # one element of a block copy: multi-field, not a width
                        per[int(off, 16)]["copy"].add(addr)
                    else:
                        per[int(off, 16)]["use"][(addr, ctype)].add(rw)
    return per


def fmt(by_addr, limit=4):
    items = [f"{a} ({''.join(sorted(v))})" for a, v in sorted(by_addr.items())]
    return ", ".join(items[:limit]) + (f" +{len(items) - limit}" if len(items) > limit else "")


CHAIN = re.compile(r";\s*(?:chain|no chain)\b.*$")
ADDR_USE = re.compile(r"(0x[0-9a-fA-F]{8}) \(([^)]*)\)")


def nested_status(e, cls_status, struct, ev, tied, cls_names):
    """Status and evidence of a nested-type member under the chain rule (see the docstring)."""
    e = CHAIN.sub("", e.lstrip(": ").strip())
    users = [a for a, inner in ADDR_USE.findall(e) if USE.search(f"({inner})")]
    if not users:
        return ("declared", e) if "decl" in e else ("provisional", e or "no accepted use or declaration")
    parent, poff = NESTED[struct]
    pname = cls_names.get(poff, f"0x{poff:03x}")
    pst = cls_status.get(poff, "provisional")
    readers = {a for (a, _), rws in ev.get(poff, {}).get("use", {}).items() if any("r" in x for x in rws)}
    chain = [a for a in users if a in tied and a in readers]
    if not chain:
        return "probable", f"{e}; no chain: no tied {parent} method that uses it reads {parent}.{pname} (0x{poff:03x})"
    link = f"{chain[0]} loads {parent}.{pname} (0x{poff:03x}, {pst})"
    return ("confirmed" if pst == "confirmed" else "probable"), f"{e}; chain: {link}"


def rewrite(path: pathlib.Path, cls: str, names):
    ev = evidence(names)
    tied = set()
    for n in names:
        tied |= set(json.loads((CLS / f"{n}.json").read_text())["methods"])
    lines = path.read_text().splitlines()
    before, after = collections.Counter(), collections.Counter()
    cls_status, cls_names, nested = {}, {}, []
    struct = None
    for i, ln in enumerate(lines):
        sm = re.match(r"\s*struct\s+(\w+)\s*(?::\s*\w+\s*)?\{", ln)  # `struct X : Base {` too (session 12)
        if sm:
            struct = sm.group(1)
        m = MEMBER.match(ln)
        if not m:
            continue
        head, ctype, stars, mname, arr, off_s, status, rest = m.groups()
        note = rest.split(" | ", 1)[1] if " | " in rest else ""
        before[status] += 1
        new, evs = status, None
        if status in ("partial", "provisional"):
            pass
        elif struct != cls:  # nested type: decided after the class members (chain rule)
            if struct in NESTED:
                nested.append((i, struct, head, off_s, status, rest, note))
                before[status] -= 1
                continue
            e = rest.split(" | ")[0]
            if not USE.search(e) and "decl" in e:
                new, evs = "declared", e.lstrip(": ").strip()
        else:
            off, width = int(off_s, 16), size_of(ctype, stars, arr)
            elem = size_of(ctype, stars)  # element width of an array member
            n = width // elem if (arr and width and elem) else 1
            use = collections.defaultdict(set)
            other = collections.defaultdict(set)
            decl, copy = set(), set()
            for k in range(n):
                e = ev.get(off + k * (elem or 0))
                if not e:
                    continue
                copy |= e["copy"]
                for (addr, ct), rws in e["use"].items():
                    # an embedded struct (base-class subobject, width unknown) takes any use at its start
                    ok = elem is None or size_of(ct) in ({elem, width} if arr else {width})
                    (use if ok else other)[addr] |= rws
                decl |= {a for a, _ in e["decl"]}
            decl = sorted(decl)
            if use:
                new, evs = "confirmed", fmt(use)
                if other:
                    evs += f"; also another width: {fmt(other, 2)}"
            elif other:
                new, evs = "partial", f"only another width: {fmt(other)}"
            elif decl:
                new, evs = "declared", "decl in " + ", ".join(decl[:4]) + (f" +{len(decl) - 4}" if len(decl) > 4 else "")
            else:
                new, evs = "provisional", "no accepted use or declaration"
            if copy:
                evs += "; multi-field: block copy by " + ", ".join(sorted(copy)[:4])
        if struct == cls:
            cls_status[int(off_s, 16)] = new
            cls_names[int(off_s, 16)] = mname
        after[new] += 1
        if evs is not None:
            lines[i] = f"{head}{off_s} {new}: {evs}" + (f" | {note}" if note else "")
    for i, struct, head, off_s, status, rest, note in nested:
        before[status] += 1
        new, evs = nested_status(rest.split(" | ")[0], cls_status, struct, ev, tied, cls_names)
        after[new] += 1
        lines[i] = f"{head}{off_s} {new}: {evs}" + (f" | {note}" if note else "")
    return "\n".join(lines) + "\n", before, after


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args()
    for h, (cls, names) in HEADERS.items():
        p = HDR / h
        text, b, af = rewrite(p, cls, names)
        if not a.check:
            p.write_text(text)
        print(f"{h}: before {dict(b)} after {dict(af)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
