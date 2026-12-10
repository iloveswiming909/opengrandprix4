"""List what each constructor of a vtable stores into its object (read-only: GP4.exe, the frozen ledger).

Session 21, owner answer 2026-12-10 (11.1): classes with no accepted method using their own fields get no header;
the README lists their vtable, size, constructors and the fields the constructors store, as notes for the desktop.

`this` is tracked linearly through each constructor: ecx at entry, plus every register copied from a register
that holds it; a register leaves the set when it is written otherwise, and eax/ecx/edx leave it at a call. A
constructor inlined in an owner (the vtable store's base register is not `this` there) is tracked from that
register at the vtable store until the register is written. Stores whose base is `this` are listed with offset,
width and source; calls with ecx = this (+k) are listed as base or member constructor calls. Branches are not
followed separately: a store on any path is listed once. It is a note, not evidence of a field's type.

usage: python tools/laptop_ctor_stores.py 0x005f0cc4 [0x... ...] [--md]
"""
from __future__ import annotations

import argparse
import csv
import pathlib
import sys

from capstone import x86

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import laptop_class_scan as cs  # noqa: E402

COV = ROOT / "docs/types/vtable-coverage.tsv"
VOLATILE = {"eax", "ecx", "edx"}
WIDTH = {1: "byte", 2: "word", 4: "dword", 8: "qword", 10: "tbyte"}


def reg_name(ins, op):
    return ins.reg_name(op.reg)


def full(r):
    """The 32-bit register a sub-register belongs to (al -> eax)."""
    m = {"al": "eax", "ah": "eax", "ax": "eax", "bl": "ebx", "bh": "ebx", "bx": "ebx", "cl": "ecx", "ch": "ecx",
         "cx": "ecx", "dl": "edx", "dh": "edx", "dx": "edx", "si": "esi", "di": "edi", "bp": "ebp"}
    return m.get(r, r)


def stores(s, f, vt):
    L = s.insns(f)
    # a real constructor: the vtable store's base is `this` (ecx or a copy of it); otherwise inlined
    this = {"ecx"}
    started = True
    vt_idx = None
    for k, ins in enumerate(L):
        if ins.mnemonic == "mov" and len(ins.operands) == 2 and ins.operands[1].type == x86.X86_OP_IMM \
                and ins.operands[1].imm == vt and ins.operands[0].type == x86.X86_OP_MEM:
            vt_idx = k
            break
    out, calls = [], []
    if vt_idx is None:
        return None, out, calls
    # decide real vs inlined: replay the tracking to the vtable store
    t = {"ecx"}
    for ins in L[:vt_idx]:
        t = step(ins, t)
    base = ins_base(L[vt_idx])
    inlined = base not in t
    if inlined:
        this, started = {base}, False
    val = {}  # register -> what it holds, when simple: "0", "const 0x..", "arg [esp+0x..]", "global [0x..]"
    # values are forgotten at every jump target (a join: `call ctor; jmp M; L: xor eax, eax; M: mov [esi+k], eax`
    # stores the new child or null, not 0)
    targets = {i.operands[0].imm for i in L if i.mnemonic.startswith("j") and i.operands
               and i.operands[0].type == x86.X86_OP_IMM}
    for k, ins in enumerate(L):
        if ins.address in targets:
            val.clear()
        track_values(ins, val)
        if inlined and not started:
            if k == vt_idx:
                started = True
            else:
                continue
        if not this:
            break
        for op_i, op in enumerate(ins.operands):
            if op.type == x86.X86_OP_MEM and op_i == 0 and ins.mnemonic in ("mov", "fstp", "fst", "fistp", "fist",
                                                                           "rep stosd", "stosd", "movsx", "and",
                                                                           "or", "inc", "dec", "add", "sub"):
                b = ins.reg_name(op.mem.base) if op.mem.base else None
                if b in this and not op.mem.index:
                    src = ins.op_str.split(", ", 1)[1] if ", " in ins.op_str else ""
                    if len(ins.operands) == 2 and ins.operands[1].type == x86.X86_OP_REG:
                        r = full(ins.reg_name(ins.operands[1].reg))
                        if r in val:
                            src = f"{src} ({val[r]})"
                    if ins.operands[-1].type == x86.X86_OP_IMM and len(ins.operands) == 2:
                        src = f"0x{ins.operands[1].imm & 0xffffffff:x}"
                    out.append((op.mem.disp, WIDTH.get(op.size, str(op.size)), ins.mnemonic, src, ins.address))
        if ins.mnemonic == "call":
            # ecx at the call: this (+k)?
            for j in range(k - 1, max(-1, k - 6), -1):
                p = L[j]
                if p.mnemonic in ("call", "ret", "jmp"):
                    break
                if p.op_str.startswith("ecx,") and p.mnemonic in ("mov", "lea"):
                    o = p.operands[1]
                    if p.mnemonic == "lea" and o.mem.base and ins.reg_name(o.mem.base) in this:
                        calls.append((o.mem.disp, ins.op_str, ins.address))
                    elif p.mnemonic == "mov" and o.type == x86.X86_OP_REG and reg_name(p, o) in this:
                        calls.append((0, ins.op_str, ins.address))
                    break
            else:
                if "ecx" in this and not (inlined and k == vt_idx):
                    pass
        this = step(ins, this)
        if ins.mnemonic in ("ret",) and not inlined:
            pass
    return inlined, out, calls


