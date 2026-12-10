#!/usr/bin/env python3
"""Write the eleven derived 31-slot class headers (base Class_005fa6b0; laptop session 12, L1).

Reads build/types/classes/V0x<vtable>.json (python tools/laptop_class_scan.py V0x<vt> --vtable 0x<vt>
for each of the twelve vtables) and GP4.exe (read-only, through laptop_class_scan.Scan) and writes:

  include/gp4/types/proposed/Class_005fa6b0_members.h  opaque member types, one per member constructor
  include/gp4/types/proposed/Class_<vt>.h              `struct Class_<vt> : Class_005fa6b0`, eleven

Sizes: the factory 0x005c0540's `push <size>; call 0x00446a40` before each derived constructor (the scan
JSON's `allocs`). Embedded members: each derived constructor calls the base constructor 0x005ce0c0, then
one constructor per member with `lea ecx, [this + off]` (read here from the disassembly). A member whose
constructor is a 31-slot class constructor is embedded by type (Class_005fa138 in 0x005fa7d4, 0x005fa958
and 0x005fa9d4; Class_005fa8cc in 0x005fa2f8). Any other member is an opaque `Member_<ctor>` whose size
is its constructor's last store + its width, checked against the spacing of consecutive members.
Own fields: the offsets that accepted, class-tied methods use (the scan), at their width; members
written only as part of a block copy are kept as dwords: each element lies on one field of its width, so
the copy is evidence for it (owner answer 2026-12-10 (3)). Status words are left to tools/laptop_class_status.py (run it after this tool). Run from the
repository root:

    python tools/laptop_gen_class31.py
    python tools/laptop_class_status.py && python tools/laptop_check_layout.py
"""
import collections
import json
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from laptop_class_scan import Scan  # noqa: E402

OUT = ROOT / "include" / "gp4" / "types" / "proposed"
CLS = ROOT / "build" / "types" / "classes"
BASE, BASE_CTOR, FACTORY = "005fa6b0", 0x005ce0c0, "0x005c0540"
DERIVED = "005fa138 005fa228 005fa2f8 005fa754 005fa7d4 005fa850 005fa8cc 005fa958 005fa9d4 005faa50 005faacc".split()
J = {v: json.loads((CLS / f"V0x{v}.json").read_text()) for v in [BASE] + DERIVED}
W = {"uint8_t": 1, "int8_t": 1, "uint16_t": 2, "int16_t": 2, "uint32_t": 4, "int32_t": 4, "float": 4}
# own-field type choices where the accepted uses disagree on the type but not the width
PREFER = {("005fa138", 0x184): ("float", "read as float by 0x005be880; also written as uint32_t by 0x005be950"),
          ("005fa9d4", 0x708): ("float", "written as float by 0x005d7ff0; also read as uint32_t"),
          ("005fa9d4", 0x70c): ("float", "read and written as float; also written as uint32_t")}
s = Scan()
CTOR_OF = {int(next(iter(J[v]["ctors"])), 16): v for v in DERIVED}


def ctor_of(v):
    return next(a for a, c in J[v]["ctors"].items() if c["allocs"])


def dtor_of(v):
    return next(a for a, c in J[v]["ctors"].items() if not c["allocs"])


def size_of(v):
    return int(J[v]["ctors"][ctor_of(v)]["allocs"][0]["size"], 16)


def members(v):
    """[(off, ctor)] from the derived constructor: `lea ecx, [reg + off]` then `call ctor`."""
    L, out = s.insns(int(ctor_of(v), 16)), []
    for i, ins in enumerate(L):
        if ins.mnemonic != "call" or not ins.op_str.startswith("0x"):
            continue
        tgt = int(ins.op_str, 16)
        if tgt == BASE_CTOR:
            continue
        lea = [p for p in L[max(0, i - 3):i] if p.mnemonic == "lea" and p.op_str.startswith("ecx")]
        m = lea and re.search(r"\+ (0x[0-9a-f]+)\]", lea[-1].op_str)
        if m:
            out.append((int(m.group(1), 16), tgt))
    return out


def last_store(ctor):
    """(offset, width) of the highest `this`-relative store in a member constructor (ecx = this)."""
    best, this = None, {"ecx"}
    for ins in s.insns(ctor):
        if ins.mnemonic == "mov" and re.fullmatch(r"e[a-z]{2}, ecx", ins.op_str):
            this.add(ins.op_str[:3])
        m = re.match(r"(byte|word|dword|qword) ptr \[(e[a-z]{2})(?: \+ (0x[0-9a-f]+))?\],", ins.op_str)
        if ins.mnemonic in ("mov", "fstp", "fst") and m and m.group(2) in this:
            off, w = int(m.group(3) or "0", 16), {"byte": 1, "word": 2, "dword": 4, "qword": 8}[m.group(1)]
            if best is None or off + w > sum(best):
                best = (off, w)
    return best


