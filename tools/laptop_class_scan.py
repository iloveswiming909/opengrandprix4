#!/usr/bin/env python3
"""Collect the evidence for one R5 class (read-only: GP4.exe, the frozen ledger, accepted sources).

Given a static instance (--instance) and/or a vtable (--vtable), it lists:

  * methods: functions called with ecx = the instance (`mov ecx, inst` then `call`/`jmp` within
    8 instructions, ecx untouched), with the call site; and the vtable's slots (read from the
    image until a word is not a function start);
  * constructors: functions that store the vtable (`mov dword ptr [reg], vt`); for each, the
    `push N; call X` allocation in its callers just before the constructor call (size N);
  * fields: every GP4_FIELD/struct-member row of build/types/field-usage.tsv in those methods
    whose base is `this`/`self`/ecx-derived, or a GP4_GLOBAL at instance + k with k below the
    instance's size evidence (the next global the original references; ruling of 2026-12-09);
    accesses at or past it are listed under `outside_instance` and do not count;
  * the ledger state and name of every function involved.

It prints a short summary and writes the full JSON to build/types/classes/<name>.json, which the
hand-written header in include/gp4/types/proposed/ cites.

    python tools/laptop_class_scan.py FontManager --instance 0x00b2ec28
    python tools/laptop_class_scan.py VoiceManager --vtable 0x005f9c4c
    python tools/laptop_class_scan.py --names   # docs/names/proposed-classes.tsv from classes.in.tsv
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
import struct
import sys

import capstone
from capstone import x86

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(ROOT / "tools"))
from gp4re.binary import Binary  # noqa: E402
from gp4re.paths import find_exe  # noqa: E402
from laptop_freshness import states_now, exported_src, extents_now, LABEL_NOW, LABEL_EXTENTS, LABEL_FROZEN  # noqa: E402
import laptop_field_usage as fu  # noqa: E402

LEDGER = ROOT / "state/backups/gp4re.20261208-laptop-frozen.sqlite"
OUTDIR = ROOT / "build/types/classes"
SELF = re.compile(r"__(?:fastcall|thiscall)\s+\w+\(\s*(?:const\s+)?(\w+)\s*\*\s*\w+")
THIS = re.compile(r"\b(this|self|obj|object|ecx|r->ecx|c\.ecx)\b")
_SELF_ONLY = re.compile(r"(this|self|obj|object|ecx|r->ecx|c\.ecx|r\.ecx|param1:ecx)")
_CASTS = re.compile(r"^(?:reinterpret_cast|static_cast|const_cast)<[^<>]*(?:<[^<>]*>[^<>]*)?>\((.*)\)$|^\((?:const)?\w+\*?\)(.*)$")


def self_alias(origin: str) -> bool:
    """True when a base's origin is `this` itself, only cast (owner answer 2026-12-10 (9c)). A pointer loaded
    from a field (`self->Target04`), an element (`&self->Entries[i]`), an adjusted pointer (`self - 0xc`) or a
    call result is another object: its offsets are not the class's own."""
    o = origin.replace(" ", "")
    if o.startswith("multi|"):
        return False
    for _ in range(8):
        while o.startswith("(") and o.endswith(")") and _balanced(o[1:-1]):
            o = o[1:-1]
        m = _CASTS.match(o)
        if not m:
            break
        o = m.group(1) if m.group(1) is not None else m.group(2)
    return bool(_SELF_ONLY.fullmatch(o))


def _balanced(t: str) -> bool:
    d = 0
    for ch in t:
        d += {"(": 1, ")": -1}.get(ch, 0)
        if d < 0:
            return False
    return d == 0


