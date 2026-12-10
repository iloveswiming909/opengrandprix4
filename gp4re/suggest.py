"""Argument domains suggested from the call sites and the function's own checks (plan C8, phase 2).

`work show` prints them under the suggested spec; tools/nightly_probe.py runs `work probe` on the
suggested spec so a worker starts from domains the original already accepts. Three sources, each
an approximation stated as such in the packet:

* constants the callers pass: `push imm` (or a register loaded with a constant just before) for
  stack arguments, `mov reg, imm` / `xor reg, reg` / `lea reg, [abs]` before the call for register
  inputs;
* range checks on entry values: `cmp <arg>, imm` followed by a conditional jump, where <arg> is an
  input register not yet overwritten, a stack argument, or a register copied from one;
* pointer sizes: the largest `[<arg> + disp]` access (disp + access width), rounded up to 0x10.

Nothing here changes the ledger or a spec; the lead or worker decides.
"""
from __future__ import annotations

import json
import re
from dataclasses import dataclass, field

from capstone import CS_ARCH_X86, CS_MODE_32, Cs
from capstone import x86_const as X

_MD = Cs(CS_ARCH_X86, CS_MODE_32)
_MD.detail = True

GPRS = ("eax", "ecx", "edx", "ebx", "esi", "edi", "ebp")
UNSIGNED_J = {"ja", "jae", "jb", "jbe"}
SIGNED_J = {"jg", "jge", "jl", "jle"}
EQ_J = {"je", "jne"}
MAX_CALLERS = 40
PTR_DISP_MAX = 0x4000             # as work.suggest_spec caps register bases


@dataclass
class Arg:
    name: str                      # eax / arg0 ...
    consts: dict = field(default_factory=dict)    # value -> sites
    nonconst: int = 0
    checks: list = field(default_factory=list)    # (jcc, imm)
    ptr_max: int = 0               # largest disp + width seen through it as a base

    def domain(self, is_reg: bool, ptr_size: int = 0) -> str:
        """ptr_size: the pointer size to use when the value is a pointer. The nightly probe of
        2026-12-10 showed that sizing a random-filled buffer by its largest offset makes more cases
        fault (more random bytes end up used as pointers), so the spec keeps the sizes work show
        has always proposed and the largest offset is only reported."""
        base = "u32" if is_reg else "i32"
        if ptr_size:
            return f"ptr[{ptr_size:#x}]:bytes"
        vals = sorted(self.consts)
        imms = [imm for j, imm in self.checks]
        js = {j for j, _ in self.checks}
        if vals and not self.nonconst and len(vals) <= 8:
            return f"{base}{{={','.join(_num(v) for v in vals)}}}"
        if imms and js & (UNSIGNED_J | SIGNED_J):
            hi = max(imms) + 1
            if js & SIGNED_J and not js & UNSIGNED_J:
                lo = min(-1, min(imms) - 1)
                return f"i32[{lo}..{_num(hi)}]" if not is_reg else f"u32[0..{_num(hi)}]"
            return f"{base}[0..{_num(hi & 0xFFFFFFFF)}]"
        pool = sorted(set(vals) | {i & 0xFFFFFFFF for i in imms if js & EQ_J})
        if pool and len(pool) <= 8:
            return f"{base}{{{','.join(_num(v) for v in pool)}}}"     # drawn mostly from the set
        return base


def _num(v: int) -> str:
    v &= 0xFFFFFFFF
    return str(v) if v < 0x100 else f"{v:#x}"


def _insns(b, lo: int, hi: int):
    return list(_MD.disasm(b.read(lo, max(0, hi - lo)), lo))


def _call_target(i) -> int | None:
    if i.mnemonic == "call" and i.operands and i.operands[0].type == X.X86_OP_IMM:
        return i.operands[0].imm & 0xFFFFFFFF
    return None


def _writes(i, reg: str) -> bool:
    try:
        _, w = i.regs_access()
    except Exception:
        return False
    names = {i.reg_name(r) for r in w}
    return reg in names


def _const_of(i, reg: str) -> int | None:
    """The constant `i` loads into `reg`, if it is a constant load; None if not (or not a load)."""
    ops = i.operands
    if len(ops) == 2 and ops[0].type == X.X86_OP_REG and i.reg_name(ops[0].reg) == reg:
        if i.mnemonic == "mov" and ops[1].type == X.X86_OP_IMM:
            return ops[1].imm & 0xFFFFFFFF
        if i.mnemonic in ("xor", "sub") and ops[1].type == X.X86_OP_REG and ops[1].reg == ops[0].reg:
            return 0
        if i.mnemonic == "lea" and ops[1].type == X.X86_OP_MEM and not ops[1].mem.base and not ops[1].mem.index:
            return ops[1].mem.disp & 0xFFFFFFFF
    return None