def uses(v):
    """{off: {ctype: {func: rw}}} of non-declaration uses at offsets beyond the base (0xe0)."""
    out = collections.defaultdict(lambda: collections.defaultdict(dict))
    for k, es in J[v]["fields"].items():
        if int(k, 16) < 0xe0:
            continue
        for e in es:
            if " decl " in e:
                continue
            t, rw, a = e.rsplit(" ", 2)
            out[int(k, 16)][t.replace("const ", "").strip()][a] = rw
    return out


def state(v, a):
    return (J[v]["methods"].get(a) or {}).get("state") or s.info(int(a, 16)).get("state") or "?"


# 1. the member constructors and their opaque types
mem_of = {v: members(v) for v in DERIVED}
opaque = {}
for v in DERIVED:
    ms = mem_of[v]
    for i, (off, c) in enumerate(ms):
        if c in CTOR_OF:
            continue
        ls = last_store(c)
        size = (ls[0] + ls[1]) if ls else None
        nxt = ms[i + 1][0] - off if i + 1 < len(ms) else None
        o = opaque.setdefault(c, {"size": size, "spacing": set(), "users": set(), "last": ls})
        if nxt is not None:
            o["spacing"].add(nxt)
        o["users"].add(f"0x{v}+0x{off:x}")
for c, o in opaque.items():
    if o["size"] is None:  # no store: the space before the next member is all there is
        o["size"] = min(o["spacing"])
        o["why"] = (f"its constructor stores nothing; inferred from the spacing to the next member "
                    f"(0x{min(o['spacing']):x})")
    else:
        sp = sorted(o["spacing"])
        o["why"] = (f"the constructor's last store is +0x{o['last'][0]:x} ({o['last'][1]} bytes)"
                    + (f"; consecutive members are 0x{sp[0]:x} apart" if sp and sp[0] == o["size"] else
                       f"; the next member follows at +0x{sp[0]:x} (a lower bound)" if sp else "; a lower bound"))

g = "GP4_TYPES_PROPOSED_CLASS_005FA6B0_MEMBERS_H"
L = ["// Member types embedded in the 31-slot classes (laptop draft, not yet compiled; see docs/types/README.md).",
     "// Function states: state per progress/ledger.txt (tools/laptop_freshness.py). Extents and disassembly: frozen",
     "// ledger, 2026-12-08, and GP4.exe. Written by tools/laptop_gen_class31.py.",
     "// Each type is opaque: only its constructor (called with `lea ecx, [this + off]` by a derived 31-slot",
     "// constructor) and its size are known. Names are the constructor addresses (no string names them).",
     f"#ifndef {g}", f"#define {g}", "", "#include <stddef.h>", "#include <stdint.h>", "", "#pragma pack(push, 1)"]
for c, o in sorted(opaque.items()):
    n = f"Member_{c:08x}"
    L += [f"// {n}: constructor 0x{c:08x} ({s.info(c).get('state')}); size 0x{o['size']:x}: {o['why']}.",
          f"//   embedded at {', '.join(sorted(o['users']))}",
          f"struct {n} {{",
          f"    uint8_t data[0x{o['size']:x}];  // 0x000 provisional: opaque (only the constructor is known)",
          "};", f'static_assert(offsetof({n}, data) == 0x0, "{n}::data");',
          f'static_assert(sizeof({n}) == 0x{o["size"]:x}, "sizeof {n}");', ""]
L += ["#pragma pack(pop)", "", f"#endif  // {g}", ""]
(OUT / "Class_005fa6b0_members.h").write_text("\n".join(L))
print("Class_005fa6b0_members.h:", ", ".join(f"Member_{c:08x} 0x{o['size']:x}" for c, o in sorted(opaque.items())))


# 2. the derived headers (0x005fa138 and 0x005fa8cc first: others embed them)
def tsize(v):
    return size_of(v)


