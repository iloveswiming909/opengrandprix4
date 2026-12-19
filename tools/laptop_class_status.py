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
  (block copies, owner answers 2026-12-10 (2) and (3): an element of an inlined memcpy, which
  laptop_class_scan.py records as rw copy-r/copy-w, is normal evidence when it lies on one member of
  the same width (element width for arrays): "<addr> (w, aligned copy)". It is multi-field, named as
  "multi-field: block copy by ...", only when it straddles or merges members)
  (variable-index loops, owner answer 2026-12-10 (3): a use whose type is an array, i.e. a variable
  index over the range, is multi-field when the range overlaps an offset other accepted code uses at
  another type (another width, or float vs integer): "multi-field: variable index by ..." and no width;
  "initialiser" when the stores are constants, listed in VARIDX_INIT)
  (derived evidence, owner answer 2026-12-10 (3): a base header listed in BASE_SIZE_OWN also takes the
  uses of its derived classes' tied methods below the base size, marked "via <derived class>"; only
  when the base size has its own evidence, the base constructor or destructor reaching that far.
  Without it, a field used by one derived class belongs in that derived class)
  (array decay, owner answer 2026-12-10 (10.1): an array member used without an index, recorded by
  laptop_field_usage.py as rw a with note `array decay`, is an address use of the member's start: it
  confirms the member whatever the use's declared width, and gives no width. A `partial` member that
  such a use reaches is re-derived)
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

