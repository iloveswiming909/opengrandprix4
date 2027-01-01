"""Structural faithfulness audit (verification tier T0.5, Burnout-style 'asmaudit').

Compares what the ORIGINAL function touches (callees, Win32 imports, globals,
strings) with what the compiled RECONSTRUCTION touches. Catches stubbed-out or
hallucinated bodies even when no input case exercises the difference.

Tiers: A = same shape, B = close, C = diverges (gate fails), T = trivial.
"""
from __future__ import annotations

import re

from .analyze import Analyzer, _MEM, _int, parse_mem, split_operands
from .binary import Binary
from .emu import Impl


# Immediates used as operands of these are numbers, never code references: only
# push/mov/lea-style uses (how gp4::call_regs passes an original's address) count.
_ARITH = {"add", "sub", "adc", "sbb", "cmp", "test", "imul", "mul", "idiv", "div", "and", "or", "xor",
          "shl", "shr", "sar", "rol", "ror"}


# `x -= ADDR` may be compiled as `add x, -ADDR` (MSVC 19.52 does this where the original has
# `sub x, ADDR`), and `x += ADDR` as `sub x, -ADDR`: the immediate is then the 32-bit negation
# of the address. Both sides of the audit count such an immediate as a reference to ADDR.
_NEG_IMM = ("add", "sub")


# Compiler-implied callees: helpers the compiler itself inserts from the frame layout, not calls the
# source writes. VC6's `__chkstk` (0x5dd520: push ecx; cmp eax,0x1000; probe pages; mov esp,ecx) is
# emitted for any frame over 4 KB; our compiler emits its own copy (or none), never a call to GP4's.
# Such an address is neither required from a reconstruction nor counted as extra. Only pure stack
# probes belong here: they touch no data beyond the guard pages of the stack being allocated.
COMPILER_IMPLIED = frozenset({0x5dd520})


def negated_address(gp4: Binary, mn: str, v: int | None) -> int | None:
    """The original-image data address whose 32-bit negation is the immediate `v` of an add/sub,
    or None. Only addresses the audit would count as globals qualify: in the image, past the
    headers, outside .text (a negated code address is not a reference shape compilers produce)."""
    if mn not in _NEG_IMM or v is None:
        return None
    n = (-v) & 0xFFFFFFFF
    if n == (v & 0xFFFFFFFF) or not gp4.in_image(n) or n <= gp4.base + 0x1000:
        return None
    text = gp4.section(".text")
    if text is not None and text.contains(n):
        return None
    return n


def _imm_operand(ops: list[str]) -> int | None:
    """The immediate of a two-operand instruction (`add dword ptr [esi + 0x1c], 0xff76bdc4`)."""
    if len(ops) != 2 or _MEM.search(ops[1]):
        return None
    return _int(ops[1])


def recon_facts(dll: Binary, gp4: Binary, rec: Impl, registry: list[Impl], starts: set[int] | None = None) -> dict:
    by_impl = {r.impl: r.addr for r in registry}
    a = Analyzer(dll, log=lambda *x: None)
    a.starts = set(by_impl)
    gp4_text = gp4.section(".text")
    callees, imports, globals_, strings, seen = set(), set(), set(), set(), set()
    x87 = n_cond = 0
    todo = [rec.impl]
    while todo:
        s = todo.pop()
        if s in seen:
            continue
        seen.add(s)
        f = a.explore(s)
        for c in f.calls | f.tails:
            if c in by_impl and c != rec.impl:
                callees.add(by_impl[c])
            elif gp4_text.contains(c):
                callees.add(c)          # direct calls/tails to fixed original addresses
            elif dll.in_image(c):
                todo.append(c)          # private helper inside the DLL: audit it too
        for ins in f.insns.values():
            x87 += ins.mn.startswith("f")
            n_cond += ins.mn.startswith("j") and ins.mn != "jmp"
            prev_imm = None
            ops = split_operands(ins.ops)
            neg = negated_address(gp4, ins.mn, _imm_operand(ops))
            if neg is not None:
                globals_.add(neg)
            for o in ops:
                m = _MEM.search(o)
                vals = []
                if m:
                    base, index, _, disp = parse_mem(m.group(1))
                    if disp in gp4.imports and base is None and index is None:
                        imports.add(gp4.imports[disp])
                        continue
                    if gp4_text.contains(disp):
                        continue    # a memory operand into .text reads constant rows embedded in code, not a call
                    vals.append(disp)
                else:
                    v = _int(o)
                    if v is not None:
                        if ins.mn in _ARITH and gp4_text.contains(v):
                            continue    # a number that happens to fall in .text (e.g. 6000000), not a code address
                        vals.append(v)
                for v in vals:
                    if v in gp4.imports:        # the slot's address (`mov edi, 0x5f02a8; call [edi]`)
                        imports.add(gp4.imports[v])
                    elif gp4_text.contains(v):
                        # an immediate/displacement into .text is a code reference (call_regs target)
                        # only when it is a known function start; other values are plain numbers
                        if starts is None or v in starts:
                            callees.add(v)
                    elif gp4.in_image(v) and v > gp4.base + 0x1000:
                        globals_.add(v)
                    elif dll.in_image(v) and (txt := dll.cstring(v)):
                        strings.add(txt)
    return {"callees": callees, "imports": imports, "globals": globals_, "strings": strings,
            "x87": x87, "n_cond": n_cond}


