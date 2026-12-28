"""Caller liveness (plan C6): which registers and flags some caller reads after a function returns.

The emulator gate used to compare a fixed set per convention: every GPR and flag for ``regs``
routines, only the return value and ebx/esi/edi/ebp for compiled conventions. Both are wrong in a
way that matters: hand-written callers read ecx/edx that a C reconstruction may clobber
(``0x0044d8b8`` reuses ecx across two calls to ``0x44d290``), and ``regs`` routines were failed on
stack-address-dependent PF/AF/ecx that no caller ever reads. This module computes, once for the
whole image, the set each function's callers can observe, and the gate, the shape report and the
hook all use it.

**Per call site** (a direct ``call f`` or a tail ``jmp f`` in a decoded function ``g``) the caller is
walked forward from the return address, per path, tracking what the path has fully overwritten
(``W``). Two sets come out:

* ``A``: registers/flags read before being overwritten (the caller consumes f's value);
* ``B``: registers/flags that reach one of g's ``ret`` unwritten (f's value passes to g's callers).

so the site sees ``A | (B & LiveOut(g))``, and ``LiveOut(f)`` is the union over its sites, solved to a
fixpoint over the call graph (tail jumps make f's return g's return: ``A = 0``, ``B = all``).

Inside the walk a direct ``call h`` reads ``LiveIn(h)`` (what h, or its callees, may read before
writing) and overwrites ``MustWrite(h)`` (what h writes on every path to its ``ret``), both computed
from h's own code; recursion uses the conservative value (reads all, writes nothing). A compiled
callee (outside the hand-written regions, style std/thiscall) reads only its register arguments
(ecx for thiscall) and the callee-saved registers it saves: VC6 passes nothing else in registers,
and its `push ecx` that reserves a local slot is not a use. Library code (the R4/R6 ranges or a
library-classified row anywhere) is a C ABI boundary instead: eax/ecx/edx and the flags are
clobbered, and ecx is read only for a thiscall. An indirect
``call`` through an import slot reads nothing (Win32 and DirectX entry points take no register
arguments); any other reads every GPR in hand-written code. In compiled code ``call [reg + disp]``
reads ecx (a thiscall through a vtable) and ``call reg`` nothing (VC6 caches an import's address in
a register; a call through a member pointer loads ecx just before). None overwrites anything. Switch tables are
followed through the ``jtables`` rows; any other indirect jump, an undecodable byte, a jump out of
the function to something that is not a start, or a path longer than the budget ends the walk with
every not-yet-written item counted as read (over-approximation is always the safe side: it can
only make the gate compare more).

An interface method (COM) is stdcall with `this` on the stack: `push R; mov V, [R]; call [V + disp]`
in compiled code reads no register (``com_calls``). `or r, -1` and `and r, 0` load a constant and read
nothing; `and edx, 0xff` after `mov dl, [x]` reads only the byte that was loaded.

**Dead arguments.** A cdecl callee owns its incoming argument slots. Where every caller is compiled code
that provably never reads them after the call (``dead_args``), the gate does not compare what is left in them.

**Unknown callers.** A function whose address appears anywhere in the image as a 32-bit value (a
vtable, a handler table, a pushed callback), that has no direct call or tail-jump site, whose
source is ``data-ptr``/``imm-ptr``/``entry``, or that a call site outside every decoded function
targets, has callers this analysis cannot see. It keeps the full set for its convention (see
``full_set``), and that full set is also what it passes on through its ``ret``.

Flags are tracked one by one (CF PF AF ZF SF OF) from capstone's per-instruction flag detail;
``pushfd``/``lahf`` read all of them. ``pushal`` is a save (no read) and ``popal`` a restore (no write). A partial register write (``mov cl, 1``) is not an overwrite;
any partial read is a read. ``xor r, r`` and ``sub r, r`` only write. ``push ecx`` that reserves a
stack slot the next instruction stores into (VC6) is not a read.

The result is cached in ``analysis/liveness.json`` under a key over GP4.exe, the function and jump
table rows and this module's source; ``gp4re liveness [--rebuild]`` rebuilds it.
"""
from __future__ import annotations

import hashlib
import json
import struct
from dataclasses import dataclass
from functools import lru_cache
from pathlib import Path

import capstone
from capstone import x86_const as X

REGS = ("eax", "ecx", "edx", "ebx", "esi", "edi", "ebp")
FLAGS = ("cf", "pf", "af", "zf", "sf", "of")
ITEMS = REGS + FLAGS
# Registers are tracked in three parts, like gp4re/retwidth.py: bits 0-7, 8-15 and 16-31
# (`mov dl, [x]; test dl, dl` reads only the byte it just wrote). Flags are one bit each.
PART_BITS = (0x000000FF, 0x0000FF00, 0xFFFF0000)
PART: dict[tuple[str, int], int] = {}
BIT: dict[str, int] = {}                 # name -> its whole mask (all three parts for a register)
_k = 0
for _r in REGS:
    for _p in range(3):
        PART[(_r, _p)] = 1 << _k
        _k += 1
    BIT[_r] = PART[(_r, 0)] | PART[(_r, 1)] | PART[(_r, 2)]
for _f in FLAGS:
    BIT[_f] = 1 << _k
    _k += 1
ALL_REGS = sum(BIT[r] for r in REGS)
ALL_FLAGS = sum(BIT[f] for f in FLAGS)
ALL = ALL_REGS | ALL_FLAGS
SCRATCH = BIT["eax"] | BIT["ecx"] | BIT["edx"]
CALLEE_SAVED = BIT["ebx"] | BIT["esi"] | BIT["edi"] | BIT["ebp"]

# Hand-written code (R1 asm core; R3 GP3-heritage C/asm): same ranges as gp4re/emu.py ASM_REGIONS
ASM_REGIONS = ((0x401000, 0x446160), (0x510000, 0x560000))
LIB_REGIONS = ((0x560000, 0x5A4000), (0x5DA800, 0x5F0000))
D3DX_LO = 0x55B000      # D3DX vector, matrix and texture helpers at the end of R3 (rows the ledger excludes as library)
LIB_KINDS = {"crt", "crt?", "lib?", "libpng", "libpng?", "zlib", "zlib?", "d3dx", "d3dx?"}
BUDGET = 12000          # (pc, written) states per walk
DEAD_ARGS_MAX = 0x100   # bytes of incoming arguments dead_args looks at
VERSION = 20
# Arguments of the Win32 imports the hand-written code calls (all stdcall: the import removes them). The same
# counts as gp4re/stubs.py where a model exists; an import that is not listed may consume every tracked slot.
IMPORT_ARGS = {
    "CloseHandle": 1, "CharLowerA": 1, "CharUpperA": 1, "CreateDirectoryA": 2, "CreateFileA": 7, "DebugBreak": 0,
    "DeleteFileA": 1, "FileTimeToDosDateTime": 3, "FindClose": 1, "FindFirstFileA": 2, "FindNextFileA": 2,
    "GetCurrentDirectoryA": 2, "GetDriveTypeA": 1, "GetFileAttributesA": 1, "GetFileSize": 2, "GetFileTime": 4,
    "GetKeyNameTextA": 3, "GetLastError": 0, "GetLocalTime": 1, "GetLogicalDrives": 0, "GetSystemInfo": 1,
    "GetVersionExA": 1, "GetVolumeInformationA": 8, "GlobalAlloc": 2, "GlobalFree": 1, "GlobalHandle": 1,
    "GlobalMemoryStatus": 1, "MapVirtualKeyA": 2, "MessageBoxExA": 5, "MoveFileA": 2,
    "QueryPerformanceCounter": 1, "ReadFile": 5, "SelectObject": 2, "SetCurrentDirectoryA": 1,
    "SetFilePointer": 4, "SetTextColor": 2, "Sleep": 1, "WriteFile": 5}

_FAMILY: dict[int, int] = {}             # capstone register id -> the parts it covers
for _name, _ids in (("eax", ("EAX", "AX", "AL", "AH")), ("ecx", ("ECX", "CX", "CL", "CH")),
                    ("edx", ("EDX", "DX", "DL", "DH")), ("ebx", ("EBX", "BX", "BL", "BH")),
                    ("esi", ("ESI", "SI")), ("edi", ("EDI", "DI")), ("ebp", ("EBP", "BP"))):
    p0, p1, p2 = PART[(_name, 0)], PART[(_name, 1)], PART[(_name, 2)]
    for _i, _m in zip(_ids, (p0 | p1 | p2, p0 | p1, p0, p1)):
        _FAMILY[getattr(X, f"X86_REG_{_i}")] = _m