def _site_args(win: list, regs: list[str], n_stack: int, args: dict) -> None:
    """Constants at one call site. `win`: the caller's instructions before the call, nearest last."""
    for r in regs:
        val, seen = None, False
        for i in reversed(win):
            if _writes(i, r):
                val, seen = _const_of(i, r), True
                break
        a = args[r]
        if seen and val is not None:
            a.consts[val] = a.consts.get(val, 0) + 1
        else:
            a.nonconst += 1
    pushes = [i for i in reversed(win) if i.mnemonic == "push"][:n_stack]
    for k in range(n_stack):
        a = args[f"arg{k}"]
        if k >= len(pushes):
            a.nonconst += 1
            continue
        op = pushes[k].operands[0]
        if op.type == X.X86_OP_IMM:
            v = op.imm & 0xFFFFFFFF
            a.consts[v] = a.consts.get(v, 0) + 1
        elif op.type == X.X86_OP_REG:
            reg, val = pushes[k].reg_name(op.reg), None
            idx = win.index(pushes[k])
            for i in reversed(win[:idx]):
                if _writes(i, reg):
                    val = _const_of(i, reg)
                    break
            if val is None:
                a.nonconst += 1
            else:
                a.consts[val] = a.consts.get(val, 0) + 1
        else:
            a.nonconst += 1


def _body_uses(ins: list, regs: list[str], n_stack: int, args: dict) -> None:
    """Range checks and pointer extents of the entry values, in address order (an approximation
    across branches: an alias ends at the first write in address order)."""
    alias = {r: r for r in regs}                  # register -> the argument it holds
    esp_delta, ebp_frame = 0, False               # bytes pushed since entry; ebp = entry esp - 4
    pending = None                                # (arg, imm) of the last cmp, until the next jcc

    def stack_arg(mem) -> str | None:
        if mem.index:
            return None
        base = _MD.reg_name(mem.base) if mem.base else None
        if base == "esp":
            k = (mem.disp - esp_delta - 4)
        elif base == "ebp" and ebp_frame:
            k = mem.disp - 8
        else:
            return None
        return f"arg{k // 4}" if k >= 0 and k % 4 == 0 and k // 4 < n_stack else None

    for i in ins:
        mn, ops = i.mnemonic, i.operands
        if pending and mn.startswith("j") and mn != "jmp":
            args[pending[0]].checks.append((mn, pending[1]))
            pending = None
        elif not mn.startswith("j"):
            pending = None
        # memory accesses through an aliased base register
        for op in ops:
            if op.type == X.X86_OP_MEM and op.mem.base and not op.mem.index:
                base = i.reg_name(op.mem.base)
                if base in alias and mn != "lea" and 0 <= op.mem.disp < PTR_DISP_MAX:
                    # a larger displacement is a global table indexed by the value, not a pointer
                    a = args[alias[base]]
                    a.ptr_max = max(a.ptr_max, op.mem.disp + op.size)
        if mn == "cmp" and len(ops) == 2 and ops[1].type == X.X86_OP_IMM:
            if ops[0].type == X.X86_OP_REG and i.reg_name(ops[0].reg) in alias:
                pending = (alias[i.reg_name(ops[0].reg)], ops[1].imm)
            elif ops[0].type == X.X86_OP_MEM:
                sa = stack_arg(ops[0].mem)
                if sa:
                    pending = (sa, ops[1].imm)
        # stack and frame bookkeeping
        if mn == "push":
            esp_delta += 4
        elif mn == "pop":
            esp_delta -= 4
        elif mn in ("sub", "add") and ops and ops[0].type == X.X86_OP_REG and i.reg_name(ops[0].reg) == "esp" \
                and ops[1].type == X.X86_OP_IMM:
            esp_delta += ops[1].imm if mn == "sub" else -ops[1].imm
        if mn == "mov" and len(ops) == 2 and ops[0].type == X.X86_OP_REG and ops[1].type == X.X86_OP_REG \
                and i.reg_name(ops[0].reg) == "ebp" and i.reg_name(ops[1].reg) == "esp":
            ebp_frame = True
            alias.pop("ebp", None)
            continue
        # aliases: a copy of an argument, else the destination stops holding one
        if mn == "mov" and len(ops) == 2 and ops[0].type == X.X86_OP_REG:
            dst = i.reg_name(ops[0].reg)
            src = None
            if ops[1].type == X.X86_OP_REG and i.reg_name(ops[1].reg) in alias:
                src = alias[i.reg_name(ops[1].reg)]
            elif ops[1].type == X.X86_OP_MEM:
                src = stack_arg(ops[1].mem)
            if src:
                alias[dst] = src
                continue
        try:
            _, w = i.regs_access()
        except Exception:
            w = []
        for r in w:
            alias.pop(i.reg_name(r), None)
        if mn in ("ret", "retn"):
            break