def original_code_refs(gp4: Binary, addr: int, starts: set[int]) -> set[int]:
    """Known function starts the ORIGINAL names as plain operands (`mov esi, 0x549dcc`, `push offset`):
    a reconstruction must reference them too (often as a gp4::call_regs target or an argument), so the
    reconstruction side's operand references to them are not extra callees."""
    a = Analyzer(gp4, log=lambda *x: None)
    a.starts = set(starts) - {addr}
    text = gp4.section(".text")
    refs = set()
    for ins in a.explore(addr).insns.values():
        if ins.mn == "call" or ins.mn.startswith("j") or ins.mn in _ARITH:
            continue
        for o in split_operands(ins.ops):
            v = _int(o) if not _MEM.search(o) else None
            if v is not None and v != addr and text.contains(v) and v in starts:
                refs.add(v)
    return refs


def original_register_imports(gp4: Binary, addr: int, starts: set[int]) -> tuple[set[str], set[str]]:
    """Imports the ORIGINAL calls through a register (`mov esi, [iat]` once at entry, `call esi` in
    later blocks). The analysis forgets IAT loads at each block boundary, so func_imports misses them:
    a register called (`call reg` / `jmp reg`) anywhere in the function carries every IAT slot the
    function loads into that register. Returns them and every import loaded at all: one that is only passed
    on (`mov eax, [iat]; push eax`, 0x004d1690) is no call the reconstruction could add."""
    from .analyze import REG32
    a = Analyzer(gp4, log=lambda *x: None)
    a.starts = set(starts) - {addr}
    loads: dict[str, set[str]] = {}
    called: set[str] = set()
    for ins in a.explore(addr).insns.values():
        ops = split_operands(ins.ops)
        if ins.mn in ("call", "jmp") and len(ops) == 1 and ops[0].strip() in REG32:
            called.add(REG32[ops[0].strip()])
        elif ins.mn == "mov" and len(ops) == 2 and ops[0] in REG32 and (m := _MEM.search(ops[1])):
            base, index, _, disp = parse_mem(m.group(1))
            if base is None and index is None and disp in gp4.imports:
                loads.setdefault(REG32[ops[0]], set()).add(gp4.imports[disp])
    return set().union(*(loads.get(r, set()) for r in called)), set().union(*loads.values())


_SUBREG = {r: full for full, subs in {
    "eax": ("ax", "al", "ah"), "ebx": ("bx", "bl", "bh"), "ecx": ("cx", "cl", "ch"), "edx": ("dx", "dl", "dh"),
    "esi": ("si",), "edi": ("di",), "ebp": ("bp",), "esp": ("sp",)}.items() for r in subs + (full,)}
# first operand only read, never written
_NO_WRITE = {"cmp", "test", "push", "bt"}