_F_TEST = {f: getattr(X, f"X86_EFLAGS_TEST_{f.upper()}") for f in FLAGS}
_ANY_TEST = sum(v for k, v in vars(X).items() if k.startswith("X86_EFLAGS_TEST_"))
_F_WRITE = {f: sum(getattr(X, f"X86_EFLAGS_{k}_{f.upper()}", 0) for k in ("MODIFY", "RESET", "SET", "UNDEFINED"))
            for f in FLAGS}
_SHIFTS = {"shl", "sal", "shr", "sar", "rol", "ror", "rcl", "rcr", "shld", "shrd"}
# capstone 5.0.7 reports neither the flag write nor the register read of some encodings
# (`test r/m8, r8`, opcode 84): flags these instructions always overwrite, by mnemonic (undefined
# results count as overwritten: no caller can rely on them)
_ALWAYS_FLAGS = {**{m: ALL_FLAGS for m in ("add", "sub", "cmp", "neg", "adc", "sbb", "and", "or", "xor", "test",
                                           "xadd", "cmpxchg", "mul", "imul", "div", "idiv", "bsf", "bsr", "bt",
                                           "bts", "btr", "btc", "fcomi", "fcomip", "fucomi", "fucomip",
                                           "cmpsb", "cmpsw", "cmpsd", "scasb", "scasw", "scasd")},
                 "inc": ALL_FLAGS & ~BIT["cf"], "dec": ALL_FLAGS & ~BIT["cf"]}


def names(mask: int) -> list[str]:
    """Registers with any live part, then live flags."""
    return [n for n in ITEMS if mask & BIT[n]]


def value_mask(mask: int, reg: str) -> int:
    """The bits of a 32-bit register value that `mask` makes live."""
    return sum(PART_BITS[p] for p in range(3) if mask & PART[(reg, p)])


def mask_of(items) -> int:
    return sum(BIT[n] for n in items)


# pushal/popal on a walk path: the written mask `w` (ALL, bits 0-26) carries above bit 28 a stack
# of the register masks saved by this path's pushal (depth in bits 28-29, slot k at bit 32 + 32k).
# popal pops it: the registers again hold what they held at the pushal.
_DEPTH_SHIFT = 28
_DEPTH = 3 << _DEPTH_SHIFT
assert ALL < 1 << _DEPTH_SHIFT


def _pushal(w: int) -> int:
    d = (w & _DEPTH) >> _DEPTH_SHIFT
    if d == 3:                                   # deeper nesting: forget the oldest save
        w = (w & ((1 << 32) - 1)) | ((w >> 64) << 32)
        d = 2
    return (w & ~_DEPTH) | ((w & ALL_REGS) << (32 + 32 * d)) | (d + 1) << _DEPTH_SHIFT


def _popal(w: int, outside: int) -> int:
    """After popal: the saved registers back, or `outside` added when the pushal precedes the walk."""
    d = (w & _DEPTH) >> _DEPTH_SHIFT
    if not d:
        return w | outside
    slot = 32 + 32 * (d - 1)
    saved = (w >> slot) & ALL_REGS
    w &= ~(((1 << 32) - 1) << slot)
    return (w & ~ALL_REGS & ~_DEPTH) | saved | (d - 1) << _DEPTH_SHIFT


# push/pop of a GPR on a walk path: above the pushal stack (bit 160+) the written mask carries the
# pushed registers not yet popped. Entry: register index (3 bits), its parts written at the push
# (3 bits), its parts unwritten at the push (3 bits: read if the slot is ever consumed). Bit 155:
# this path pushed something (a later unmatched pop may then return a saved caller value).
_SP_SHIFT, _SP_DEPTH_SHIFT, _SP_CAP = 160, 156, 12
_SP_DEPTH = 0xF << _SP_DEPTH_SHIFT
_PUSHED = 1 << 155


def _parts(r: str, m: int) -> int:
    return sum(1 << p for p in range(3) if m & PART[(r, p)])


def _unparts(r: str, bits: int) -> int:
    return sum(PART[(r, p)] for p in range(3) if bits >> p & 1)


def _spush(w: int, r: str | None, reads: int | None = None) -> tuple[int, bool]:
    """Push r (None: an opaque slot, push imm / [mem] / sub esp): `reads` are the bits the push
    would read (default: r's unwritten parts)."""
    d = (w & _SP_DEPTH) >> _SP_DEPTH_SHIFT
    if d >= _SP_CAP:
        return w, False
    if r is None:
        e = 7
    else:
        pend = (BIT[r] if reads is None else reads) & BIT[r] & ~w
        e = REGS.index(r) | _parts(r, w) << 3 | _parts(r, pend) << 6
    return (w & ~_SP_DEPTH) | e << (_SP_SHIFT + 12 * d) | (d + 1) << _SP_DEPTH_SHIFT | _PUSHED, True


def _spop(w: int):
    """(w without the top entry, (reg, written bits, pending bits) or None)."""
    d = (w & _SP_DEPTH) >> _SP_DEPTH_SHIFT
    if not d:
        return w, None
    sh = _SP_SHIFT + 12 * (d - 1)
    e = (w >> sh) & 0xFFF
    w = (w & ~(0xFFF << sh) & ~_SP_DEPTH) | (d - 1) << _SP_DEPTH_SHIFT
    if e & 7 == 7:
        return w, (None, 0, 0)
    r = REGS[e & 7]
    return w, (r, _unparts(r, e >> 3 & 7), _unparts(r, e >> 6 & 7))


def _sdrop(w: int, k: int) -> tuple[int, int, bool]:
    """Remove the top k slots (consumed as arguments or discarded by add esp): (w, their pending
    reads, whether all k were tracked)."""
    pend = 0
    for _ in range(k):
        w, e = _spop(w)
        if e is None:
            return w, pend, False
        pend |= e[2]
    return w, pend, True


def _sflush(w: int) -> tuple[int, int]:
    """Every pushed slot may be consumed: (w with the stack emptied, the pending reads)."""
    pend = 0
    while w & _SP_DEPTH:
        w, e = _spop(w)
        pend |= e[2]
    return w, pend


def in_asm(va: int) -> bool:
    return any(lo <= va < hi for lo, hi in ASM_REGIONS)


def in_lib(va: int) -> bool:
    return any(lo <= va < hi for lo, hi in LIB_REGIONS)


@dataclass(frozen=True)
class Insn:
    size: int
    mn: str
    reads: int          # registers/flags read
    writes: int         # registers/flags fully overwritten
    target: int | None  # direct branch/call target
    kind: str           # "", "call", "icall", "jmp", "ijmp", "jcc", "ret", "stop"
    opreg: str = ""     # push/pop of a whole GPR: its name (the walk tracks saves, see _spush)
    esp_use: bool = False   # esp as an explicit operand or address (the pushed slots may be read)
    pop: int = 0        # ret N
    push_other: bool = False   # push imm / push [mem]: an opaque slot
    esp_adj: int = 0    # add esp, N (+N) / sub esp, N (-N)


