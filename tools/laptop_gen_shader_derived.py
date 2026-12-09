#!/usr/bin/env python3
"""Write the derived shader headers whose extra fields only their constructors touch (laptop session 9, L1).

Owner answer 2026-12-09 (4): the derived-header rule counts the constructor, so a class-tied
constructor's write to a field is confirmed evidence. For each class in CLASSES this reads
build/types/classes/<Class>.json (python tools/laptop_class_scan.py <Class> --vtable <vt>) and writes
include/gp4/types/proposed/<Class>.h as `struct <Class> : CGP4Shader`: the size from the shader
factory 0x0045e7e0's HeapAlloc, `field_<off>` members (neither a string nor GP4PP names any of
them), status and evidence per field, and offset and size asserts. tools/laptop_class_status.py
re-derives the status words. Run from the repository root:

    python tools/laptop_gen_shader_derived.py
    python tools/laptop_class_status.py --check && python tools/laptop_check_layout.py
"""
from __future__ import annotations

import collections
import json
import pathlib
import re
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
OUT = ROOT / "include" / "gp4" / "types" / "proposed"
CLS = ROOT / "build" / "types" / "classes"
# class -> (constructor, size from `push N` before the HeapAlloc in 0x0045e7e0)
CLASSES = {
    "CGP4AdvancedCarShader": (0x00446a80, 0x6c), "CGP4CarShader": (0x00448090, 0x68),
    "CGP4CockpitShader": (0x00449380, 0x64), "CGP4HeatShader": (0x0044e0a0, 0x64),
    "CGP4LightMapShader": (0x0044e750, 0x64), "CGP4ReflectionShader": (0x0045d930, 0x68),
    "CGP4ShadowShader": (0x0045fa70, 0x68), "CGP4SingleTextureShader": (0x00460100, 0x64),
    "CGP4SteeringWheelShader": (0x00460860, 0x64), "CGP4TexGenShader": (0x00460e80, 0x64),
    "CGP4TrackShader": (0x00463ae0, 0x70), "CGP4VertexBlendShader": (0x004688a0, 0x64),
    "CGP4WorldShader": (0x0046a610, 0x6c),
}
WIDTH = {"int8_t": 1, "uint8_t": 1, "bool": 1, "int16_t": 2, "uint16_t": 2, "int32_t": 4, "uint32_t": 4, "float": 4}


def ctor_values(ctor):
    """offset -> immediate the constructor stores there (`mov ... ptr [reg + off], imm`)."""
    out = subprocess.run([sys.executable, str(ROOT / "tools/laptop_ro.py"), "asm", f"0x{ctor:08x}"],
                         capture_output=True, text=True, cwd=ROOT).stdout
    vals = {}
    for m in re.finditer(r"mov (?:byte|dword) ptr \[e\w\w \+ (0x6[0-9a-f])\], (0x[0-9a-f]+|\d+)\s*$", out, re.M):
        vals[int(m.group(1), 16)] = m.group(2)
    return vals


def main():
    for cls, (ctor, size) in CLASSES.items():
        j = json.loads((CLS / f"{cls}.json").read_text())
        vt = j["vtable"]
        dtors = [a for a in j["ctors"] if int(a, 16) != ctor]
        st = lambda a: (j["methods"].get(a) or {}).get("state") or "?"
        fields = {}
        for k, vals in j["fields"].items():
            off = int(k, 16)
            if off < 0x60:
                continue
            uses = collections.defaultdict(set)
            types = collections.Counter()
            for x in vals:
                if " decl " in x:
                    continue
                t, rw, a = x.rsplit(" ", 2)
                uses[a].add(rw)
                types[t] += 1
            if uses:
                t = types.most_common(1)[0][0]
                fields[off] = (t, uses)
        vals = ctor_values(ctor)
        g = f"GP4_TYPES_PROPOSED_{cls.upper()}_H"
        L = [f"// {cls}: proposed shared type (laptop draft, not yet compiled; see docs/types/README.md).",
             "// Function states (accepted, todo, ...): state per progress/ledger.txt @ c4c3b27. Extents, callers, allocation",
             "// sites and vtable slots: frozen ledger, 2026-12-08.",
             "// Derived-header rule as amended by the owner on 2026-12-09 (4): the constructor counts, so its writes",
             "// are confirmed evidence. Of the accepted code, only the constructor touches the extra fields.",
             f"// Name: confirmed. The constructor stores at +0x14 a pointer to the name string \"{cls}[...]\".",
             f"//   constructor          0x{ctor:08x} {st(f'0x{ctor:08x}')}: runs the CGP4Shader constructor 0x0045eeb0, stores",
             f"//                        the vtable {vt} and the name",
             *[f"//   destructor           {d} {st(d)} (stores the vtable, then runs 0x0045ef30)" for d in dtors],
             f"// Evidence: tools/laptop_class_scan.py {cls} --vtable {vt} (build/types/classes/).",
             "//",
             f"// Size 0x{size:x}: `push 0x{size:x}; push 0; call esi (GetProcessHeap); push eax; call ebp (HeapAlloc)` before",
             f"// `call 0x{ctor:08x}` in the shader factory 0x0045e7e0.",
             f"#ifndef {g}", f"#define {g}", "", "#include <stddef.h>", "#include <stdint.h>", "",
             '#include "CGP4Shader.h"', "", "#pragma pack(push, 1)", f"// SIZE 0x{size:x}",
             f"struct {cls} : CGP4Shader {{"]
        pos, members = 0x60, []
        for off in sorted(fields):
            t, uses = fields[off]
            if off > pos:
                L.append(f"    uint8_t pad_{pos:02x}[{off - pos}];")
            m = f"field_{off:02x}"
            ev = ", ".join(f"{a} ({''.join(sorted(rw, key='rwa'.index))})" for a, rw in sorted(uses.items()))
            note = f" | {vals[off]} after construction" if off in vals else ""
            decl = f"    {t} {m};"
            L.append(f"{decl:<28}// 0x{off:03x} confirmed: {ev}{note}")
            members.append((m, off))
            pos = off + WIDTH[t]
        if size > pos:
            L.append(f"    uint8_t pad_{pos:02x}[{size - pos}];  // no accepted code touches these bytes")
        L += ["};", "#pragma pack(pop)", ""]
        L += [f'static_assert(offsetof({cls}, {m}) == 0x{o:x}, "{cls}::{m}");' for m, o in members]
        L += [f'static_assert(sizeof({cls}) == 0x{size:x}, "sizeof {cls}");', "", f"#endif  // {g}", ""]
        (OUT / f"{cls}.h").write_text("\n".join(L))
        print(f"{cls}.h: 0x{size:x}, {len(members)} fields")
    return 0


if __name__ == "__main__":
    sys.exit(main())
