#!/usr/bin/env python3
"""Write the seven 29-slot class headers (vtables 0x005fa374 .. 0x005fa62c; laptop session 9, L1).

Reads build/types/classes/V0x<vtable>.json (python tools/laptop_class_scan.py V0x<vt> --vtable 0x<vt>
for each of the seven) and writes include/gp4/types/proposed/Class_<vtable>.h: the base
Class_005fa374 and six `struct Class_<vt> : Class_005fa374`. Field types, sizes (the factory
0x005bcd20's operator-new pushes) and notes are in the tables below; the evidence column is
computed from the JSON (uses at the member's width), and tools/laptop_class_status.py re-derives
the status words. Run from the repository root:

    python tools/laptop_gen_class29.py
    python tools/laptop_class_status.py --check && python tools/laptop_check_layout.py
"""
import json, collections, re, pathlib
OUT = pathlib.Path("include/gp4/types/proposed")
V = "005fa374 005fa3e8 005fa45c 005fa4d0 005fa544 005fa5b8 005fa62c".split()
J = {v: json.load(open(f"build/types/classes/V0x{v}.json")) for v in V}
SZ = {"005fa3e8": 0x24, "005fa45c": 0x20, "005fa4d0": 0x24, "005fa544": 0x28, "005fa5b8": 0x34, "005fa62c": 0x1c}
CT = {"005fa374": ("0x005cad60", "0x005cad80"), "005fa3e8": ("0x005cae50", "0x005cae70"), "005fa45c": ("0x005cb080", "0x005cb0a0"),
      "005fa4d0": ("0x005cb150", "0x005cb170"), "005fa544": ("0x005cb440", "0x005cb460"), "005fa5b8": ("0x005cb940", "0x005cb970"),
      "005fa62c": ("0x005cbd10", "0x005cbd30")}
# (offset, ctype, note)
F = {
 "005fa374": [(0x0, "const void*", "vtable"), (0x4, "uint32_t", "read by the derived slot-6/slot-4 overrides 0x005caec0, 0x005cb9c0, 0x005cbd40"),
              (0x8, "int32_t", "read as 4 bytes by slot 13 (0x005cadd0)"), (0xc, "uint8_t", "read by 0x005cafc0 (slot 13 of 0x005fa3e8 and 0x005fa4d0)"),
              (0xd, "uint8_t", "read by slot 13 (0x005cadd0)"), (0x10, "uint32_t", ""), (0x14, "uint32_t", "")],
 "005fa3e8": [(0x18, "int32_t", "written by slot 3 (0x005caea0)"), (0x1c, "int32_t", "written by slot 1 (0x005cae80)"),
              (0x20, "int32_t", "read by the typed getters, slots 17-28 (0x005cb020 .. 0x005cb070)")],
 "005fa45c": [(0x18, "int32_t", "read by slots 17 and 20"), (0x1c, "int32_t", "")],
 "005fa4d0": [(0x18, "float", "formatted with \"%6f\" (string 0x009ed62c) by slot 9 (0x005cb2f0)"),
              (0x1c, "float", "formatted with \"%6f\" by slot 10 (0x005cb310)"),
              (0x20, "float", "formatted with \"%6f\" by slot 11 (0x005cb330); read as 4 bytes by slots 16-27")],
 "005fa544": [(0x18, "int32_t", ""), (0x1c, "int32_t", "written by slot 13 (0x005cb870)"), (0x20, "uint32_t", ""),
              (0x24, "uint16_t*", "16-bit buffer; freed by the destructor 0x005cb460 through 0x00446a60")],
 "005fa5b8": [(0x18, "uint32_t", ""), (0x1c, "int32_t", ""), (0x20, "int32_t", ""), (0x24, "int32_t", "read by slots 17 and 20"),
              (0x28, "void*", "freed by the destructor 0x005cb970"), (0x2c, "uint32_t", ""), (0x30, "uint8_t", "")],
 "005fa62c": [(0x18, "uint8_t", "printed as \"TRUE\"/\"FALSE\" (0x009ed678 / 0x009ed670) by slot 11 (0x005cbda0)")],
}
W = {"const void*": 4, "uint32_t": 4, "int32_t": 4, "uint8_t": 1, "float": 4, "uint16_t*": 4, "void*": 4}
def evid(v, off, ct):
    uses = collections.defaultdict(set)
    for x in J[v]["fields"].get(f"0x{off:x}", []):
        if " decl " in x: continue
        t, rw, a = x.rsplit(" ", 2)
        t = t.replace("const ", "").strip()
        w = 1 if t.startswith("uint8_t[") else (4 if t.endswith("*") else {"int32_t":4,"uint32_t":4,"float":4,"uint8_t":1,"int16_t":2,"uint16_t":2}.get(t, 0))
        if w == W[ct]:
            uses[a].add(rw)
    return ", ".join(f"{a} ({''.join(sorted(rw, key='rwa'.index))})" for a, rw in sorted(uses.items()))