class Program:
    """Decoded view of GP4.exe plus the ledger's function rows."""

    def __init__(self, read, starts: dict[int, tuple[int, str, str, str]], jtables: dict[int, list[int]],
                 image: tuple[int, bytes], iat: set[int] | None = None):
        self.read = read                      # read(va, n) -> bytes
        self.fn = starts                      # start -> (end, kind, style, source)
        self.starts = sorted(starts)
        self.jt = jtables                     # function -> switch targets
        self.jt_tables: dict[int, dict[int, list[int]]] = {}   # function -> table -> its targets (build() fills it)
        self.image_base, self.image = image
        self.iat = iat or set()                # import address table slots
        self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.md.detail = True
        self.lib_rows: frozenset = frozenset()       # library functions outside LIB_REGIONS (build() fills it)
        self.fragments: dict[int, int] = {}          # false start -> the function around it (build() fills it)
        self._popargs: dict[int, bool] = {}
        self._com: dict[int, set[int]] = {}
        self.ret_pop: dict[int, int] = {}            # callee -> bytes its ret pops (build() fills it)
        self.import_pop: dict[int, int] = {}         # import slot -> bytes the import pops (build() fills it)
        self._tables: dict[int, list[int] | None] = {}
        self._stand_li: dict[int, int] = {}          # pass 2: pass 1's values stand in for cut cycles
        self._stand_mw: dict[int, int] = {}
        self._table_spans: set[tuple[int, int]] = set()
        self._insn: dict[int, Insn | None] = {}
        self._mw: dict[int, int] = {}
        self._li: dict[int, int] = {}
        self._busy: set[int] = set()
        self.cycles = 0
        from collections import Counter
        self.exits: Counter = Counter()          # conservative walk exits, by reason

    # ---------------------------------------------------------------- decoding
    def owner(self, va: int) -> int | None:
        import bisect
        k = bisect.bisect_right(self.starts, va) - 1
        if k < 0:
            return None
        s = self.starts[k]
        return s if va < self.fn[s][0] else None

    def insn(self, va: int) -> Insn | None:
        if va in self._insn:
            return self._insn[va]
        i = next(self.md.disasm(self.read(va, 16), va), None)
        r = None if i is None else self._effects(i)
        self._insn[va] = r
        return r

    def _effects(self, i) -> Insn:
        mn, op = i.mnemonic, i.op_str
        try:
            rd, wr = i.regs_access()
        except capstone.CsError:
            return Insn(i.size, mn, ALL, 0, None, "stop")
        reads = 0
        for r in rd:
            reads |= _FAMILY.get(r, 0)
        writes = 0
        for r in wr:
            writes |= _FAMILY.get(r, 0)
        for o in i.operands:                         # operand registers are read (safe superset)
            if o.type == X.X86_OP_MEM:
                reads |= _FAMILY.get(o.mem.base, 0) | _FAMILY.get(o.mem.index, 0)
            elif o.type == X.X86_OP_REG and o.access & capstone.CS_AC_READ:
                reads |= _FAMILY.get(o.reg, 0)
        if mn in ("test", "cmp") and len(i.operands) == 2:
            for o in i.operands:
                if o.type == X.X86_OP_REG:
                    reads |= _FAMILY.get(o.reg, 0)
        fl = i.eflags
        base = mn.split()[-1] if mn.startswith("rep") else mn
        if base in _ALWAYS_FLAGS and not (mn.startswith("rep") and base not in ("cmpsb", "cmpsw", "cmpsd", "scasb",
                                                                                "scasw", "scasd")):
            if not mn.startswith("rep"):             # a rep with ecx = 0 writes nothing
                writes |= _ALWAYS_FLAGS[base]
        if X.X86_REG_EFLAGS in rd:
            t = sum(BIT[f] for f in FLAGS if fl & _F_TEST[f])
            reads |= t if (t or fl & _ANY_TEST) else ALL_FLAGS   # pushfd / lahf (no detail): every flag
        if X.X86_REG_EFLAGS in wr:
            w = sum(BIT[f] for f in FLAGS if fl & _F_WRITE[f])
            if mn in _SHIFTS and "cl" in op.split(",")[-1]:
                w = 0                                # count may be 0: flags kept
            writes |= w
        if mn in ("xor", "sub", "sbb") and len(i.operands) == 2 and i.operands[0].type == X.X86_OP_REG \
                and i.operands[1].type == X.X86_OP_REG and i.operands[0].reg == i.operands[1].reg:
            reads &= ~_FAMILY.get(i.operands[0].reg, 0)      # zero idiom; sbb r, r = -CF (reads only CF)
        if mn in ("or", "and") and len(i.operands) == 2 and i.operands[0].type == X.X86_OP_REG \
                and i.operands[1].type == X.X86_OP_IMM \
                and (i.operands[1].imm + 1 if mn == "or" else i.operands[1].imm) & ((1 << 8 * i.operands[0].size) - 1) == 0:
            reads &= ~_FAMILY.get(i.operands[0].reg, 0)      # or r, -1 / and r, 0: VC6's short constant load
        elif mn == "and" and len(i.operands) == 2 and i.operands[0].type == X.X86_OP_REG and i.operands[0].size == 4 \
                and i.operands[1].type == X.X86_OP_IMM:      # and edx, 0xff: the cleared parts are not read
            fam, imm = _FAMILY.get(i.operands[0].reg, 0), i.operands[1].imm & 0xFFFFFFFF
            for q in range(3):
                if not imm & PART_BITS[q]:
                    for r in REGS:
                        if fam == BIT[r]:
                            reads &= ~PART[(r, q)]
        if mn in ("pushal", "pushad"):
            reads &= ~ALL_REGS                       # a save for the matching popal, not a use: of
                                                     # 1,438 pushal routines none reads the frame
        if mn in ("popal", "popad"):
            writes &= ~ALL_REGS                      # the walk decides: see Program.walk
        opreg, esp_use, push_other, esp_adj = "", False, False, 0
        if mn in ("push", "pop") and len(i.operands) == 1 and i.operands[0].type == X.X86_OP_REG \
                and i.operands[0].size == 4 and op in REGS:
            opreg = op
        elif mn == "push" and len(i.operands) == 1 and i.operands[0].size == 4 and not (
                i.operands[0].type == X.X86_OP_MEM and X.X86_REG_ESP in (i.operands[0].mem.base,
                                                                        i.operands[0].mem.index)):
            push_other = True
        elif mn in ("add", "sub") and len(i.operands) == 2 and i.operands[0].type == X.X86_OP_REG \
                and i.operands[0].reg == X.X86_REG_ESP and i.operands[1].type == X.X86_OP_IMM \
                and i.operands[1].imm % 4 == 0 and 0 < i.operands[1].imm < 0x10000:
            esp_adj = i.operands[1].imm if mn == "add" else -i.operands[1].imm
        elif mn not in ("push", "pop", "call", "ret", "pushal", "pushad", "popal", "popad", "pushfd",
                        "popfd", "pushfw", "popfw"):
            for o in i.operands:
                if (o.type == X.X86_OP_REG and o.reg == X.X86_REG_ESP) or \
                        (o.type == X.X86_OP_MEM and X.X86_REG_ESP in (o.mem.base, o.mem.index)):
                    esp_use = True
        target, kind = None, ""
        imm = i.operands[0].imm if i.operands and i.operands[0].type == X.X86_OP_IMM else None
        if mn == "call":
            kind, target = ("call", imm) if imm is not None else ("icall", None)
            if imm is None and i.operands:
                o = i.operands[0]
                if o.type == X.X86_OP_REG:
                    kind = "icall_reg"
                elif o.type == X.X86_OP_MEM and o.mem.base == 0 and o.mem.index == 0 and o.mem.disp in self.iat:
                    kind, target = "icall_iat", o.mem.disp       # target: the import's slot
        elif mn == "jmp":
            kind, target = ("jmp", imm) if imm is not None else ("ijmp", None)
            if imm is None and i.operands and i.operands[0].type == X.X86_OP_MEM and not i.operands[0].mem.base \
                    and not i.operands[0].mem.index and i.operands[0].mem.disp in self.iat:
                kind, target = "ijmp_iat", i.operands[0].mem.disp    # import thunk: a tail call into Win32
        elif mn.startswith("j") or mn.startswith("loop"):
            kind, target = ("jcc", imm) if imm is not None else ("ijmp", None)
        elif mn in ("ret", "retf", "iret", "iretd"):
            kind = "ret"
        elif mn in ("hlt", "ud2", "int3") or mn.startswith("int"):
            kind = "stop"
        if mn == "push" and op in ("ecx", "eax", "edx") and self._slot_reserved(i.address + i.size, op):
            reads &= ~BIT[op]                        # VC6 slot reservation, filled by a later store
            opreg = ""
        pop = i.operands[0].imm if kind == "ret" and i.operands and i.operands[0].type == X.X86_OP_IMM else 0
        return Insn(i.size, mn, reads, writes, target, kind, opreg, esp_use, pop, push_other, esp_adj)

    def _stack(self, w: int, ins: Insn, inside) -> tuple[int, int]:
        """The pushed-slot stack across one instruction that is not a register push/pop: (w, the
        pending reads of slots it may consume). `inside(t)`: t is a branch target in the function."""
        k = ins.kind
        if not w & _SP_DEPTH and ins.esp_adj >= 0 and not ins.push_other:
            return w, 0
        if ins.push_other:
            w2, ok = _spush(w, None)
            return (w2, 0) if ok else _sflush(w)
        if ins.esp_adj > 0:                          # add esp, N: discards (after a cdecl call: its args)
            w, pend, _all = _sdrop(w, ins.esp_adj // 4)
            return w, pend
        if ins.esp_adj < 0:                          # sub esp, N: opaque local slots
            for _ in range(-ins.esp_adj // 4):
                w, ok = _spush(w, None)
                if not ok:
                    return _sflush(w)
            return w, 0
        if k in ("call", "icall_iat"):
            t, pops = ins.target, self.ret_pop if k == "call" else self.import_pop
            if k == "call" and t in self.fn and not self.compiled(t) and not self.pops_args(t):
                return w, 0                          # hand-written, plain ret: reads no stack slot
            if t in pops:
                n = pops[t] // 4                     # stdcall: consumes its args; cdecl: add esp later
                if not n:
                    return w, 0
                w, pend, ok = _sdrop(w, n)
                return w, pend
            return _sflush(w)
        if ins.esp_use or k in ("ret", "icall", "icall_reg", "icall_iat", "ijmp", "ijmp_iat") or \
                (k in ("jmp", "jcc") and not inside(ins.target)):
            return _sflush(w)
        return w, 0

    def icall_table(self, pc: int, fn: int) -> list[int] | None:
        """Targets of a bounded call table: `cmp r, N; ja/jae skip; ... add r, TABLE; call [r]` or
        `cmp r, N; ja skip; call [r*4 + TABLE]` (the 0x00531f9c dispatcher), or the same with the index
        bounded by a mask, `and r, 7; shl r, 2; add r, TABLE; call [r]` (0x0054fd4d). None: not resolved.
        Entries outside the image are never reached (the bound is one past the real handlers);
        an entry inside the image that is not a function start leaves the call unresolved."""
        if pc in self._tables:
            return self._tables[pc]
        self._tables[pc] = None
        i = next(self.md.disasm(self.read(pc, 16), pc), None)
        if i is None or not i.operands or i.operands[0].type != X.X86_OP_MEM:
            return None
        m = i.operands[0].mem
        prev, q = [], fn                             # straight-line decode of the function up to pc
        while q < pc:
            ins = self.insn(q)
            if ins is None:
                return None
            prev.append(q)
            q += ins.size
        if q != pc:
            return None
        back = [next(self.md.disasm(self.read(a, 16), a)) for a in prev[-8:]]
        table, reg = None, None
        if m.base and not m.index and m.disp == 0:
            reg = m.base
            for b in back:
                if b.mnemonic == "add" and len(b.operands) == 2 and b.operands[0].type == X.X86_OP_REG \
                        and b.operands[0].reg == reg and b.operands[1].type == X.X86_OP_IMM:
                    table = b.operands[1].imm & 0xFFFFFFFF
        elif not m.base and m.index and m.scale == 4 and m.disp:
            reg, table = m.index, m.disp & 0xFFFFFFFF
        if table is None:
            return None
        fam = _FAMILY.get(reg, 0)
        n = None
        for b, nxt in zip(back, back[1:]):
            if b.mnemonic == "cmp" and len(b.operands) == 2 and b.operands[0].type == X.X86_OP_REG \
                    and _FAMILY.get(b.operands[0].reg, 0) & fam and b.operands[1].type == X.X86_OP_IMM \
                    and nxt.mnemonic in ("ja", "jae"):
                n = b.operands[1].imm + (1 if nxt.mnemonic == "ja" else 0)
        if not n:
            n = self._masked_bound(back, reg, table)
        if not n or n > 1024:
            return None
        lo, img = self.image_base, self.image
        if not (lo <= table and table + 4 * n <= lo + len(img)):
            return None
        out = []
        for v in struct.unpack_from(f"<{n}I", img, table - lo):
            if v in self.fn:
                out.append(v)
            elif lo <= v < lo + len(img):
                return None
        self._tables[pc] = out
        self._table_spans.add((table, table + 4 * n))
        return out

    def _masked_bound(self, back: list, reg: int, table: int) -> int | None:
        """Entries reachable through `and r, 2^k - 1`, with only the scaling and the table's address between
        the mask and the call, in straight-line code."""
        for k in range(len(back) - 1, -1, -1):
            b, o = back[k], back[k].operands
            if b.mnemonic != "and":
                continue
            m = o[1].imm & 0xFFFFFFFF if o[0].type == X.X86_OP_REG and o[0].reg == reg \
                and o[1].type == X.X86_OP_IMM else 0
            if not m or m & (m + 1):
                return None
            scale = [(i.mnemonic, i.operands[1].imm) if len(i.operands) == 2 and i.operands[0].type == X.X86_OP_REG
                     and i.operands[0].reg == reg and i.operands[1].type == X.X86_OP_IMM else None
                     for i in back[k + 1:]]
            if [(a, v & 0xFFFFFFFF) for a, v in filter(None, scale)] != [("shl", 2), ("add", table)] or None in scale:
                return None
            return m + 1
        return None

    def _table_call(self, targets: list[int], w: int, asm: bool) -> tuple[int, int, int]:
        """(reads, must-writes, w after the stack rule) of a resolved table call."""
        rd, mw = 0, ALL
        for t in targets:
            rd |= self.live_in(t)
            mw &= self.must_write(t)
        if any(self.compiled(t) or self.pops_args(t) for t in targets):
            w, pend = _sflush(w)
            rd |= pend
        return rd, (mw if targets else 0), w

    def _slot_reserved(self, pc: int, reg: str) -> bool:
        """VC6 `push ecx` that only reserves a stack slot: within 8 instructions a store fills
        `dword ptr [esp]`, before anything else touches the stack, branches, calls or reads reg
        (`push ecx; fld ...; fmul ...; fstp dword ptr [esp]`)."""
        fam = {"eax": X.X86_REG_EAX, "ecx": X.X86_REG_ECX, "edx": X.X86_REG_EDX}[reg]
        for _ in range(8):
            n = next(self.md.disasm(self.read(pc, 16), pc), None)
            if n is None:
                return False
            if n.mnemonic in ("fstp", "fst", "fistp", "fist", "mov") and n.op_str.startswith("dword ptr [esp]"):
                return True
            if n.mnemonic.startswith(("j", "call", "ret", "push", "pop", "loop")) or "esp" in n.op_str:
                return False
            try:
                rd, _wr = n.regs_access()
            except capstone.CsError:
                return False
            if _FAMILY.get(fam, 0) & sum(_FAMILY.get(r, 0) for r in rd):
                return False
            pc += n.size
        return False

    def com_calls(self, fn: int) -> set[int]:
        """The `call [V + disp]` sites of compiled `fn` that call a COM method: the interface pointer R
        is the last argument pushed and V was loaded from [R] (`push eax; mov ecx, [eax]; call [ecx + 8]`,
        or the load first). A COM method is stdcall and takes `this` on the stack, so it reads no
        register. A C++ thiscall loads ecx with `this` instead, and a vtable loaded from [ecx] reads ecx by
        itself. The load, the push and the call must be in one run of code that no branch enters."""
        if fn in self._com:
            return self._com[fn]
        end, jumps, runs, todo, seen = self.fn[fn][0], set(), [], [fn], set()
        while todo:
            pc, run = todo.pop(), []
            while fn <= pc < end and pc not in seen:
                seen.add(pc)
                ins = self.insn(pc)
                if ins is None:
                    break
                run.append(pc)
                if ins.kind in ("jmp", "jcc") and fn <= ins.target < end:
                    jumps.add(ins.target)
                    todo.append(ins.target)
                elif ins.kind == "ijmp":
                    tg = self.switch_targets(fn, pc) or []
                    jumps.update(tg)
                    todo += tg
                if ins.kind in ("ret", "stop", "jmp", "ijmp", "ijmp_iat"):
                    break
                pc += ins.size
            runs.append(run)
        out = set()
        for run in runs:
            for k, pc in enumerate(run):
                if self.insn(pc).kind == "icall" and self._com_call(run[max(0, k - 12):k + 1], jumps):
                    out.add(pc)
        self._com[fn] = out
        return out

    def _com_call(self, run: list[int], jumps: set[int]) -> bool:
        """`run` ends at a `call [V + disp]`: does it match the COM pattern of com_calls?"""
        ops = [next(self.md.disasm(self.read(pc, 16), pc), None) for pc in run]
        m = ops[-1].operands[0].mem
        if not m.base or m.index:
            return False
        this = None                                  # R, once the vtable load or the push named it
        load = push = False
        for i in reversed(ops[:-1]):
            if run[ops.index(i) + 1] in jumps:
                return False                         # another path joins here
            mn, o = i.mnemonic, i.operands
            if not load and mn == "mov" and len(o) == 2 and o[0].type == X.X86_OP_REG and o[0].reg == m.base:
                if o[1].type != X.X86_OP_MEM or o[1].mem.disp or o[1].mem.index or not o[1].mem.base \
                        or this not in (None, o[1].mem.base):
                    return False
                this, load = o[1].mem.base, True
            elif not push and mn == "push":
                if o[0].type != X.X86_OP_REG or this not in (None, o[0].reg):
                    return False
                this, push = o[0].reg, True
            elif mn in ("call", "pop") or mn.startswith("j"):
                return False
            else:
                try:
                    _rd, wr = i.regs_access()
                except capstone.CsError:
                    return False
                fam = 0 if this is None else _FAMILY.get(this, 0)
                if sum(_FAMILY.get(r, 0) for r in set(wr)) & (fam | (0 if load else _FAMILY.get(m.base, 0))):
                    return False                     # R or V changes between its load, its push and the call
            if load and push:
                return True
        return False

    def dead_args(self, sites: list[tuple[int, int]]) -> int:
        """How many bytes above a cdecl callee's return esp no caller reads after the call (at most
        DEAD_ARGS_MAX): there lie the callee's own incoming arguments. The callee owns them, and VC6 reuses
        them as scratch differently from the reconstruction's compiler, so the gate need not compare what is
        left in them, but only where every caller is compiled code that provably drops or overwrites them."""
        n = DEAD_ARGS_MAX
        for caller, ret in sites:
            if ret < 0 or not self.compiled(caller):
                return 0
            n = min(n, self._first_stack_read(ret, caller))
            if not n:
                return 0
        return n if sites else 0

    def _first_stack_read(self, start: int, fn: int) -> int:
        """The lowest offset from esp at `start` (just after a call) that some path of compiled `fn` reads
        or takes the address of. esp is tracked as an interval: after an indirect call the callee may have
        popped any of the slots pushed since (an import pops what IMPORT_ARGS says). A dword slot that this path
        overwrote (`over`, one bit each) while esp was known exactly no longer holds the callee's leftovers, so
        reading it is no read of them; taking an address always is."""
        end, low, budget = self.fn[fn][0], DEAD_ARGS_MAX, BUDGET
        todo, seen = [(start, 0, 0, 0)], {}
        while todo:
            pc, lo, hi, over = todo.pop()
            while lo < DEAD_ARGS_MAX and not any(m & over == m for m in seen.get((pc, lo, hi), ())):
                seen.setdefault((pc, lo, hi), []).append(over)    # fewer overwritten slots cover more
                budget -= 1
                ins = self.insn(pc) if fn <= pc < end else None
                if budget < 0 or ins is None or lo < -0x1000:
                    return 0
                i = next(self.md.disasm(self.read(pc, 16), pc), None)
                mn, k, killed = ins.mn, ins.kind, 0
                for n, o in enumerate(i.operands):
                    if o.type == X.X86_OP_MEM and X.X86_REG_ESP in (o.mem.base, o.mem.index):
                        if mn in ("mov", "fstp", "fst") and n == 0 and o.size == 4 and o.mem.base == X.X86_REG_ESP \
                                and not o.mem.index:
                            wrote = lo + o.mem.disp
                            if lo == hi and 0 <= wrote < DEAD_ARGS_MAX and not wrote % 4:
                                killed |= 1 << (wrote // 4)
                            continue                 # a whole dword overwritten
                        at = lo + o.mem.disp
                        if lo == hi and at >= 0 and mn != "lea" and not o.mem.index and at + o.size <= DEAD_ARGS_MAX \
                                and all(over >> b & 1 for b in range(at // 4, (at + max(o.size, 1) - 1) // 4 + 1)):
                            continue                 # only slots this path overwrote
                        if hi + o.mem.disp >= 0:
                            low = min(low, max(0, lo + o.mem.disp))
                    elif o.type == X.X86_OP_REG and o.reg == X.X86_REG_ESP and not ins.esp_adj:
                        if mn == "mov" and n == 0:   # mov esp, ebp: the frame's end
                            lo = hi = DEAD_ARGS_MAX
                        elif hi >= 0:
                            low = min(low, max(0, lo))
                if not low:
                    return 0
                over |= killed
                if ins.esp_adj:
                    lo, hi = lo + ins.esp_adj, hi + ins.esp_adj
                elif mn == "push":
                    lo, hi = lo - i.operands[0].size, hi - i.operands[0].size
                    if lo == hi and 0 <= lo < DEAD_ARGS_MAX and not lo % 4 and i.operands[0].size == 4:
                        over |= 1 << (lo // 4)
                elif mn == "pop":
                    fresh = lo == hi and 0 <= lo < DEAD_ARGS_MAX and not lo % 4 and over >> (lo // 4) & 1
                    if (i.operands[0].type != X.X86_OP_REG or i.operands[0].size != 4) or (
                            hi >= 0 and not fresh and i.operands[0].reg != X.X86_REG_ECX):
                        low = min(low, max(0, lo))   # `pop ecx` is VC6's one-argument cleanup, not a read
                    lo, hi = lo + 4, hi + 4
                elif mn in ("leave", "ret", "retf"):
                    break
                elif mn.startswith(("pusha", "popa", "pushf", "popf")):
                    return 0
                elif k == "call" and ins.target in self.ret_pop:
                    lo, hi = lo + self.ret_pop[ins.target], hi + self.ret_pop[ins.target]
                elif k == "icall_iat" and ins.target in self.import_pop:
                    lo, hi = lo + self.import_pop[ins.target], hi + self.import_pop[ins.target]
                elif k in ("call", "icall", "icall_reg", "icall_iat"):
                    hi = max(hi, 0)
                if k in ("stop", "ijmp_iat") or (k == "jmp" and not fn <= ins.target < end):
                    break
                if k == "jmp":
                    pc = ins.target
                    continue
                if k == "jcc":
                    if fn <= ins.target < end:
                        todo.append((ins.target, lo, hi, over))
                    else:
                        return 0
                if k == "ijmp":
                    tg = self.switch_targets(fn, pc)
                    if not tg:
                        return 0
                    todo += [(t, lo, hi, over) for t in tg]
                    break
                pc += ins.size
        return low

    def resolve_pops(self, rows: dict[int, int | None]) -> None:
        """Fill ret_pop from the listing's `ret N` (None: no ret of its own, -1: rets that differ). A function
        that only leaves by a jump pops what its target pops, an import thunk what the import pops, one that
        runs on into the next start what that one pops; one with no way out never returns (0). What stays
        unknown has no entry: such a call may consume every tracked slot."""
        self.ret_pop = {a: n for a, n in rows.items() if n is not None and n >= 0}
        for _ in range(4):                           # chains of jumps
            new = {}
            for a, n in rows.items():
                if n is not None or a in self.ret_pop or a not in self.fn:
                    continue
                pc, end, outs, last = a, self.fn[a][0], set(), ""
                while pc < end:
                    ins = self.insn(pc)
                    if ins is None:
                        outs.add(None)
                        break
                    if ins.kind == "ijmp_iat":
                        outs.add(self.import_pop.get(ins.target))
                    elif ins.kind == "ijmp" and not self.switch_targets(a, pc):
                        outs.add(None)
                    elif ins.kind in ("jmp", "jcc") and not a <= ins.target < end:
                        outs.add(self.ret_pop.get(ins.target))
                    pc, last = pc + ins.size, ins.kind
                    if ins.kind in ("jmp", "ijmp", "ijmp_iat") and self.fn[a][1] != "game":
                        break                        # a thunk: padding follows
                if last not in ("jmp", "ijmp", "ijmp_iat", "stop", "ret"):
                    outs.add(self.ret_pop.get(end))
                if not outs:
                    new[a] = 0
                elif len(outs) == 1 and None not in outs:
                    new[a] = outs.pop()
            if not new:
                break
            self.ret_pop.update(new)

    def pops_args(self, t: int) -> bool:
        """t is compiled, or some `ret N` in its extent pops arguments: a call to it consumes stack
        slots the caller pushed."""
        if t not in self.fn or self.compiled(t):
            return True
        if t not in self._popargs:
            pc, end, found = t, self.fn[t][0], False
            while pc < end:
                ins = self.insn(pc)
                if ins is None:
                    found = True
                    break
                if ins.kind == "ret" and ins.pop:
                    found = True
                    break
                pc += ins.size
            self._popargs[t] = found
        return self._popargs[t]

    def compiled(self, f: int) -> bool:
        """VC6 output: outside the hand-written regions, or library/compiler code anywhere (the
        `eh vector constructor iterator` sits in R3)."""
        return not in_asm(f) or self.fn[f][1] not in ("game", "data") or f in self.lib_rows

    def c_library(self, f: int) -> bool:
        return f in self.fn and (self.fn[f][1] in LIB_KINDS or f in self.lib_rows or
                                 (in_lib(f) and self.fn[f][1] not in ("data", "compiler")))

    def switch_targets(self, fn: int, pc: int) -> list[int] | None:
        """Where the indirect jump at pc goes: the entries of the table it names (`jmp [reg*4 + table]`),
        or of all of fn's tables when that one is not known. Mixing the tables would carry a register one
        switch sets into the cases of another."""
        own = self.jt_tables.get(fn)
        if own:
            i = next(self.md.disasm(self.read(pc, 16), pc), None)
            m = i.operands[0].mem if i and i.operands and i.operands[0].type == X.X86_OP_MEM else None
            if m and not m.base and m.index and m.scale == 4 and m.disp & 0xFFFFFFFF in own:
                return own[m.disp & 0xFFFFFFFF]
        return self.jt.get(fn)

    # ---------------------------------------------------------------- per-function summaries
    def second_pass(self) -> None:
        """Pass 1 caches values computed where a recursion cycle was cut with the conservative
        stand-in (reads everything, writes nothing), and which ones depends on query order. Pass 2
        recomputes every value with pass 1's (already sound) values as the stand-ins."""
        self._stand_li = dict(self._li)
        self._stand_mw = {k: v for k, v in self._mw.items() if not isinstance(k, tuple)}
        self._li = {}
        self._mw = {k: v for k, v in self._mw.items() if isinstance(k, tuple)}   # keep preserved()
        self.cycles = 0
        self.exits.clear()

    def must_write(self, h: int) -> int:
        """What h overwrites on every path from its entry to a ret (0 if unknown)."""
        if h in self._mw:
            return self._mw[h]
        if self.c_library(h):
            r = SCRATCH | ALL_FLAGS
            self._mw[h] = r
            return r
        if h not in self.fn or h in self._busy:
            if h in self._busy:
                self.cycles += 1
                return self._stand_mw.get(h, 0)      # cut cycle: pass 1's value, or nothing
            return 0
        self._busy.add(h)
        end = self.fn[h][0]
        result, todo, seen, budget = ALL, [(h, 0)], set(), BUDGET
        while todo:
            pc, w = todo.pop()
            while True:
                if (pc, w) in seen:
                    break
                seen.add((pc, w))
                budget -= 1
                if pc == end and pc in self.fn and budget >= 0:
                    result &= w | self.must_write(pc)
                    break
                ins = self.insn(pc) if h <= pc < end else None
                if budget < 0 or ins is None:
                    result = 0
                    todo = []
                    break
                if ins.opreg and ins.mn == "push":
                    w2, ok = _spush(w, ins.opreg)
                    w = (w2 if ok else _sflush(w)[0]) | ins.writes
                    pc += ins.size
                    continue
                if ins.opreg and ins.mn == "pop":
                    q = ins.opreg
                    w, e = _spop(w)
                    if e is not None and e[0] == q:     # restore
                        w = (w & ~BIT[q]) | e[1]
                    elif e is not None:
                        w |= BIT[q]
                    # unmatched: writes nothing (conservative)
                    pc += ins.size
                    continue
                tbl = self.icall_table(pc, h) if ins.kind == "icall" else None
                if tbl is not None:
                    _rd, mw, w = self._table_call(tbl, w, False)
                    w |= ins.writes | mw
                    pc += ins.size
                    continue
                w, _pend = self._stack(w, ins, lambda t: h <= t < end)   # lost slots: later pops unmatched
                w |= ins.writes
                if ins.mn in ("pushal", "pushad"):
                    w = _pushal(w)
                elif ins.mn in ("popal", "popad"):  # an unmatched popal writes nothing (conservative)
                    w = _popal(w, 0)
                if ins.kind == "ret":
                    result &= w & ALL
                    break
                if ins.kind == "stop":
                    break
                if ins.kind == "call":
                    w |= self.must_write(ins.target) if ins.target in self.fn else 0
                elif ins.kind == "jmp" or ins.kind == "jcc":
                    t = ins.target
                    if not (h <= t < end):
                        result &= w | (self.must_write(t) if t in self.fn else 0)
                        if ins.kind == "jmp":
                            break
                    elif ins.kind == "jmp":
                        pc = t
                        continue
                    else:
                        todo.append((t, w))
                elif ins.kind == "ijmp_iat":         # the import's writes are not known
                    result &= w
                    break
                elif ins.kind == "ijmp":
                    tg = self.switch_targets(h, pc)
                    if not tg:
                        result &= w
                        break
                    todo += [(t, w) for t in tg]
                    break
                pc += ins.size
        self._busy.discard(h)
        self._mw[h] = result
        return result

    def live_in(self, h: int) -> int:
        """What h (or a callee) may read before writing it. A compiled function (outside the
        hand-written regions, style std/thiscall) reads at entry only its register arguments (ecx for
        thiscall) and the callee-saved registers it saves; its code is not walked, because VC6's
        `push ecx` that reserves a local slot would otherwise count as a read of ecx."""
        if h in self._li:
            return self._li[h]

        if self.c_library(h):
            r = CALLEE_SAVED | (BIT["ecx"] if self.fn[h][2] == "thiscall" else 0)
            self._li[h] = r
            return r
        if h in self.fn and self.compiled(h) and self.fn[h][2] in ("std", "thiscall"):
            r = CALLEE_SAVED | (BIT["ecx"] if self.fn[h][2] == "thiscall" else 0)
            self._li[h] = r
            return r
        if h not in self.fn or h in self._busy:
            if h in self._busy:
                self.cycles += 1
                return self._stand_li.get(h, ALL)    # cut cycle: pass 1's value, or everything
            return ALL
        self._busy.add(h)
        a, _b = self.walk(h, self.fn[h][0], h, entry=True)
        self._busy.discard(h)
        self._li[h] = a
        return a

    @staticmethod
    def _narrow_push(reads: int, w: int) -> int:
        """VC6 passes a narrow argument as `mov dx, [g]` / `mov cl, [x]` then `push edx`/`push ecx`:
        the callee reads only the low part it was given, the rest of the register is junk. In
        compiled code a pushed register whose low byte this path already wrote reads none of its
        still-unwritten parts."""
        for r in ("eax", "ecx", "edx", "ebx", "esi", "edi", "ebp"):
            if reads & BIT[r] and w & PART[(r, 0)]:
                reads &= ~(BIT[r] & ~w)
        return reads

    def walk(self, start: int, end: int, fn: int, entry: bool = False) -> tuple[int, int]:
        """(A, B) from `start` inside function `fn` [fn, end): read-before-write, and unwritten at a ret."""
        a = b = 0
        asm = not self.compiled(fn)
        todo, budget = [(start, 0)], BUDGET
        seen: dict[tuple[int, int], list[int]] = {}
        while todo:
            pc, w = todo.pop()
            while True:
                # a visit with the same pushes and no more written than now found every read this one can
                low, visits = w & ALL, seen.setdefault((pc, w & ~ALL), [])
                if any(not v & ~low for v in visits):
                    break
                visits.append(low)
                budget -= 1
                if pc == end and pc in self.fn and budget >= 0:   # falls into the next start: a tail call
                    a |= self.live_in(pc) & ~w
                    b |= ALL & ~(w | self.must_write(pc))
                    break
                ins = self.insn(pc) if fn <= pc < end else None
                if budget < 0 or ins is None:
                    self.exits["outside" if ins is None else "budget"] += 1
                    a |= ALL & ~w                   # unknown continuation: everything unwritten on this path;
                    b |= ALL & ~w                   # the other paths still count
                    break
                reads, writes, k = ins.reads, ins.writes, ins.kind
                if not asm and ins.mn == "push":
                    reads = self._narrow_push(reads, w)
                if ins.opreg and ins.mn == "push":
                    w2, ok = _spush(w, ins.opreg, reads)   # a save until its slot is consumed
                    if ok:
                        reads &= ~BIT[ins.opreg]
                        a |= reads & ~w
                        w = w2 | writes
                        pc += ins.size
                        continue
                    w, pend = _sflush(w)                # too deep: lose track, the push is a read
                    a |= pend
                elif ins.opreg and ins.mn == "pop":
                    q = ins.opreg
                    w, e = _spop(w)
                    if e is None:                       # pushed before the walk: overwritten, unless
                        if not w & _PUSHED:             # this path's own pushes were flushed
                            w |= BIT[q]
                    elif e[0] == q:                     # restore: q again holds what it held at the push
                        w = (w & ~BIT[q]) | e[1]
                    else:                               # moved into another register: a read
                        a |= e[2]
                        w |= BIT[q]
                    pc += ins.size
                    continue
                tbl = self.icall_table(pc, fn) if k == "icall" else None
                if tbl is not None:                  # a resolved call table: like a call to each entry
                    a |= reads & ~w
                    rd, mw, w = self._table_call(tbl, w, asm)
                    a |= rd & ~w
                    w |= writes | mw
                    pc += ins.size
                    continue
                w, pend = self._stack(w, ins, lambda t: fn <= t < end)
                a |= pend
                a |= reads & ~w
                w |= writes
                if ins.mn in ("pushal", "pushad"):
                    w = _pushal(w)
                elif ins.mn in ("popal", "popad"):  # a pushal before the walk: every register overwritten
                    w = _popal(w, ALL_REGS)
                if k == "ret":
                    b |= ALL & ~w
                    break
                if k == "stop":
                    break
                if k == "call":
                    t = ins.target
                    if t in self.fn:
                        a |= self.live_in(t) & ~w
                        w |= self.must_write(t)
                    elif fn <= t < end:              # call $+n inside the function (get-eip idiom)
                        pc = t
                        continue
                    else:
                        a |= (ALL_REGS if asm else BIT["ecx"]) & ~w
                elif k == "icall":                  # call [reg + disp]: a vtable or table slot
                    if asm or pc not in self.com_calls(fn):
                        a |= (ALL_REGS if asm else BIT["ecx"]) & ~w
                elif k == "icall_reg":              # VC6: an import cached in a register
                    a |= (ALL_REGS if asm else 0) & ~w
                elif k in ("jmp", "jcc"):
                    t = ins.target
                    if fn <= t < end:
                        if k == "jmp":
                            pc = t
                            continue
                        todo.append((t, w))
                    else:
                        if t in self.fn:             # tail call: t returns to fn's caller
                            a |= self.live_in(t) & ~w
                            b |= ALL & ~(w | self.must_write(t))
                        else:
                            self.exits["jump into a function"] += 1
                            a |= ALL & ~w
                            b |= ALL & ~w
                        if k == "jmp":
                            break
                elif k == "ijmp_iat":               # a Win32 import reads its stack args and saves
                    a |= CALLEE_SAVED & ~w          # the callee-saved registers; its writes: unknown
                    b |= ALL & ~w
                    break
                elif k == "ijmp":
                    tg = self.switch_targets(fn, pc)
                    if not tg:
                        self.exits["indirect jmp"] += 1
                        a |= ALL & ~w
                        b |= ALL & ~w
                        break
                    todo += [(t, w) for t in tg]
                    break
                pc += ins.size
        return a, b

    # ---------------------------------------------------------------- call sites
    def sites(self) -> tuple[dict[int, list[tuple[int, int]]], set[int]]:
        """target -> [(caller, return address or -1 for a tail jump)], plus targets of sites the
        decoded functions do not account for (rel32 call/jmp bytes outside every decoded path)."""
        out: dict[int, list[tuple[int, int]]] = {}
        decoded_sites: set[int] = set()
        for f, (end, kind, _style, _src) in self.fn.items():
            if kind == "data":
                continue
            todo, seen = [f], set()
            while todo:
                pc = todo.pop()
                while f <= pc < end and pc not in seen:
                    seen.add(pc)
                    ins = self.insn(pc)
                    if ins is None:
                        break
                    if ins.kind == "call" and ins.target in self.fn:
                        out.setdefault(ins.target, []).append((f, pc + ins.size))
                        decoded_sites.add(pc)
                    elif ins.kind == "icall":
                        for t in self.icall_table(pc, f) or ():
                            out.setdefault(t, []).append((f, pc + ins.size))
                    elif ins.kind in ("jmp", "jcc") and not (f <= ins.target < end):
                        if ins.target in self.fn:
                            out.setdefault(ins.target, []).append((f, -1))
                            decoded_sites.add(pc)
                        if ins.kind == "jmp":
                            break
                    elif ins.kind == "jmp":
                        pc = ins.target
                        continue
                    elif ins.kind == "jcc":
                        todo.append(ins.target)
                    elif ins.kind == "ijmp":
                        todo += self.switch_targets(f, pc) or []
                        break
                    elif ins.kind == "ijmp_iat":
                        break
                    if ins.kind in ("ret", "stop"):
                        break
                    pc += ins.size
        # a false start (a jump table's bytes read as code) repeats call sites of the function around it, which
        # knows how they are reached: keep that function's row where it has the same site
        for t, ss in out.items():
            have = set(ss)
            out[t] = [(f, r) for f, r in ss if (self.fragments.get(f), r) not in have or r < 0]
        stray: set[int] = set()
        base, img = self.image_base, self.image
        for op in (0xE8, 0xE9):
            k = img.find(op)
            while 0 <= k < len(img) - 4:
                va = base + k
                t = (va + 5 + struct.unpack_from("<i", img, k + 1)[0]) & 0xFFFFFFFF
                if t in self.fn and va not in decoded_sites and self.owner(va) is None and 0x401000 <= va < 0x5e0000:
                    stray.add(t)
                k = img.find(op, k + 1)
        return out, stray

    def data_refs(self) -> set[int]:
        """Function starts that appear anywhere in the image as a 32-bit value, other than inside a
        resolved call table (sites() calls first, so the tables are known)."""
        from collections import Counter
        starts = set(self.fn)
        img, hit = self.image, Counter()
        for k in range(4):
            n = (len(img) - k) // 4
            for v in struct.unpack_from(f"<{n}I", img, k):
                if v in starts:
                    hit[v] += 1
        lo = self.image_base
        for a, b in self._table_spans:
            for v in struct.unpack_from(f"<{(b - a) // 4}I", img, a - lo):
                if v in hit:
                    hit[v] -= 1
        return {v for v, c in hit.items() if c > 0}

    # ---------------------------------------------------------------- whole program
    def full_set(self, f: int) -> int:
        """What an unseen caller may read: everything for hand-written or register-convention code;
        for compiled code the C contract (the callee-saved registers; eax is whatever the spec declares
        as the return) plus the scratch registers the original provably keeps (today's hook
        preservation)."""
        _end, _kind, style, _src = self.fn[f]
        if not self.compiled(f) or style == "asm-like":
            return ALL
        return CALLEE_SAVED | self.preserved(f)

    def preserved(self, f: int) -> int:
        """eax/ecx/edx no path of f (or of a direct callee, recursively) writes."""
        from .preserve import preserved as _p
        key = ("p", f)
        if key in self._mw:
            return self._mw[key]
        if f not in self.fn or f in self._busy:
            return 0
        self._busy.add(f)
        keep = _p(self.read, f, self.fn[f][0],
                  callee=lambda t: {n for n in ("eax", "ecx", "edx") if self.preserved(t) & BIT[n]},
                  regs=("eax", "ecx", "edx"))
        self._busy.discard(f)
        r = mask_of(keep)
        self._mw[key] = r
        return r

    def solve(self) -> dict[int, dict]:
        sites, stray = self.sites()
        refs = self.data_refs()
        in_tables = {t for ts in self._tables.values() if ts for t in ts}
        # a start found through a data pointer is still unknown, unless its every data reference sits
        # in a resolved call table (whose call site is then its caller)
        unknown = {f for f, (_e, kind, _st, src) in self.fn.items() if kind != "data" and (
            f in refs or f in stray or src in ("imm-ptr", "entry") or not sites.get(f)
            or (src == "data-ptr" and f not in in_tables))}
        ab: dict[tuple[int, int], tuple[int, int]] = {}
        for t, ss in sites.items():
            for caller, ret in ss:
                if ret < 0:
                    ab[(caller, ret)] = (0, ALL)
                elif (caller, ret) not in ab:
                    ab[(caller, ret)] = self.walk(ret, self.fn[caller][0], caller)
        direct = {f: 0 for f in self.fn}
        out = {f: (self.full_set(f) if f in unknown else 0) for f in self.fn}
        changed = True
        while changed:
            changed = False
            for t, ss in sites.items():
                acc = 0
                for caller, ret in ss:
                    a, b = ab[(caller, ret)]
                    acc |= a | (b & out[caller])
                if acc & ~direct[t]:
                    direct[t] |= acc
                if (out[t] | acc) != out[t]:
                    out[t] |= acc
                    changed = True
        return {f: {"live": out[f], "direct": direct[f], "unknown": f in unknown,
                    "sites": len(sites.get(f, [])), "preserved": self.preserved(f),
                    "dead_args": 0 if f in unknown else self.dead_args(sites.get(f, []))}
                for f, (_e, kind, _s, _src) in self.fn.items() if kind != "data"}


# -------------------------------------------------------------------- cache and queries
def _key(con, exe: Path) -> str:
    h = hashlib.sha1(f"v{VERSION}".encode())
    h.update(Path(__file__).read_bytes())
    h.update(Path(__file__).with_name("preserve.py").read_bytes())
    h.update(hashlib.sha1(exe.read_bytes()).digest())
    fn = {}
    for row in con.execute("SELECT addr, end_addr, kind, style, source FROM functions ORDER BY addr"):
        h.update(repr(tuple(row)).encode())
        fn[row[0]] = (row[1], row[2], row[3] or "", row[4] or "")
    lib, frag = ledger_view(con, fn)
    h.update(repr((sorted(lib), sorted(frag.items()))).encode())
    for row in con.execute("SELECT addr, table_addr, n FROM jtables ORDER BY addr, table_addr"):
        h.update(repr(tuple(row)).encode())
    return h.hexdigest()[:16]


def fragments(fn: dict, excluded: set[int]) -> dict[int, int]:
    """{false start: function}: excluded rows nobody calls that lie inside a game function's extent. They
    come from data pointers and gaps in the listing: jump tables and the code after them."""
    out, cur, end = {}, None, 0
    for a in sorted(fn):
        if a in excluded:
            if cur is not None and a < end and fn[a][3] in ("data-ptr", "imm-ptr", "gap"):
                out[a] = cur
        elif fn[a][1] == "game" and a >= end:
            cur, end = a, fn[a][0]
    return out


def ledger_view(con, fn: dict) -> tuple[frozenset, dict[int, int]]:
    """(library rows outside LIB_REGIONS, fragments) from the ledger's exclusions."""
    excluded = {r[0] for r in con.execute("SELECT addr FROM ledger WHERE state='excluded'")}
    lib = frozenset(a for a in excluded & set(fn) if D3DX_LO <= a < 0x560000 and fn[a][1] in ("game", "compiler")
                    and fn[a][2] in ("std", "thiscall", "thunk"))
    return lib, fragments(fn, excluded)


def build(con=None) -> dict:
    from . import db as dbm
    from .paths import analysis_dir, find_exe
    from .verify import gp4_binary
    con = con or dbm.connect()
    gb = gp4_binary()
    fn = {r[0]: (r[1], r[2], r[3] or "", r[4] or "") for r in
          con.execute("SELECT addr, end_addr, kind, style, source FROM functions")}
    jt: dict[int, list[int]] = {}
    tables: dict[int, dict[int, list[int]]] = {}
    for f, table, n in con.execute("SELECT addr, table_addr, n FROM jtables"):
        try:
            tables.setdefault(f, {})[table] = list(struct.unpack("<%dI" % n, gb.read(table, 4 * n)))
            jt.setdefault(f, []).extend(tables[f][table])
        except Exception:
            pass
    lo = min(s.va for s in gb.sections)
    hi = max(s.end for s in gb.sections)
    image = bytearray(hi - lo)
    for s in gb.sections:
        try:
            image[s.va - lo: s.end - lo] = gb.read(s.va, s.end - s.va)
        except Exception:
            pass
    p = Program(gb.read, fn, jt, (lo, bytes(image)), set(gb.imports))
    p.import_pop = {slot: 4 * IMPORT_ARGS[n] for slot, name in gb.imports.items()
                    if (n := name.split("!", 1)[-1]) in IMPORT_ARGS}
    p.resolve_pops({a: rp for a, rp in con.execute("SELECT addr, ret_pop FROM functions")})
    p.lib_rows, p.fragments = ledger_view(con, fn)
    p.jt_tables = tables
    p.solve()
    p.second_pass()
    res = p.solve()
    data = {"key": _key(con, find_exe()), "version": VERSION, "cycles": p.cycles, "exits": dict(p.exits),
            "functions": {f"0x{a:08x}": v for a, v in sorted(res.items())}}
    out = analysis_dir() / "liveness.json"
    out.write_text(json.dumps(data, separators=(",", ":")))
    _load.cache_clear()
    return data


@lru_cache(maxsize=1)
def _load() -> dict:
    from .paths import analysis_dir
    f = analysis_dir() / "liveness.json"
    if not f.exists():
        return {}
    return json.loads(f.read_text()).get("functions", {})


def cache_key() -> str:
    from .paths import analysis_dir
    f = analysis_dir() / "liveness.json"
    return json.loads(f.read_text()).get("key", "") if f.exists() else ""


def ensure(con=None) -> None:
    """Rebuild the cache if GP4.exe, the function/jump-table rows or this module changed."""
    from . import db as dbm
    from .paths import find_exe
    con = con or dbm.connect()
    if cache_key() != _key(con, find_exe()):
        build(con)


@dataclass(frozen=True)
class Outputs:
    known: bool        # the cache has the function
    live: int          # what some caller (or, for unknown callers, the convention's full set) reads
    unknown: bool      # indirect/unknown callers
    preserved: int     # ecx/edx the original provably keeps
    direct: int = ALL  # what its direct call / tail-jump sites read (propagated through their rets)
    dead_args: int = 0  # bytes of its own incoming arguments that no caller reads after the call


_ENSURED = False


def outputs(addr: int) -> Outputs:
    global _ENSURED
    if not _ENSURED:
        _ENSURED = True
        try:
            ensure()
        except Exception:             # no ledger/exe here (unit tests): use whatever is cached
            pass
    e = _load().get(f"0x{addr:08x}")
    if e is None:
        return Outputs(False, ALL, True, 0)
    return Outputs(True, e["live"], e["unknown"], e["preserved"], e["direct"],
                   e.get("dead_args", 0))


_REAL: dict[int, bool] = {}


def gate_set(gp4, addr: int, spec) -> "Compared":
    """The comparison set the emu and replay gates use: the liveness set when `gp4` is GP4.exe itself,
    the pre-C6 fixed sets for any other image (synthetic test binaries reuse GP4 addresses)."""
    key = id(gp4)
    if key not in _REAL:
        try:
            from .paths import find_exe
            _REAL[key] = hashlib.sha256(gp4.data).digest() == hashlib.sha256(find_exe().read_bytes()).digest()
        except Exception:
            _REAL[key] = False
    o = outputs(addr) if _REAL[key] else Outputs(False, ALL, True, 0)
    return compared(spec.conv, spec.ret, o)


def entry_key(addr: int) -> str:
    """What one function's comparison depends on in the liveness cache (fingerprints)."""
    o = outputs(addr)
    return f"v{VERSION}:{int(o.known)}:{o.live:x}:{o.direct:x}:{int(o.unknown)}:{o.preserved:x}:{o.dead_args:x}"


RET_BITS = {"i32": 0xFFFFFFFF, "u32": 0xFFFFFFFF, "i64": 0xFFFFFFFF, "u8": 0xFF, "i8": 0xFF, "u16": 0xFFFF,
            "i16": 0xFFFF}


@dataclass(frozen=True)
class Compared:
    regs: dict          # register -> bits of its 32-bit value the gate compares
    flags: frozenset    # flags compared
    restore: frozenset  # registers the hook restores (and the gate restores before comparing)
    dead_args: int = 0  # bytes of a cdecl function's incoming arguments that no caller reads afterwards

    def dead(self, spec) -> int:
        """How many bytes at the return esp the caller-stack comparison leaves out: the declared stack
        arguments of a cdecl function, as far as its callers provably never read them again."""
        return min(self.dead_args, 4 * sum(2 if a.t.kind in ("f64", "i64", "u64") else 1 for a in spec.args)) \
            if spec.conv == "cdecl" else 0


def compared(conv: str, ret: str, o: Outputs) -> Compared:
    """What the gate compares, and the hook restores, for one function.

    regs: the live bits of each register and the live flags (everything for unknown callers).
    compiled conventions: as always the declared return and ebx/esi/edi/ebp; plus every live bit of
    eax beyond the declared return, of ecx and edx (edx:eax for i64 as declared), and every live
    flag. The hook restores the live scratch registers the original provably keeps (and the gate
    models that restore before comparing). Without a liveness entry: today's fixed sets."""
    if conv == "regs":
        live = o.live if o.known else ALL
        return Compared({r: value_mask(live, r) for r in REGS if live & BIT[r]},
                        frozenset(names(live & ALL_FLAGS)), frozenset())
    regs = {r: 0xFFFFFFFF for r in ("ebx", "esi", "edi", "ebp")}
    if not o.known:
        return Compared(regs, frozenset(), frozenset())
    # unknown callers: the compiled convention's full set (today's, plus the scratch registers the
    # original provably keeps), with whatever the direct sites read
    live = o.direct | ((CALLEE_SAVED | o.preserved) if o.unknown else 0)
    ret_bits = RET_BITS.get(ret, 0)
    if live & BIT["eax"] and value_mask(live, "eax") & ~ret_bits & 0xFFFFFFFF:
        regs["eax"] = value_mask(live, "eax") & ~ret_bits & 0xFFFFFFFF
    for r in ("ecx",) + (() if ret == "i64" else ("edx",)):
        if live & BIT[r]:
            regs[r] = value_mask(live, r)
    # eax only when nothing is returned in it: a void function whose original leaves eax alone
    restore = frozenset(r for r in (("eax",) if ret_bits == 0 else ()) + ("ecx", "edx")
                        if r in regs and o.preserved & BIT[r])
    return Compared(regs, frozenset(names(live & ALL_FLAGS)), restore, o.dead_args)


_IMPL = __import__("re").compile(r'GP4_IMPL\(\s*0x([0-9a-fA-F]+)\s*,\s*\w+\s*,\s*((?:"(?:[^"\\]|\\.)*"\s*)+)')


def source_spec(path: Path):
    """The spec of an accepted source (its GP4_IMPL string), or None."""
    from .spec import parse
    m = _IMPL.search(path.read_text(errors="replace"))
    if not m:
        return None
    text = "".join(__import__("re").findall(r'"((?:[^"\\]|\\.)*)"', m.group(2)))
    try:
        return parse(text)
    except Exception:
        return None


def restore_set(addr: int, root: Path | None = None) -> frozenset:
    """Registers the hook restores after the accepted reconstruction of addr (empty for regs)."""
    from .paths import REPO
    from .verify import accepted_source
    src = accepted_source(root or REPO, addr)
    sp = source_spec(src[0]) if src else None
    if sp is None or sp.conv == "regs":
        return frozenset()
    return compared(sp.conv, sp.ret, outputs(addr)).restore