def track_values(ins, val):
    """Simple register values: zeroed by xor, loaded with a constant, an argument slot or a global. The esp
    offset of an argument is as written (pushes inside the function shift it); it is a hint only."""
    if ins.mnemonic == "call":
        for r in VOLATILE:
            val.pop(r, None)
        return
    if not ins.operands or ins.operands[0].type != x86.X86_OP_REG:
        return
    r = full(ins.reg_name(ins.operands[0].reg))
    if ins.mnemonic == "xor" and len(ins.operands) == 2 and ins.operands[1].type == x86.X86_OP_REG \
            and ins.operands[0].reg == ins.operands[1].reg:
        val[r] = "0"
    elif ins.mnemonic in ("mov", "movsx", "movzx") and len(ins.operands) == 2:
        o = ins.operands[1]
        if o.type == x86.X86_OP_IMM:
            val[r] = f"const 0x{o.imm & 0xffffffff:x}"
        elif o.type == x86.X86_OP_MEM and o.mem.base and ins.reg_name(o.mem.base) == "esp":
            val[r] = f"arg [esp+0x{o.mem.disp:x}]"
        elif o.type == x86.X86_OP_MEM and not o.mem.base and not o.mem.index:
            val[r] = f"global [0x{o.mem.disp & 0xffffffff:08x}]"
        elif o.type == x86.X86_OP_REG and full(ins.reg_name(o.reg)) in val:
            val[r] = val[full(ins.reg_name(o.reg))]
        else:
            val.pop(r, None)
    elif ins.mnemonic not in ("push", "cmp", "test"):
        val.pop(r, None)


def ins_base(ins):
    op = ins.operands[0]
    return ins.reg_name(op.mem.base) if op.mem.base else None


def step(ins, this):
    this = set(this)
    if ins.mnemonic == "call":
        return this - VOLATILE
    if not ins.operands:
        return this
    d = ins.operands[0]
    if d.type == x86.X86_OP_REG:
        r = full(ins.reg_name(d.reg))
        if ins.mnemonic == "mov" and len(ins.operands) == 2 and ins.operands[1].type == x86.X86_OP_REG \
                and full(ins.reg_name(ins.operands[1].reg)) in this:
            this.add(r)
        elif ins.mnemonic in ("push", "cmp", "test"):
            pass
        elif ins.mnemonic == "xchg" and len(ins.operands) == 2 and ins.operands[1].type == x86.X86_OP_REG:
            a, b = r, full(ins.reg_name(ins.operands[1].reg))
            ia, ib = a in this, b in this
            this.discard(a); this.discard(b)
            if ia:
                this.add(b)
            if ib:
                this.add(a)
        else:
            this.discard(r)
    if ins.mnemonic == "pop" and d.type == x86.X86_OP_REG:
        this.discard(full(ins.reg_name(d.reg)))
    return this


def sizes():
    out = {}
    with open(COV, newline="") as fh:
        for r in csv.DictReader(fh, delimiter="\t"):
            out[int(r["vtable"], 16)] = r["sizes"]
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("vtables", nargs="+", type=lambda x: int(x, 0))
    a = ap.parse_args()
    s = cs.Scan()
    sz = sizes()
    for vt in a.vtables:
        ctors = s.constructors(vt)
        print(f"== vtable 0x{vt:08x}  sizes {sz.get(vt, '?')}  slots {len(s.vtable_slots(vt))}")
        for f, v in sorted(ctors.items()):
            allocs = ", ".join(f"{x['caller']} {x['size']}" for x in v["allocs"]) or "-"
            inl, st, calls = stores(s, f, vt)
            print(f"  ctor 0x{f:08x} {s.state.get(f)} {'inlined' if inl else 'own'}  allocs: {allocs}")
            for off, w, mn, src, at in sorted(st, key=lambda x: (x[0], x[4])):
                print(f"    +0x{off:03x} {w:5} {mn} {src}  @0x{at:08x}")
            for off, tgt, at in calls:
                print(f"    call {tgt} on this+0x{off:x}  @0x{at:08x}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