D29 = "005fa3e8 005fa45c 005fa4d0 005fa544 005fa5b8 005fa62c".split()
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
    "Class_005fa374.h": ("Class_005fa374", ["V0x005fa374"] + [f"V0x{v}" for v in D29]),
    "Class_005fa3e8.h": ("Class_005fa3e8", ["V0x005fa3e8"]),
    "Class_005fa45c.h": ("Class_005fa45c", ["V0x005fa45c"]),
    "Class_005fa4d0.h": ("Class_005fa4d0", ["V0x005fa4d0"]),
    "Class_005fa544.h": ("Class_005fa544", ["V0x005fa544"]),
    "Class_005fa5b8.h": ("Class_005fa5b8", ["V0x005fa5b8"]),
    "Class_005fa62c.h": ("Class_005fa62c", ["V0x005fa62c"]),
    # the 31-slot base takes the uses of its derived classes' tied methods too (a derived object
    # contains the base; session 12; condition of 2026-12-10 (3) in BASE_SIZE_OWN)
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
    # the 0x005f0850 family (session 17): the base takes its own vtable's slots 6-11, which both derived
    # tables share; the derived headers hold only +0xc0 / +0xc4
    "Class_005f0850.h": ("Class_005f0850", ["V0x005f0850"]),
    "GP4ScreenTextObject.h": ("GP4ScreenTextObject", ["V0x005f0884"]),
    "GP4ScreenPosObject.h": ("GP4ScreenPosObject", ["V0x005f08b4"]),
    # 0x005f0cec and its fieldless derived class 0x005f0d14 (size 0x14 both; session 17)
    "Class_005f0cec.h": ("Class_005f0cec", ["V0x005f0cec", "V0x005f0d14"]),
    # the 0x005f0d3c family (session 18): abstract base 0xc, F1AudioDataTransfer 0x17d8
    "Class_005f0d3c.h": ("Class_005f0d3c", ["V0x005f0d3c"]),
    "F1AudioDataTransfer.h": ("F1AudioDataTransfer", ["V0x005f0d78"]),
    "Class_005fa068.h": ("Class_005fa068", ["V0x005fa068"]),  # session 18, 0xc
    # 0x005fa05c and its fieldless derived class 0x005f9e7c (size 0x10 both; session 18)
    "Class_005fa05c.h": ("Class_005fa05c", ["V0x005fa05c", "V0x005f9e7c"]),
    # 0x005f9e9c and its fieldless derived class 0x005f9c2c (size 0x28 both; session 19)
    "Class_005f9e9c.h": ("Class_005f9e9c", ["V0x005f9e9c", "V0x005f9c2c"]),
    # 0x005f0758 and its fieldless derived class 0x005f0818 (size 0x30 both, embedded; session 20)
    "Class_005f0758.h": ("Class_005f0758", ["V0x005f0758", "V0x005f0818"]),
    # derived classes of 0x005f0f38 with accepted uses of their own fields (session 20)
    "Class_005f0e00.h": ("Class_005f0e00", ["V0x005f0e00"]),
    "Class_005f0ed4.h": ("Class_005f0ed4", ["V0x005f0ed4"]),
    "Class_005f0eec.h": ("Class_005f0eec", ["V0x005f0eec"]),
    # the seven remaining derived classes of 0x005f0f38 with open methods (session 29)
    "Class_005f0cc4.h": ("Class_005f0cc4", ["V0x005f0cc4"]),
    "Class_005f0cdc.h": ("Class_005f0cdc", ["V0x005f0cdc"]),
    "Class_005f0db8.h": ("Class_005f0db8", ["V0x005f0db8"]),
    "Class_005f0e18.h": ("Class_005f0e18", ["V0x005f0e18"]),
    "Class_005f0e54.h": ("Class_005f0e54", ["V0x005f0e54"]),
    "Class_005f0e6c.h": ("Class_005f0e6c", ["V0x005f0e6c"]),
    "Class_005f0f20.h": ("Class_005f0f20", ["V0x005f0f20"]),
    # 0x005f0f38, base of 13 derived classes (size 0x68; session 20); derived evidence below 0x68 (BASE_SIZE_OWN)
    "Class_005f0f38.h": ("Class_005f0f38", ["V0x005f0f38", "V0x005f0cc4", "V0x005f0cdc", "V0x005f0db8", "V0x005f0e00", "V0x005f0e18", "V0x005f0e3c", "V0x005f0e54", "V0x005f0e6c", "V0x005f0ebc", "V0x005f0ed4", "V0x005f0eec", "V0x005f0f08", "V0x005f0f20"]),
    # 0x005f0548, base of 3 derived classes (size 0x298; session 21); derived evidence below 0x298 (BASE_SIZE_OWN)
    "Class_005f0548.h": ("Class_005f0548", ["V0x005f0548", "V0x005f0464", "V0x005f060c", "V0x005f0524"]),
    # the derived class of 0x005f0548 with accepted uses of its own fields (session 21)
    "Class_005f0524.h": ("Class_005f0524", ["V0x005f0524"]),
    # the 0x005f0b44/0x005f0b48 pair (session 30): the reflected-scene object in the global 0x00a519e8 and
    # the stack helper its draw method 0x004b13b0 builds
    "CReflectedScene.h": ("CReflectedScene", ["V0x005f0b48"]),
    "Class_005f0b44.h": ("Class_005f0b44", ["V0x005f0b44"]),
    # the 0x005f04b8/0x005f0504 pair (session 31): the device-state manager in the global 0x00a4dc28 and
    # its +0x4 handle/file manager
    "Class_005f04b8.h": ("Class_005f04b8", ["V0x005f04b8"]),
    "Class_005f0504.h": ("Class_005f0504", ["V0x005f0504"]),
    # the zero-open vtables (session 32): the render texture manager (the "Render texture manager"
    # section tag wraps its allocation in 0x00495c30; medium name) and the scene loader's records,
    # list heads and scoped guard
    "RenderTextureManager.h": ("RenderTextureManager", ["V0x005f05f0"]),
    "Class_005f04e8.h": ("Class_005f04e8", ["V0x005f04e8"]),
    "Class_005f0580.h": ("Class_005f0580", ["V0x005f0580"]),
    "Class_005f0584.h": ("Class_005f0584", ["V0x005f0584"]),
    "Class_005f0588.h": ("Class_005f0588", ["V0x005f0588"]),
    "Class_005f05bc.h": ("Class_005f05bc", ["V0x005f05bc"]),
    "Class_005f05c8.h": ("Class_005f05c8", ["V0x005f05c8"]),
    "Class_005f0f48.h": ("Class_005f0f48", ["V0x005f0f48"]),
    # the two 0x005f0f38-derived classes session 29 left without headers (their ctors/dtors have since
    # been accepted); the last one, 0x005f0e3c, is still all-todo
    "Class_005f0ebc.h": ("Class_005f0ebc", ["V0x005f0ebc"]),
    "Class_005f0f08.h": ("Class_005f0f08", ["V0x005f0f08"]),
    # session 33: the 0x005f0f4c family (GPAudio, named by its own "GPAudio::To3D()" string, and the
    # derived object F1AudioDataReceiver builds) and two member classes (inside Class_005f0524 and
    # Class_005f0e54)
    "GPAudio.h": ("GPAudio", ["V0x005f0f4c", "V0x005f0f64"]),
    "Class_005f0f64.h": ("Class_005f0f64", ["V0x005f0f64"]),
    "Class_005f05cc.h": ("Class_005f05cc", ["V0x005f05cc"]),
    "Class_005f0efc.h": ("Class_005f0efc", ["V0x005f0efc"]),
}
# Base headers that take derived evidence (owner answer 2026-12-10 (3)): base size and its own evidence,
# read from GP4.exe (the constructor's or destructor's farthest store). A derived use at or past the
# size is not a base field. Bases missing here take no derived evidence.
BASE_SIZE_OWN = {
    "Class_005fa6b0": (0xe0, "the base constructor 0x005ce0c0 (todo, disassembly) stores up to +0xdc..+0xdf"),
    "Class_005f0f38": (0x68, "the base constructor 0x004d4800 (todo, disassembly) stores up to the byte at +0x66"),
    "Class_005f0548": (0x298, "the base constructor 0x00454370 (todo, disassembly) stores up to the byte at +0x294"),
    "Class_005fa374": (0x18, "the base constructor 0x005ce0c0 (accepted) zeroes up to +0x14..+0x17"
                       .replace("0x005ce0c0", "0x005cad60")),
    "GPAudio": (0x26d, "the base constructor 0x004d6460 (accepted) stores up to the byte at +0x26c"),
}
# variable-index stores of constants (owner answer 2026-12-10 (3)): "initialiser"; none known yet
# (0x005d8700 stores its argument `value`)
VARIDX_INIT: set[str] = set()
# nested struct -> (parent class struct, parent field offset its base is loaded from)
NESTED = {
    "FontNode": ("FontManager", 0x000),          # FontManager.fonts, the list head
    "FontListEntry": ("FontManager", 0x008),     # FontManager.entries (owner answer 2026-12-10 (5))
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


def evidence(names, limit=None, mark_via=False):
    """Per offset: uses, declarations and block-copy elements of the scans `names`. names[0] is the
    class itself; uses from the others (derived classes) are kept only below `limit` and, when the
    class's own scan lacks them, marked in `via` with the derived class's name."""
    per = collections.defaultdict(lambda: {"use": collections.defaultdict(set), "decl": set(),
                                           "other": collections.defaultdict(set), "copy": set(),
                                           "via": {}, "mvar": set(), "vidx": set(),
                                           "decay": set()})
    for k, n in enumerate(names):
        d = json.loads((CLS / f"{n}.json").read_text())
        via = (f"Class_{n[3:]}" if n.startswith("V0x") else n) if (k and mark_via) else None
        for off, entries in d["fields"].items():
            if k and limit is not None and int(off, 16) >= limit:
                continue
            for e in entries:
                parts = e.rsplit(" ", 2)
                if len(parts) < 3:
                    continue
                slot = per[int(off, 16)]
                if " decl " in f" {e} ":
                    ctype, _, rest = e.partition(" decl ")
                    if not (k and mark_via):
                        slot["decl"].add((rest.split()[-1], ctype.strip()))
                else:
                    ctype, rw, addr = parts
                    if k and mark_via and ((addr, ctype) in slot["use"] or (addr, ctype, rw) in slot["copy"]):
                        continue  # the class's own scan has it (an inherited slot)
                    if rw.startswith("dec-"):  # owner answer 2026-12-10 (10.1): array decay, address use
                        rw = rw[len("dec-"):]
                        slot["decay"].add(addr)
                    if rw.startswith("var-"):  # member[expr]: a variable index over an array member
                        rw = rw[len("var-"):]
                        slot["vidx"].add((addr, ctype))
                    if rw.startswith("copy-"):  # one element of a block copy: decided per member
                        slot["copy"].add((addr, ctype, rw))
                    else:
                        slot["use"][(addr, ctype)].add(rw)
                    if via:
                        slot["via"].setdefault(addr, via)
    mark_variable_index(per)
    return per


def tclass(ctype):
    """(width, float or integer) of a scalar type: the 'type' of the variable-index rule."""
    return size_of(ctype), ctype.split("[")[0].strip() in ("float", "double")


def mark_variable_index(per):
    """Owner answer 2026-12-10 (3): an array-typed use (variable index) whose range overlaps an offset
    that other accepted code uses at another type is a multi-field access: moved from `use` to `mvar`
    at every offset of its range, so no member takes a width from it."""
    moves = []
    for off, e in list(per.items()):
        for (addr, ct), rws in list(e["use"].items()):
            if (addr, ct) not in e["vidx"]:
                continue
            m = re.match(r"^(.*?)\s*\[([^\]]+)\]$", ct)
            if not m:
                continue
            span = size_of(ct)
            if not span:
                continue
            mine = tclass(m.group(1))
            clash = sorted(o for o in range(off, off + span) if o in per and any(
                "[" not in c2 and a2 != addr and size_of(c2) and tclass(c2) != mine for (a2, c2) in per[o]["use"]))
            if clash:
                moves.append((off, span, addr, ct, rws, clash))
    for off, span, addr, ct, rws, clash in moves:
        per[off]["use"].pop((addr, ct), None)
        kind = "initialiser" if addr in VARIDX_INIT else "variable index"
        for o in range(off, off + span):
            if o in per or o == off:
                per[o]["mvar"].add((addr, kind, f"{ct} at +0x{off:x}"))


def fmt(by_addr, limit=4, via=None):
    via = via or {}
    items = [f"{a} ({''.join(sorted(x for x in v if x != 'copy'))}{', aligned copy' if 'copy' in v else ''})"
             + (f" via {via[a]}" if a in via else "") for a, v in sorted(by_addr.items())]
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
    limit = BASE_SIZE_OWN.get(cls, (None,))[0]
    ev = evidence(names, limit, mark_via=limit is not None)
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
        decayed = struct == cls and any(ev.get(int(off_s, 16), {}).get("decay", ()))
        if status == "provisional" or (status == "partial" and not decayed):
            pass  # a partial member is re-derived only when an array-decay use reaches its start (10.1)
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
            decl, copy, mvar, via = set(), set(), set(), {}
            ew = elem if arr else width
            for o in range(off, off + (width or 1)) if width else [off]:
                e = ev.get(o)
                if not e:
                    continue
                via.update(e["via"])
                mvar |= {x for x in e["mvar"] if o == off or x[2].endswith(f"+0x{o:x}")}
                for addr, ct, rw in e["copy"]:
                    # owner answer 2026-12-10 (3): an element on one member of its width is evidence
                    if ew and size_of(ct) == ew and (o - off) % ew == 0 and o + ew <= off + width:
                        use[addr] |= {rw[len("copy-"):], "copy"}
                    else:
                        copy.add(addr)
            for k in range(n):
                e = ev.get(off + k * (elem or 0))
                if not e:
                    continue
                for (addr, ct), rws in e["use"].items():
                    # an embedded struct (base-class subobject, width unknown) takes any use at its start
                    ok = elem is None or size_of(ct) in ({elem, width} if arr else {width})
                    # array decay at the member's start: an address use, no width evidence (10.1)
                    ok = ok or (k == 0 and addr in e["decay"])
                    (use if ok else other)[addr] |= rws
                decl |= {a for a, _ in e["decl"]}
            decl = sorted(decl)
            if use:
                new, evs = "confirmed", fmt(use, via=via)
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
            for addr, kind, what in sorted(mvar):
                evs += f"; multi-field: {kind} by {addr} ({what}" + (f", via {via[addr]})" if addr in via else ")")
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