for v in DERIVED:
    n, size, ctor, dtor = f"Class_{v}", size_of(v), ctor_of(v), dtor_of(v)
    items = []  # (off, decl, width, note)
    embeds = set()
    ms = mem_of[v]
    k = 0
    while k < len(ms):
        off, c = ms[k]
        if c in CTOR_OF:  # a 31-slot class embedded by type; a run at its own stride is one array
            t = CTOR_OF[c]
            run = 1
            while k + run < len(ms) and ms[k + run][1] == c and ms[k + run][0] == off + run * size_of(t):
                run += 1
            embeds.add(t)
            items.append((off, f"Class_{t} member_{off:03x}" + (f"[{run}]" if run > 1 else ""), size_of(t) * run,
                          f"embedded Class_{t} (constructor 0x{c:08x} called with ecx = this + 0x{off:x}"
                          + (f", {run} times at stride 0x{size_of(t):x})" if run > 1 else ")")))
            k += run
            continue
        o = opaque[c]
        items.append((off, f"Member_{c:08x} member_{off:03x}", o["size"],
                      f"embedded member, constructor 0x{c:08x} ({s.info(c).get('state')}) called with ecx = this + 0x{off:x}"))
        k += 1
    spans = [(o_, o_ + w_) for o_, _, w_, _ in items]
    u = uses(v)
    inside = collections.defaultdict(list)
    for off in sorted(u):
        hit = next(((a, b) for a, b in spans if a <= off < b), None)
        if hit:
            if off != hit[0]:
                inside[hit[0]].append(off)
            continue
        types = u[off]
        widths = {W.get(t, 4 if t.endswith("*") else None) for t in types}
        if None in widths and len(types) == 1:  # a per-file array member used as a whole
            continue
        pref = PREFER.get((v, off))
        if pref:
            ct, note = pref
        else:
            plain = [t for t in types if not t.endswith("*")]
            ptrs = [t for t in types if t.endswith("*")]
            ct = ("void*" if ptrs else
                  next((t for t in plain if t.startswith("int")), plain[0]) if plain else "uint32_t")
            note = ""
            if ptrs:
                note = "pointer; the accepted code types it as " + ", ".join(sorted(set(ptrs)))
            elif len(set(plain)) > 1:
                note = "also used as " + ", ".join(sorted(set(plain) - {ct}))
            if any(rw.startswith("copy-") for t in types for rw in types[t].values()):
                note = (note + "; " if note else "") + "element of a block copy, one field of the same width: evidence (owner answer 2026-12-10 (3))"
        items.append((off, f"{ct} field_{off:03x}", W.get(ct, 4), note))
    items.sort()
    for off, ins in inside.items():
        i = next(i for i, it in enumerate(items) if it[0] == off)
        it = items[i]
        items[i] = (it[0], it[1], it[2], it[3] + "; accepted methods also reach inside it at "
                    + ", ".join(f"+0x{x - off:x}" for x in ins))
    slots = J[v]["slots"]
    bslots = [x["addr"] for x in J[BASE]["slots"]]
    ov = [(i, x["addr"], x["state"]) for i, x in enumerate(slots) if x["addr"] != bslots[i]]
    g = f"GP4_TYPES_PROPOSED_{n.upper()}_H"
    H = [f"// {n}: proposed shared type (laptop draft, not yet compiled; see docs/types/README.md).",
         "// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,",
         "// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by tools/laptop_gen_class31.py.",
         "// One of the eleven classes derived from the 31-slot base Class_005fa6b0 (laptop sessions 10 and 12).",
         f"//   constructor          {ctor} {state(v, ctor)}: runs the base constructor 0x005ce0c0, then the member constructors,",
         f"//                        and stores the vtable 0x{v}",
         f"//   destructor           {dtor} {state(v, dtor)}: stores the vtable, then runs the base destructor body 0x005ce1a0",
         "// Name: none. No string names this class; the name is the vtable address (AGENTS.md rule 8).",
         f"// Evidence: tools/laptop_class_scan.py V0x{v} --vtable 0x{v} (build/types/classes/).",
         "//",
         f"// Size 0x{size:x}: `push 0x{size:x}; call 0x00446a40` before `call {ctor}` in the factory {FACTORY}.",
         "//",
         f"// VTABLE: GP4 0x{v} (31 slots). Overrides of the base's slots:"]
    line = "//  "
    for i, a, st in ov:
        item = f" {i} {a} ({st or '?'});"
        if len(line) + len(item) > 110:
            H.append(line)
            line = "//  "
        line += item
    H += [line.rstrip(";"), f"#ifndef {g}", f"#define {g}", "", "#include <stddef.h>", "#include <stdint.h>", "",
          '#include "Class_005fa6b0.h"', '#include "Class_005fa6b0_members.h"']
    H += [f'#include "Class_{t}.h"' for t in sorted(embeds)]
    H += ["", "#pragma pack(push, 1)", f"// SIZE 0x{size:x}", f"struct {n} : Class_005fa6b0 {{"]
    pos, names = 0xe0, []
    for off, decl, w, note in items:
        if off > pos:
            H.append(f"    uint8_t pad_{pos:03x}[0x{off - pos:x}];")
        d = f"    {decl};"
        H.append(f"{d:<40}// 0x{off:03x} declared: - " + (f"| {note}" if note else ""))
        names.append((decl.split()[-1].split("[")[0], off))
        pos = off + w
    if size > pos:
        H.append(f"    uint8_t pad_{pos:03x}[0x{size - pos:x}];")
    H += ["};", "#pragma pack(pop)", ""]
    H += [f'static_assert(offsetof({n}, {m}) == 0x{o:x}, "{n}::{m}");' for m, o in names]
    H += [f'static_assert(sizeof({n}) == 0x{size:x}, "sizeof {n}");', "", f"#endif  // {g}", ""]
    (OUT / f"{n}.h").write_text("\n".join(H))
    print(n, hex(size), " ".join(f"{m}@0x{o:x}" for m, o in names))