def original_base_refs(gp4: Binary, addr: int, starts: set[int]) -> dict[int, set[int]]:
    """Addresses the ORIGINAL reaches as `mov reg, IMM` and then `[reg + disp]` (a global table walked
    through a base register: `mov ebx, 0x6380d8` ... `add [ebx + 0x8c4], eax`). The analysis records
    only IMM; a compiler that folds the base into each access (MSVC 19.52 emits `[0x63899c]`) shows
    IMM + disp on the reconstruction side, which is the same object, not an extra global.
    Returns {IMM: {IMM + disp, ...}}.

    Instructions are walked in address order; a base lasts until its register (or a part of it) is
    written, and eax/ecx/edx do not survive a call."""
    a = Analyzer(gp4, log=lambda *x: None)
    a.starts = set(starts) - {addr}
    text = gp4.section(".text")

    def data(v: int) -> bool:
        return gp4.in_image(v) and v > gp4.base + 0x1000 and not text.contains(v)
    bases: dict[str, int] = {}
    refs: dict[int, set[int]] = {}
    for _, ins in sorted(a.explore(addr).insns.items()):
        ops = split_operands(ins.ops)
        for o in ops:
            m = _MEM.search(o)
            if m:
                base, index, _, disp = parse_mem(m.group(1))
                if base in bases and index is None and data(bases[base] + disp):
                    refs.setdefault(bases[base], set()).add(bases[base] + disp)
        if ins.mn == "call":
            for r in ("eax", "ecx", "edx"):
                bases.pop(r, None)
            continue
        dst = _SUBREG.get(ops[0]) if ops and not _MEM.search(ops[0]) else None
        if dst is None or ins.mn in _NO_WRITE:
            continue
        v = _int(ops[1]) if ins.mn == "mov" and len(ops) == 2 and ops[0] == dst else None
        if v is not None and data(v):
            bases[dst] = v
        else:
            bases.pop(dst, None)
            if ins.mn == "xchg" and len(ops) == 2 and ops[1] in _SUBREG:
                bases.pop(_SUBREG[ops[1]], None)
    return refs


def original_negated_refs(gp4: Binary, addr: int, starts: set[int]) -> set[int]:
    """Data addresses the ORIGINAL references through a negated add/sub immediate (see
    negated_address). The analysis records only plain addresses, so the audit adds these to the
    original's globals: the same rule then holds on both sides."""
    a = Analyzer(gp4, log=lambda *x: None)
    a.starts = set(starts) - {addr}
    refs = set()
    for ins in a.explore(addr).insns.values():
        n = negated_address(gp4, ins.mn, _imm_operand(split_operands(ins.ops)))
        if n is not None:
            refs.add(n)
    return refs


def _exempt(addr: int, key: str) -> set[int]:
    """specs/shape_exempt.json, lead-proven and with evidence per entry:
    'globals' - reads only for flags every path then overwrites (both branches identical);
    'callees' - calls only on paths that can never run (the blocks are listed in
    specs/coverage_exempt.json). A compiler legitimately deletes both."""
    import json
    from pathlib import Path
    path = Path(__file__).resolve().parent.parent / "specs" / "shape_exempt.json"
    try:
        entry = json.loads(path.read_text()).get(f"{addr:#010x}")
    except (OSError, ValueError):
        return set()
    if not entry or not entry.get("evidence"):
        return set()
    return {int(g, 16) for g in entry.get(key, [])}


def _dead_reads(addr: int) -> set[int]:
    return _exempt(addr, "globals")