def suggest(con, b, addr: int) -> dict:
    """{"spec": a parseable spec string, "args": {name: {...evidence}}, "sites": n} or {} when the
    function has nothing to suggest from."""
    f = con.execute("SELECT * FROM functions WHERE addr=?", (addr,)).fetchone()
    if not f:
        return {}
    style = f["style"]
    regs = [r for r in (f["regs_in"] or "").split(",") if r in GPRS]
    if style == "asm-like":
        conv, n_stack = "regs", 0
    else:
        n_stack = f["args_est"] or ((f["ret_pop"] or 0) // 4)
        conv = {"thiscall": "thiscall", "fastcall": "fastcall"}.get(style) or \
            ("stdcall" if (f["ret_pop"] or 0) > 0 else "cdecl")
        if conv == "thiscall":
            if f["ret_pop"]:
                n_stack = f["ret_pop"] // 4
            regs = ["ecx"]
        else:
            regs = []
    args = {r: Arg(r) for r in regs}
    args.update({f"arg{k}": Arg(f"arg{k}") for k in range(n_stack)})
    sites = 0
    ext = {}
    for c in [r[0] for r in con.execute("SELECT src FROM edges WHERE dst=? AND kind='call' LIMIT ?", (addr, MAX_CALLERS))]:
        row = con.execute("SELECT end_addr FROM functions WHERE addr=?", (c,)).fetchone()
        if not row:
            continue
        ins = ext.get(c) or _insns(b, c, row[0])
        for k, i in enumerate(ins):
            if _call_target(i) == addr:
                lo = k
                while lo > 0 and k - lo < 16 and ins[lo - 1].mnemonic not in ("call", "ret", "jmp"):
                    lo -= 1
                _site_args(ins[lo:k], regs, n_stack, args)
                sites += 1
    _body_uses(_insns(b, addr, f["end_addr"]), regs, n_stack, args)
    bases = json.loads(f["reg_bases"] or "{}")
    doms = []
    for r in regs:
        if conv == "thiscall":
            size = 0x100                                   # `this`: always a pointer
        elif r in bases:
            size = min(max(bases[r], 0x40), 0x4000)        # the analyser's base, as work.suggest_spec
        else:
            size = 0x100 if args[r].ptr_max else 0
        doms.append((r, args[r].domain(True, size)))
    for k in range(n_stack):
        a = args[f"arg{k}"]
        doms.append((f"arg{k}", a.domain(False, 0x100 if a.ptr_max else 0)))
    if conv == "regs":
        spec = f"regs({', '.join(f'{r}:{d}' for r, d in doms)}) -> (eax, cf, pf, af, zf, sf, of)"
    else:
        spec = f"{conv}({', '.join(d for _, d in doms)}) -> i32"
    try:
        from .spec import parse
        parse(spec)
    except Exception as e:                      # never suggest what the parser refuses
        return {"spec": "", "error": f"{spec}: {e}", "sites": sites}
    ev = {a.name: {"consts": {_num(v): n for v, n in sorted(a.consts.items())}, "nonconst": a.nonconst,
                   "checks": [f"cmp {_num(imm)} / {j}" for j, imm in a.checks][:6], "ptr_max": a.ptr_max}
          for a in args.values()}
    return {"spec": spec, "args": ev, "sites": sites}


def packet_lines(con, b, addr: int) -> list[str]:
    s = suggest(con, b, addr)
    if not s:
        return []
    out = ["--- suggested argument domains (from call sites and entry checks; a starting point, "
           "check it with work probe)"]
    if s.get("spec"):
        out.append(f"   spec: {s['spec']}")
    else:
        out.append(f"   none parseable ({s.get('error', '')[:160]})")
    out.append(f"   from {s['sites']} call site(s)")
    for name, e in (s.get("args") or {}).items():
        bits = []
        if e["consts"]:
            bits.append("constants " + ", ".join(f"{v} x{n}" for v, n in list(e["consts"].items())[:8])
                        + (f" (+{e['nonconst']} non-constant)" if e["nonconst"] else ""))
        if e["checks"]:
            bits.append("checks " + "; ".join(e["checks"]))
        if e["ptr_max"]:
            bits.append(f"used as a pointer up to +{e['ptr_max']:#x}")
        if bits:
            out.append(f"   {name}: " + " | ".join(bits))
    return out


def as_json(con, b, addr: int) -> str:
    return json.dumps(suggest(con, b, addr))