class Scan:
    def __init__(self):
        self.bin = Binary.load(find_exe())
        db = self.db = sqlite3.connect(f"file:{LEDGER}?mode=ro", uri=True)
        self.funcs = extents_now()  # starts and extents per progress/functions.tsv
        self.starts = [a for a, _ in self.funcs]
        self.ext = dict(self.funcs)
        # states and sources per progress/ledger.txt; edges and names: frozen ledger, 2026-12-08
        self.state = states_now()
        self.src = {**dict(db.execute("select addr, src from ledger where src is not null")), **exported_src()}
        self.name = dict(db.execute("select addr, name from names"))
        self.callers = collections.defaultdict(set)
        for s, d in db.execute("select src, dst from edges"):
            self.callers[d].add(s)
        self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.md.detail = True
        self.code = [(s.va, self.bin.read(s.va, min(s.vsize, s.raw_size))) for s in self.bin.code_sections()]
        self._ins = {}

    def func_of(self, a):
        i = bisect.bisect_right(self.starts, a) - 1
        return self.funcs[i][0] if i >= 0 and a < self.funcs[i][1] else None

    def insns(self, f):
        if f not in self._ins:
            end = self.ext.get(f, f)
            self._ins[f] = list(self.md.disasm(self.bin.read(f, max(0, end - f)), f))
        return self._ins[f]

    def info(self, f):
        return {"addr": f"0x{f:08x}", "state": self.state.get(f), "name": self.name.get(f),
                "src": self.src.get(f)}

    def imm_refs(self, value):
        """(function, instruction index) of every instruction with `value` as an operand."""
        pat = struct.pack("<I", value)
        out = set()
        for base, data in self.code:
            i = data.find(pat)
            while i >= 0:
                f = self.func_of(base + i)
                if f is not None:
                    for k, ins in enumerate(self.insns(f)):
                        if ins.address <= base + i < ins.address + ins.size:
                            out.add((f, k))
                            break
                i = data.find(pat, i + 1)
        return sorted(out)

    def instance_size(self, inst):
        """Size evidence of a static instance: the distance to the next global the original code
        references (func_globals of the frozen ledger). A GP4_GLOBAL at instance + k counts toward
        the class only if k is below it (owner ruling 2026-12-09)."""
        row = self.db.execute("select min(gaddr) from func_globals where gaddr > ?", (inst,)).fetchone()
        return (row[0] - inst) if row and row[0] else 0x1000

    def methods_of_instance(self, inst):
        out = collections.defaultdict(list)
        for f, k in self.imm_refs(inst):
            L = self.insns(f)
            ins = L[k]
            if not (ins.mnemonic == "mov" and ins.op_str.startswith("ecx,")):
                continue
            for j in range(k + 1, min(k + 9, len(L))):
                n = L[j]
                if n.mnemonic in ("call", "jmp") and n.operands[0].type == x86.X86_OP_IMM:
                    out[n.operands[0].imm].append(f"0x{n.address:08x} in 0x{f:08x}")
                    break
                if "ecx" in n.op_str.split(",")[0] or n.mnemonic in ("ret", "call", "jmp"):
                    break
        return out

    def vtable_slots(self, vt):
        slots = []
        a = vt
        while True:
            try:
                w = self.bin.u32(a)
            except Exception:  # noqa: BLE001
                break
            if w not in self.ext or (a != vt and self.imm_refs(a)):
                break  # not code, or the start of the next vtable (an address code refers to)
            slots.append(w)
            a += 4
        return slots

    def constructors(self, vt):
        ctors = {}
        for f, k in self.imm_refs(vt):
            ins = self.insns(f)[k]
            if ins.mnemonic == "mov" and ins.operands[0].type == x86.X86_OP_MEM and ins.operands[0].mem.disp == 0:
                allocs = []
                for c in sorted(self.callers.get(f, ())):
                    L = self.insns(c)
                    for j, n in enumerate(L):
                        if n.mnemonic == "call" and n.operands[0].type == x86.X86_OP_IMM and n.operands[0].imm == f:
                            for b in range(j - 1, max(-1, j - 14), -1):
                                p = L[b]
                                if p.mnemonic == "call" and b > 0 and L[b - 1].mnemonic == "push" \
                                        and L[b - 1].operands[0].type == x86.X86_OP_IMM:
                                    allocs.append({"caller": f"0x{c:08x}", "site": f"0x{p.address:08x}",
                                                   "alloc": f"0x{p.operands[0].imm:08x}" if p.operands[0].type == x86.X86_OP_IMM else p.op_str,
                                                   "size": f"0x{L[b - 1].operands[0].imm:x}"})
                                    break
                ctors[f] = {"store": f"0x{ins.address:08x} {ins.mnemonic} {ins.op_str}", "allocs": allocs}
        return ctors