def audit(con, gp4: Binary, dll: Binary, rec: Impl, registry: list[Impl]) -> dict:
    addr = rec.addr
    f = con.execute("SELECT * FROM functions WHERE addr=?", (addr,)).fetchone()
    if not f:
        return {"gate": "shape", "status": "fail", "reason": f"{addr:#x} is not a known function start"}
    o_callees = {r[0] for r in con.execute("SELECT dst FROM edges WHERE src=?", (addr,))}
    o_callees -= _exempt(addr, "callees")   # lead-proven calls on dead paths (specs/shape_exempt.json)
    o_callees -= COMPILER_IMPLIED            # stack probes the compiler inserts for big frames
    o_imports = {r[0] for r in con.execute("SELECT import FROM func_imports WHERE addr=?", (addr,))}
    starts = {row[0] for row in con.execute("SELECT addr FROM functions WHERE kind!='data'")}
    o_loaded = set()
    if gp4 is not None:   # imports called through a register loaded in another block
        by_register, o_loaded = original_register_imports(gp4, addr, starts)
        o_imports |= by_register
    o_globals = {r[0] for r in con.execute("SELECT gaddr FROM func_globals WHERE addr=?", (addr,))}
    if gp4 is not None:
        o_globals |= original_negated_refs(gp4, addr, starts)
    o_globals -= _dead_reads(addr)   # lead-proven reads whose value can never matter (specs/shape_exempt.json)
    o_strings = {r[0]: r[1] for r in con.execute(
        "SELECT g.gaddr, s.text FROM func_globals g JOIN strings s ON s.gaddr=g.gaddr WHERE g.addr=?", (addr,))}
    # excluded data rows (strings, tables decoded as code) are data references, not callees (starts)
    r = recon_facts(dll, gp4, rec, registry, starts)
    r["callees"] -= COMPILER_IMPLIED
    # a string global is satisfied either by referencing GP4's copy or an identical literal
    o_globals_nostr = {g for g in o_globals if g not in o_strings or o_strings[g] not in r["strings"]}
    missing_callees = sorted(o_callees - r["callees"])
    o_refs = original_code_refs(gp4, addr, starts) if gp4 is not None else set()
    extra_callees = sorted(r["callees"] - o_callees - o_refs)
    missing_imports = sorted(o_imports - r["imports"])
    extra_imports = sorted(r["imports"] - o_imports - o_loaded)
    # compilers fold "base + field offset" differently: an address within FOLD bytes
    # above the other side's address counts as the same object
    FOLD = 0x800

    def near(x, ys):
        return any(0 <= x - y < FOLD or 0 <= y - x < FOLD for y in ys)
    # base-register accesses the original makes (`mov ebx, IMM` ... `[ebx + disp]`) count as its
    # references when the reconstruction names IMM + disp directly: such a global is not extra, and the
    # base IMM is matched by any of them. They never count against a reconstruction that keeps the base.
    based = original_base_refs(gp4, addr, starts) if gp4 is not None else {}
    o_based = set().union(*based.values()) if based else set()
    o_unmatched = {g for g in o_globals_nostr
                   if not near(g, r["globals"]) and not any(d in r["globals"] for d in based.get(g, ()))}
    r_unmatched = {g for g in r["globals"] if not near(g, o_globals_nostr) and not near(g, o_based)}
    matched = len(o_globals_nostr) - len(o_unmatched)
    denom = matched + len(o_unmatched) + len(r_unmatched)
    jac = matched / denom if denom else 1.0
    if missing_callees or extra_callees or missing_imports or extra_imports:
        tier = "C"                 # every call target is part of the contract
    elif f["n_insn"] <= 3 and jac >= 0.9:
        tier = "T"
    elif jac >= 0.9:
        tier = "A"
    elif jac >= 0.6:
        tier = "B"
    else:
        tier = "C"
    return {
        "gate": "shape", "status": "fail" if tier == "C" else "pass", "tier": tier,
        "missing_callees": [hex(x) for x in missing_callees], "extra_callees": [hex(x) for x in extra_callees],
        "missing_imports": missing_imports, "extra_imports": extra_imports,
        "globals_jaccard": round(jac, 3),
        "missing_globals": [hex(x) for x in sorted(o_unmatched)][:20],
        "extra_globals": [hex(x) for x in sorted(r_unmatched)][:20],
        "x87": {"original": f["x87"], "reconstruction": r["x87"]},
        "branches": {"original": f["n_cond"], "reconstruction": r["n_cond"]},
        "outputs": _outputs(rec),
    }


def _outputs(rec: Impl) -> dict:
    """Caller liveness (C6): what callers read after the call, and so what the emu gate compares and
    the hook restores for this spec (informational in the shape result; the emu gate enforces it)."""
    from . import liveness as L
    from .spec import parse
    o = L.outputs(rec.addr)
    out = {"callers": "unknown" if o.unknown else "direct", "read_after_call": L.names(o.direct)}
    try:
        sp = parse(rec.spec)
    except Exception:
        return out
    c = L.compared(sp.conv, sp.ret, o)
    out["compared"] = [r if b == 0xFFFFFFFF else f"{r}&{b:#x}" for r, b in c.regs.items()] + sorted(c.flags)
    if c.restore:
        out["hook_restores"] = sorted(c.restore)
    return out