def name(v): return f"Class_{v}"
for v in V:
    base = v == "005fa374"
    j = J[v]; n = name(v); slots = j["slots"]
    bslots = [s["addr"] for s in J["005fa374"]["slots"]]
    ctor, dtor = CT[v]
    st = lambda a: (j["methods"].get(a) or {}).get("state") or "?"
    size = 0x18 if base else SZ[v]
    L = [f"// {n}: proposed shared type (laptop draft, not yet compiled; see docs/types/README.md).",
         "// Function states (accepted, todo, ...): state per progress/ledger.txt @ c4c3b27. Extents, callers, allocation",
         "// sites and vtable slots: frozen ledger, 2026-12-08.",
         "// One of the seven 29-slot vtables 0x005fa374 .. 0x005fa62c (laptop session 9). 0x005fa374 is the base:",
         "// its constructor 0x005cad60 is called first by each of the six derived constructors, and every slot a",
         "// derived table does not override holds the base's function. The six derived classes are built by the",
         "// factory 0x005bcd20, which reads a type index (0..5, `jmp [eax*4 + 0x5bcee8]`) and allocates each through",
         "// operator new 0x00446a40, then calls slot 13 (+0x34) on the new object.",
         "// Name: none. No string names these classes; the name is the vtable address (AGENTS.md rule 8). Probable",
         "// role (behaviour only): one typed value per class; the base's slots 18-28 return false",
         "// (`xor al, al; ret 4`, 0x005cae40) and the derived classes override them.",
         f"//   constructor          {ctor} {st(ctor)}" + ("" if base else f": runs the base constructor 0x005cad60, stores the vtable 0x{v}"),
         f"//   destructor           {dtor} {st(dtor)}" + (": stores the vtable (base destructor body; the derived destructors chain to it)" if base else ": stores the vtable, then runs the base destructor 0x005cad80"),
         "//   (no deleting-destructor slot: the six derived destructors are called only by 0x005bcc50 (todo), which",
         "//   switches on the same type index 0..5 (`jmp [eax*4 + 0x5bcce4]`) and then frees through 0x00446a60)",
         f"// Evidence: tools/laptop_class_scan.py V0x{v} --vtable 0x{v} (build/types/classes/).", "//"]
    if base:
        L += ["// Size 0x18, inferred: the base is never allocated alone. Its constructor writes +0x4 .. +0x17 and each derived",
              "// constructor writes its first own field at +0x18.", "//"]
    else:
        L += [f"// Size 0x{size:x}: `push 0x{size:x}; call 0x00446a40` before `call {ctor}` in the factory 0x005bcd20.", "//"]
    ov = [(i, s["addr"], s["state"]) for i, s in enumerate(slots) if base or s["addr"] != bslots[i]]
    if base:
        groups = collections.OrderedDict()
        for i, a, s_ in ov: groups.setdefault((a, s_), []).append(i)
        L += [f"// VTABLE: GP4 0x{v} (29 slots; slots by function):"]
        for (a, s_), ix in groups.items():
            L.append(f"//   {a} {s_ or '?'}: slots {', '.join(map(str, ix))}")
    else:
        L += [f"// VTABLE: GP4 0x{v} (29 slots). Overrides of the base's slots:"]
        line = "//  "
        for i, a, s_ in ov:
            item = f" {i} {a} ({(s_ or '?')});"
            if len(line) + len(item) > 110: L.append(line); line = "//  "
            line += item
        L.append(line.rstrip(";"))
    g = f"GP4_TYPES_PROPOSED_{n.upper()}_H"
    L += [f"#ifndef {g}", f"#define {g}", "", "#include <stddef.h>", "#include <stdint.h>", ""]
    if not base: L += ['#include "Class_005fa374.h"', ""]
    L += ["#pragma pack(push, 1)", f"// SIZE 0x{size:x}", f"struct {n}" + ("" if base else " : Class_005fa374") + " {"]
    pos = 0 if base else 0x18; members = []
    for off, ct, note in F[v]:
        if off > pos: L.append(f"    uint8_t pad_{pos:02x}[{off - pos}];")
        m = "vtable" if off == 0 else f"field_{off:02x}"
        ev = evid(v, off, ct)
        status = "confirmed" if ev else "provisional"
        decl = f"    {ct} {m};"
        L.append(f"{decl:<28}// 0x{off:03x} {status}: {ev or 'no accepted use'}" + (f" | {note}" if note else ""))
        members.append((m, off)); pos = off + W[ct]
    if size > pos: L.append(f"    uint8_t pad_{pos:02x}[{size - pos}];")
    L += ["};", "#pragma pack(pop)", ""]
    for m, off in members: L.append(f'static_assert(offsetof({n}, {m}) == 0x{off:x}, "{n}::{m}");')
    L += [f'static_assert(sizeof({n}) == 0x{size:x}, "sizeof {n}");', "", f"#endif  // {g}", ""]
    (OUT / f"{n}.h").write_text("\n".join(L))
    print(n, hex(size), [(m, hex(o)) for m, o in members])