def write_class_names():
    """The class-name output (owner answer 2026-12-09 (4), A3): docs/names/classes.in.tsv holds the class
    name decisions (constructors, destructors, deleting destructors, vtable slots and static instances
    of the classes scanned here, each with its evidence); proposed-classes.tsv is generated from it."""
    from laptop_names_common import CLASSES_IN, NAMES, read_input, write_names
    rows = read_input(CLASSES_IN)
    n = write_names(NAMES / "proposed-classes.tsv", rows)
    print(f"docs/names/proposed-classes.tsv: {n} rows from {CLASSES_IN.relative_to(ROOT)}")
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("name", nargs="?")
    ap.add_argument("--names", action="store_true",
                    help="write docs/names/proposed-classes.tsv (with ident) from docs/names/classes.in.tsv and stop")
    ap.add_argument("--instance", type=lambda x: int(x, 0))
    ap.add_argument("--vtable", type=lambda x: int(x, 0))
    ap.add_argument("--method", action="append", default=[], type=lambda x: int(x, 0),
                    help="extra methods known from elsewhere")
    a = ap.parse_args()
    if a.names:
        return write_class_names()
    if not a.name:
        ap.error("name is required unless --names")
    s = Scan()
    out = {"name": a.name, "instance": a.instance and f"0x{a.instance:08x}", "vtable": a.vtable and f"0x{a.vtable:08x}"}
    methods = collections.defaultdict(list)
    if a.instance:
        for m, sites in s.methods_of_instance(a.instance).items():
            methods[m] += [f"ecx=instance at {x}" for x in sites]
    slots = []
    if a.vtable:
        slots = s.vtable_slots(a.vtable)
        for i, m in enumerate(slots):
            methods[m].append(f"vtable slot {i} (+0x{4 * i:x})")
        out["ctors"] = {f"0x{f:08x}": dict(v, **s.info(f)) for f, v in s.constructors(a.vtable).items()}
        for f in s.constructors(a.vtable):
            methods[f].append("stores the vtable")
    for m in a.method:
        methods[m].append("given")
    out["slots"] = [dict(s.info(m), slot=i) for i, m in enumerate(slots)]
    out["methods"] = {f"0x{m:08x}": dict(s.info(m), why=w) for m, w in sorted(methods.items())}

    want = {f"0x{m:08x}" for m in methods}
    # the per-file struct each method declares for its `this` (first parameter)
    self_struct = {}
    for m in methods:
        src = s.src.get(m)
        if src and (ROOT / src).exists():
            sm = SELF.search((ROOT / src).read_text())
            if sm:
                self_struct[f"0x{m:08x}"] = sm.group(1)
    fields = collections.defaultdict(list)
    outside = collections.defaultdict(list)
    size = s.instance_size(a.instance) if a.instance else 0
    if a.instance:
        out["instance_size"] = f"0x{size:x}"
        out["instance_size_evidence"] = f"next global referenced by the original code: 0x{a.instance + size:08x}"
    with open(fu.OUT, newline="") as fh:
        for r in csv.DictReader(fh, delimiter="\t"):
            if r.get("note") == "beyond size":  # constant index past the known size: maybe the next object
                continue
            if r["rw"] == "decl":
                if self_struct.get(r["addr"]) == r["struct"] and re.fullmatch(r"0x[0-9a-fA-F]+", r["offset"]) \
                        and not (re.fullmatch(r"Unknown[0-9A-Fa-f]*", r["base"]) and "[" in r["ctype"]):
                    fields[int(r["offset"], 16)].append(f"{r['ctype']} decl {r['base']} {r['addr']}")
                continue
            off = None
            if r["addr"] in want and r["base"] not in ("GLOBAL", "ARRAY") and \
                    (self_alias(r["base"]) or self_alias(r["base_origin"])) and re.fullmatch(r"0x[0-9a-fA-F]+", r["offset"]):
                off = int(r["offset"], 16)
            elif a.instance and r["addr"] in want and re.fullmatch(
                    f"GP4_(?:GLOBAL|ARRAY)\\([^,]+,{a.instance:#010x}\\)", r["base"]) \
                    and re.fullmatch(r"0x[0-9a-fA-F]+", r["offset"]):
                off = int(r["offset"], 16)  # a member of the object the instance pointer global holds
            elif a.instance and r["base"] == "GLOBAL" and re.fullmatch(r"0x[0-9a-fA-F]+", r["offset"]):
                g = int(r["offset"], 16)
                if a.instance <= g < a.instance + 0x1000:
                    if g - a.instance < size:  # owner ruling 2026-12-09: only within the instance
                        off = g - a.instance
                    else:
                        outside[f"0x{g - a.instance:x}"].append(f"{r['ctype']} {r['rw']} {r['addr']}")
            if off is not None:
                # block-copy rule (owner answer 2026-12-10 (2)): an element of an inlined memcpy is a
                # multi-field access, recorded as rw `copy-r`/`copy-w` and never taken as a width
                rw = ("copy-" + r["rw"]) if "block copy" in r.get("note", "") else r["rw"]
                if "variable index" in r.get("note", ""):  # member[expr] (session 13)
                    rw = "var-" + rw
                if "array decay" in r.get("note", ""):  # owner answer 2026-12-10 (10.1): address use, no width
                    rw = "dec-" + rw
                fields[off].append(f"{r['ctype']} {rw} {r['addr']}")
    out["fields"] = {f"0x{o:x}": sorted(set(v)) for o, v in sorted(fields.items())}
    if outside:
        out["outside_instance"] = {k: sorted(set(v)) for k, v in sorted(outside.items())}
    OUTDIR.mkdir(parents=True, exist_ok=True)
    path = OUTDIR / f"{a.name}.json"
    out["sources"] = {"state": LABEL_NOW, "extents": LABEL_EXTENTS, "edges_names": LABEL_FROZEN}
    path.write_text(json.dumps(out, indent=1) + "\n")
    st = collections.Counter((v["state"] or "?") for v in out["methods"].values())
    print(f"{path.relative_to(ROOT)}: {len(methods)} methods ({dict(st)}), {len(slots)} slots, "
          f"{len(out.get('ctors', {}))} ctors, {len(fields)} field offsets")


if __name__ == "__main__":
    sys.exit(main())
