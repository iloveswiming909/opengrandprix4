"""Differential emulation oracle (verification tier T1).

Maps GP4.exe *and* the freshly built reconstruction DLL into one Unicorn x86-32
address space, then for N generated input cases:

  1. runs the ORIGINAL function at its GP4 address,
  2. resets memory, runs the RECONSTRUCTION with identical inputs,
  3. compares return values / declared register + x87 outputs / flags and every
     byte of memory either run touched (GP4 globals, argument buffers).

Reconstructions call not-yet-reconstructed GP4 functions through their original
addresses, so partial reconstructions are testable from day one. Calls into the
Windows API land on trap stubs and make a case *external* (inconclusive): such
functions get ``emu=skip`` and are verified in-process by the hook DLL instead.

Only in-scope GP4 code ever executes here.
"""
from __future__ import annotations

import hashlib
from bisect import bisect_right
import json
import math
import random
import re
import struct
import time
from dataclasses import dataclass, field
from pathlib import Path

from unicorn import (UC_ARCH_X86, UC_HOOK_CODE, UC_HOOK_INSN, UC_HOOK_MEM_READ, UC_HOOK_MEM_UNMAPPED,
                     UC_HOOK_MEM_WRITE, UC_MODE_32, UC_PROT_ALL, Uc, UcError)
from unicorn import x86_const as X

from .binary import Binary
from .spec import FLAG_BITS, GPRS, Arg, ArgType, Spec
from .filedata import FileRules
from . import calleemodel, com
from .stubs import (CALLBACK_TRAP, HEAP_BASE, HEAP_SIZE, VALLOC_BASE, VALLOC_SIZE,
                    ImportStubs, Unsupported, first_difference)
from .winstubs import RunEnds

PAGE = 0x1000
_ZERO_PAGE = bytes(PAGE)
STACK_LO, STACK_SIZE = 0x0E000000, 0x00200000
SCRATCH, SCRATCH_SIZE = 0x20000000, 0x01000000
REGS_ADDR = 0x2FFF0000          # gp4::Regs block for regs-convention reconstructions
TRAP, TRAP_SIZE = 0x7FF00000, 0x00010000
SENTINEL = TRAP                 # final stop address
STUB = TRAP + 0x100
CW_SLOT = TRAP + 0x0F00
ST_IN = TRAP + 0x0800
ST_OUT = TRAP + 0x0900
ST_EXT_OUT = TRAP + 0x0B00
FRSTOR_SLOT = TRAP + 0x0C00          # [capture-replay patch] replay: a captured 108-byte FNSAVE image
FLAGS_SLOT = TRAP + 0x0A00
FLOAT_RETURN = TRAP + 0x0D00         # a callee model's float result: fld qword [+0x40]; jmp dword [+0x48]
IMPORT_TRAPS = TRAP + 0x1000
GDT_ADDR, TIB_ADDR = 0x7FFC0000, 0x7FFD0000
SEH_HEAD = TIB_ADDR + 0x800                      # fs:[0] at entry: see _setup_fs
# GP4 statically links the VC6 CRT. rand/srand are excluded library code, but game functions
# call them directly; intercepting their entries models the CRT LCG instead of executing the
# thread-data helper chain (and its TLS/heap imports) inside every target run.
CRT_SRAND = 0x005DB0DA
CRT_RAND = 0x005DB0E7

REGS_SIZE = 0x110
CANARY = {r: 0xC0DE0000 | (i << 8) for i, r in enumerate(GPRS)}
GPR_ID = {"eax": X.UC_X86_REG_EAX, "ebx": X.UC_X86_REG_EBX, "ecx": X.UC_X86_REG_ECX,
          "edx": X.UC_X86_REG_EDX, "esi": X.UC_X86_REG_ESI, "edi": X.UC_X86_REG_EDI,
          "ebp": X.UC_X86_REG_EBP}
LAYOUT_DIR = Path(__file__).resolve().parent.parent / "specs" / "layouts"


OWN_FRAME_FILL = 4 * PAGE    # bytes below the target's entry esp that hold its uninitialised byte


def _uninit_byte(seed: int) -> int:
    """The byte a case's uninitialised locals hold: 0 in a quarter of the cases, else any other value.

    The target's own frame, and those of the reconstruction's helper functions, hold this one byte
    everywhere. A compiler places a local where it likes, so a local neither version writes sits at another
    offset in each of them; one byte for the whole frame gives both the same undefined value. A local only
    the reconstruction forgets still differs, because the original stores something else there."""
    r = random.Random((seed * 0x9E3779B1 ^ 0x57AC) & 0xFFFFFFFFFFFF)
    return 0 if r.randrange(4) == 0 else r.randrange(1, 256)


def _callee_fill() -> bytes:
    """The page of undefined bytes below a callee's entry esp, last byte nearest to esp. It is laid out
    from esp, not from absolute addresses: a reconstruction's frame is rarely the original's size, so the
    same library helper runs at another address in each run and must still find the same undefined bytes in
    its locals. Every 16th byte is 0, so a string read from a buffer nothing wrote ends inside it."""
    out = bytearray()
    for k in range(PAGE // 32):
        out += hashlib.sha256(b"gp4-callee-frame" + struct.pack("<I", k)).digest()
    out[15::16] = bytes(PAGE // 16)
    return bytes(out)


_CALLEE_FILL = _callee_fill()


NARROW_RET = {"u8": (0xFF, "al"), "i8": (0xFF, "al"), "u16": (0xFFFF, "ax"), "i16": (0xFFFF, "ax")}


_REP_SITE = re.compile(b"(?:" + re.escape(bytes([0x66])) + b")?[" + bytes([0xF2, 0xF3]) + b"](?:" + re.escape(bytes([0x66])) + b")?[" + bytes([0xA4, 0xA5, 0xAA, 0xAB, 0xAC, 0xAD]) + b"]")
def _rep_string_sites(binaries) -> frozenset:
    """Addresses of rep/repne-prefixed movs/stos/lods in executable sections (flag-preserving
    string ops). A regex scan: about 0.03 s for GP4.exe, so no cache (synthetic test images
    share names and sizes)."""
    sites: set[int] = set()
    for b in binaries:
        for sec in b.sections:
            if sec.executable:
                data = bytes(b.read(sec.va, sec.vsize))
                sites.update(sec.va + m.start() for m in _REP_SITE.finditer(data))
    return frozenset(sites)


def _align(n: int, a: int = PAGE) -> int:
    return (n + a - 1) & ~(a - 1)


@dataclass
class Impl:
    addr: int
    impl: int
    name: str
    spec: str


def read_registry(dll: Binary) -> list[Impl]:
    """Parse the .gp4reg section written by GP4_IMPL(...) records."""
    sec = dll.section(".gp4reg")
    if not sec:
        return []
    raw = dll.read(sec.va, sec.vsize)
    out = []
    for o in range(0, len(raw) - 15, 4):
        addr, impl, name_p, spec_p = struct.unpack_from("<IIII", raw, o)
        if addr and dll.in_image(impl) and dll.in_image(name_p) and dll.in_image(spec_p) and 0x400000 <= addr < 0x10000000:
            out.append(Impl(addr, impl, _cstr(dll, name_p), _cstr(dll, spec_p)))
    # records are 16 bytes but the linker may pad; de-duplicate by addr
    seen, uniq = set(), []
    for r in out:
        if r.addr not in seen:
            seen.add(r.addr)
            uniq.append(r)
    return uniq


def _cstr(b: Binary, va: int, limit: int = 32768) -> str:
    """NUL-terminated string from the DLL image (spec strings can be long layout compositions)."""
    size = 512
    while True:
        raw = b.read(va, size)
        end = raw.find(bytes(1))
        if end >= 0:
            return raw[:end].decode("latin1")
        if size >= limit:
            raise ValueError(f"string at {va:#x} is not NUL-terminated within {limit} bytes")
        size *= 2


@dataclass
class RunResult:
    status: str                      # ok | fault | external | timeout | error
    detail: str = ""
    regs: dict = field(default_factory=dict)
    st: list = field(default_factory=list)
    st_bits: list[bytes] = field(default_factory=list)
    st_extended: list[bytes] = field(default_factory=list)
    flags: int = 0
    esp: int = 0
    stack_delta: int = 0
    caller_stack: bytes = b""
    caller_stack_before: bytes = b""
    st_depth: int = 0
    stopped: bool = False            # ended by spec stop=<n>, not by its own return (Machine._leave)
    site: int = 0                    # eip where an invalid run stopped (fault / timeout)
    stub_log: list = field(default_factory=list)   # modelled import calls (gp4re/stubs.py), in order
    model_reads: dict = field(default_factory=dict)  # see Machine.model_reads
    model_calls: dict = field(default_factory=dict)  # modelled callee -> times called
    stub_trace: list = field(default_factory=list) # calls with eax results; diagnostics only
    fpucw: int = 0
    dirty: dict = field(default_factory=dict)   # page -> bytes
    imports: list = field(default_factory=list)
    insns: int = 0
    blocks: set[int] = field(default_factory=set)
    branches: set[tuple[int, bool]] = field(default_factory=set)
    entry_esp: int = 0               # esp when the stub called the target, minus nothing (the stack block)
    hot_eips: list = field(default_factory=list)
    hot_funcs: list = field(default_factory=list)
    hotspots: str = ""


@dataclass
class Coverage:
    """Static target-body obligations; callees are never coverage credit."""
    insns: set[int]
    blocks: set[int]
    branches: dict[int, tuple[int, int]]  # conditional address -> (taken, fallthrough)
    constants: list[int] = field(default_factory=list)
    # branchless conditionals (setcc/cmovcc) -> condition code: both outcomes are obligations like
    # branch directions (true counts as "taken"), so a constant-result reconstruction cannot pass
    conds: dict[int, str] = field(default_factory=dict)
    # blocks no completing run can execute: an assertion trap (int3/ud2/hlt) or a 'jmp $' hang
    # loop. A case reaching one is invalid for the original, so they are never obligations.
    traps: set[int] = field(default_factory=set)


_CC = {"o": lambda f: f >> 11 & 1, "no": lambda f: not f >> 11 & 1,
       "b": lambda f: f & 1, "c": lambda f: f & 1, "nae": lambda f: f & 1,
       "ae": lambda f: not f & 1, "nb": lambda f: not f & 1, "nc": lambda f: not f & 1,
       "e": lambda f: f >> 6 & 1, "z": lambda f: f >> 6 & 1, "ne": lambda f: not f >> 6 & 1, "nz": lambda f: not f >> 6 & 1,
       "be": lambda f: (f & 1) or (f >> 6 & 1), "na": lambda f: (f & 1) or (f >> 6 & 1),
       "a": lambda f: not ((f & 1) or (f >> 6 & 1)), "nbe": lambda f: not ((f & 1) or (f >> 6 & 1)),
       "s": lambda f: f >> 7 & 1, "ns": lambda f: not f >> 7 & 1,
       "p": lambda f: f >> 2 & 1, "pe": lambda f: f >> 2 & 1, "np": lambda f: not f >> 2 & 1, "po": lambda f: not f >> 2 & 1,
       "l": lambda f: (f >> 7 & 1) != (f >> 11 & 1), "nge": lambda f: (f >> 7 & 1) != (f >> 11 & 1),
       "ge": lambda f: (f >> 7 & 1) == (f >> 11 & 1), "nl": lambda f: (f >> 7 & 1) == (f >> 11 & 1),
       "le": lambda f: (f >> 6 & 1) or (f >> 7 & 1) != (f >> 11 & 1), "ng": lambda f: (f >> 6 & 1) or (f >> 7 & 1) != (f >> 11 & 1),
       "g": lambda f: not (f >> 6 & 1) and (f >> 7 & 1) == (f >> 11 & 1),
       "nle": lambda f: not (f >> 6 & 1) and (f >> 7 & 1) == (f >> 11 & 1)}


def contract_check(m, orig, run, exclude, pristine_of, cmp_set):
    """After a run of the original that met a modelled callee: run it again with the callee's undeclared
    registers and flags inverted. Returns (problem, comparison set): a problem when memory or a call
    depends on them (the contract misses an output), else the set without the exit bits that do."""
    from dataclasses import replace
    if not orig.model_calls:
        return None, cmp_set
    m.model_invert = True
    try:
        other = run()
    finally:
        m.model_invert = False
    if other.status != "ok":
        return f"makes it {other.status}: {other.detail}", cmp_set
    moved = compare_pages(orig.dirty, m.snapshot_dirty(exclude), pristine_of, 0)
    calls = first_difference(orig.stub_log, other.stub_log)
    if calls or moved:
        return calls or "; ".join(moved[:4]), cmp_set
    regs = {r: bits & ~(orig.regs[r] ^ other.regs[r]) for r, bits in cmp_set.regs.items()}
    flags = frozenset(o for o in cmp_set.flags if not ((orig.flags ^ other.flags) >> FLAG_BITS[o]) & 1)
    return None, replace(cmp_set, regs={r: b for r, b in regs.items() if b}, flags=flags)


STOP_DIFFERS = "one of the two returned, the other was still running at its last modelled call (stop=<n>)"
CONTRACT = ("the contract of a modelled callee misses an output (specs/callee_models.json): inverting the registers "
            "and flags it leaves undeclared, in the original alone, ")


def model_reads_difference(orig: dict, recon: dict) -> str | None:
    """A modelled callee may change any global, but its model writes only the listed ones. So both
    bodies must read the same globals again after each modelled call: a value kept from before the
    call, or read again where the original kept it, would differ with the real callee."""
    for n in sorted(set(orig) | set(recon)):
        a, b = orig.get(n, set()), recon.get(n, set())
        near = lambda x, s: any(x + d in s for d in range(-3, 4))     # another access width
        for ours, only in ((False, a - b), (True, b - a)):
            left = sorted(x for x in only if not near(x, a if ours else b))
            if left:
                return (f"after modelled call {n} the {'reconstruction' if ours else 'original'} reads "
                        f"{left[0]:#010x} and the {'original' if ours else 'reconstruction'} does not: the callee may "
                        "have changed it, so read it at the same side of the call as the original")
    return None


def target_coverage(gp4: Binary, addr: int, function_starts: set[int] | None = None) -> Coverage:
    from .analyze import Analyzer, COND_EXTRA, TERMINATORS, _int
    analyzer = Analyzer(gp4, log=lambda *x: None)
    analyzer.starts = function_starts or set()
    body = analyzer.explore(addr)
    if body.invalid or not body.insns:
        raise ValueError("target body cannot be decoded completely for coverage")
    blocks, branches, constants, conds = {addr}, {}, set(), {}
    for va, ins in body.insns.items():
        nxt, dest = va + ins.size, _int(ins.ops)
        conditional = (ins.mn.startswith("j") and ins.mn != "jmp") or ins.mn in COND_EXTRA
        if conditional:
            if dest is None:
                raise ValueError(f"conditional target unresolved at {va:#x}")
            branches[va] = (dest, nxt)
        if conditional or ins.mn == "jmp":
            blocks.update(v for v in (dest, nxt) if v in body.insns)
        if ins.mn in TERMINATORS and nxt in body.insns:
            blocks.add(nxt)
        for prefix in ("set", "cmov"):
            if ins.mn.startswith(prefix) and ins.mn[len(prefix):] in _CC:
                conds[va] = ins.mn[len(prefix):]
        if ins.mn == "cmp":
            imm = _int(ins.ops.rsplit(",", 1)[-1].strip())
            if imm is not None:
                constants.update((imm - 1, imm, imm + 1))
    for table, count in body.jtables:
        blocks.update(gp4.u32(table + 4 * k) for k in range(count)
                      if gp4.u32(table + 4 * k) in body.insns)
    traps = {b for b in blocks if b != addr and (body.insns[b].mn in ("int3", "ud2", "hlt")
                                                or body.insns[b].mn == "jmp" and _int(body.insns[b].ops) == b)}
    return Coverage(set(body.insns), blocks, branches, sorted(constants), conds, traps)


def _hotspot_payload(eip_hits: dict[int, int], func_hits: dict[int, int]) -> dict:
    """Structured form of the sampled execution hotspots (diagnostic only).

    Percentages use all sampled instructions in the original and DLL images as the denominator;
    function rows cover only original-image code. Counts are additive across cases, so the same
    shape represents one run or an aggregate of several invalid runs.
    """
    total = sum(eip_hits.values())
    if not total:
        return {}
    def rows(hits):
        return [{"addr": f"{a:#010x}", "samples": n, "pct": round(100 * n / total, 1)}
                for a, n in sorted(hits.items(), key=lambda kv: (-kv[1], kv[0]))[:3]]
    return {"samples": total, "functions": rows(func_hits), "eips": rows(eip_hits)}


def _format_hotspot_payload(payload: dict) -> str:
    if not payload:
        return ""
    parts = []
    for key, label in (("functions", "fn"), ("eips", "eip")):
        rows = payload.get(key) or []
        if rows:
            parts.append(label + " " + ",".join(f"{r['addr']}~{r['pct']:.0f}%" for r in rows))
    return "hotspot samples: " + "; ".join(parts) if parts else ""


REP_MAX = 0x10000000   # bytes one rep movs/stos/lods may cover (_rep_string_fast)


class Machine:
    def __init__(self, gp4: Binary, dll: Binary | None, fpucw: int = 0x027F,
                 function_starts: set[int] | None = None):
        self.gp4, self.dll = gp4, dll
        self.uc = uc = Uc(UC_ARCH_X86, UC_MODE_32)
        self.regions: list[tuple[int, int]] = []
        self._map(gp4.base, gp4.image)
        if dll:
            self._map(dll.base, dll.image)
        self._map(STACK_LO, bytes(STACK_SIZE))
        self._map(SCRATCH, bytes(SCRATCH_SIZE))
        self._map(REGS_ADDR & ~0xFFFF, bytes(0x10000))
        self._map(TRAP, b"\xF4" * TRAP_SIZE)
        self.uc.mem_write(FLOAT_RETURN, b"\xDD\x05" + struct.pack("<I", FLOAT_RETURN + 0x40) +
                          b"\xFF\x25" + struct.pack("<I", FLOAT_RETURN + 0x48))
        for va, data in com.vtable_image():          # synthetic COM vtables (gp4re/com.py)
            uc.mem_write(va, data)
        self._map(HEAP_BASE, bytes(HEAP_SIZE))      # the modelled process heap (gp4re/stubs.py)
        self._map(VALLOC_BASE, bytes(VALLOC_SIZE))  # VirtualAlloc'd pages (CRT small-block heap)
        self.import_names: dict[int, str] = {}
        for i, (slot, name) in enumerate(sorted(gp4.imports.items())):
            t = IMPORT_TRAPS + 4 * i
            self.import_names[t] = name
            uc.mem_write(slot, struct.pack("<I", t))
        self._setup_fs()
        self.pristine = {a: bytes(uc.mem_read(a, n)) for a, n in self.regions}
        self.dirty: set[int] = set()
        self.digest_pending: set[int] = set()       # pages written since the last memory digest
        self.digest_pages: dict[int, int] = {}      # page -> its part of the digest
        self.digest_sum = 0
        self.write_seq = 0
        self.write_marks: dict[int, int] = {}   # dirty page -> the write event that last changed it
        self.stubs = ImportStubs(uc, self.mark_dirty, (STACK_LO, STACK_LO + STACK_SIZE))
        self.fault: str | None = None
        self.external: list[str] = []
        self.fpucw = fpucw
        self.coverage: Coverage | None = None
        self.trace_original = False
        self.stub_returns: dict[int, int] = {}    # address -> stack bytes its ret pops (replay stubs)
        self.modelled_stubcalls: set[int] = set() # spec stubcall addresses: no register inputs by contract
        self.stop_calls = 0                         # spec stop=<n>: see _leave
        self.callee_models: dict[int, object] = {}   # spec model=0x<callee> (gp4re/calleemodel.py)
        self.model_invert = False                    # contract_check's second run: undeclared outputs inverted
        self.model_calls: dict[int, int] = {}
        self.model_reads: dict[int, set[int]] = {}   # after the n-th modelled call: globals the body itself reads
        self.model_epoch_written: set[int] = set()   # written since that call: no longer the callee's
        self.stubbed_calls = 0
        # left out of a bridge call's memory digest: stacks, the regs block, the harness (replay sets the case's)
        self.digest_excl = [(STACK_LO, STACK_LO + STACK_SIZE), (REGS_ADDR & ~0xFFFF, (REGS_ADDR & ~0xFFFF) + 0x10000),
                            (TRAP, TRAP + TRAP_SIZE)]
        self.trace_blocks: set[int] = set()
        self.trace_branches: set[tuple[int, bool]] = set()
        self.pending_branch: tuple[int, int, int] | None = None
        self.insns = 0
        self.return_pc: int | None = None
        self.return_fp: tuple[int, int] | None = None
        self.excluded_code = [(s.va, s.end) for s in gp4.sections if s.executable and not s.in_scope]
        self.exec_ranges = [(s.va, s.end) for s in gp4.sections if s.executable]
        self.sample_ranges = list(self.exec_ranges)
        self.recon_code = [(s.va, s.end) for s in dll.sections if s.executable] if dll else []
        self.stack_fill: int | None = None        # spec stackfill=<byte>; None: a byte per case
        self.own_fill = 0
        self.frame_floor: int | None = None       # a replay's captured stack: its frames may use [floor, esp)
        self.target = 0                           # the function under test in the current run
        if dll:
            self.sample_ranges += [(s.va, s.end) for s in dll.sections if s.executable]
        self.function_starts = sorted(function_starts or ())
        self.exec_eip_hits: dict[int, int] = {}
        self.exec_func_hits: dict[int, int] = {}
        self.rep_sites = _rep_string_sites([gp4] + ([dll] if dll else []))
        self.rep_flags, self.rep_addr = 0, None
        # A call instruction arms the callee-frame fill at the next executed instruction.
        # Memory below a callee's entry esp is undefined caller residue, not input: seeding it
        # identically in both runs keeps uninitialised padding deterministic even when the two
        # compilations leave different older frames behind.
        self._call_insn_cache: dict[int, bool] = {}
        self.plain_insns = set()
        self._call_pending = False
        uc.hook_add(UC_HOOK_MEM_WRITE, self._on_write)
        uc.hook_add(UC_HOOK_MEM_UNMAPPED, self._on_unmapped)
        uc.hook_add(UC_HOOK_CODE, self._on_import, begin=IMPORT_TRAPS, end=TRAP + TRAP_SIZE - 1)
        self._code_hook = uc.hook_add(UC_HOOK_CODE, self._on_code)
        uc.hook_add(UC_HOOK_INSN, self._on_cpuid, None, 1, 0, X.UC_X86_INS_CPUID)
        for image in (gp4,) + ((dll,) if dll else ()):
            for section in image.sections:
                if not section.executable:
                    continue
                code = image.read(section.va, section.end - section.va)
                pos = code.find(b"\x9d\x9c")          # popfd; pushfd: the CPU capability probe idiom
                while pos >= 0:
                    pushfd = section.va + pos + 1
                    uc.hook_add(UC_HOOK_CODE, self._on_cpu_flags, begin=pushfd, end=pushfd)
                    pos = code.find(b"\x9d\x9c", pos + 1)
        self._fast_hooks: list = []
        # Bytes of GP4's writable data the original reads before writing them:
        # its data inputs. Reported when no case varied them (static-image proof).
        self.data_reads: set[int] = set()
        self.run_written: set[int] = set()
        self.data_ranges = [(s.va, s.end) for s in gp4.sections if s.writable and s.in_scope]
        self._data_hooks: list = []
        for s in gp4.sections:
            if s.writable and s.in_scope:
                self._data_hooks.append(uc.hook_add(UC_HOOK_MEM_READ, self._on_data_read, begin=s.va, end=s.end - 1))
                self._data_hooks.append(uc.hook_add(UC_HOOK_MEM_WRITE, self._on_data_write, begin=s.va, end=s.end - 1))

    def drop_data_input_tracking(self) -> None:
        """For replay: real captured states are not varied, so the data-input record (only used
        for the unvaried-inputs warning of generated cases) is a per-read cost with no use."""
        for h in self._data_hooks:
            self.uc.hook_del(h)
        self._data_hooks = []

    def run_init(self, addrs: list[int | dict]) -> list[str]:
        """Run GP4/CRT/D3DX initialisers once and make the result the pristine state.

        Entries are normally bare addresses. An entry may instead be a table
        {"addr": a, "args": [...]} for a stdcall initialiser: the dword arguments are placed
        after the return address exactly as its first caller places them (D3DX's CPU-dispatch
        initialiser 0x578fad needs the first-use wrapper's argument 1).
        """
        problems = []
        for entry in addrs:
            if isinstance(entry, dict):
                a = int(entry["addr"])
                args = [int(x) & 0xFFFFFFFF for x in entry.get("args", ())]
            else:
                a, args = int(entry), []
            stack = struct.pack(f"<{len(args)}I", *args) if args else b""
            r = self.call(a, regs={}, stack=stack, st_in=[], n_st_out=0, capture_flags=False, maxinsn=2_000_000)
            if r.status != "ok":
                problems.append(f"init {a:#x}: {r.status} {r.detail}")
            s = self.stubs            # what an initialiser allocated is part of every case's start state
            s.floor, s.floor_blocks, s.floor_valloc = s.heap_next, dict(s.blocks), s.valloc_next
        self.pristine = {a: bytes(self.uc.mem_read(a, n)) for a, n in self.regions}
        self.dirty.clear()
        self.fault, self.external = None, []
        self.stubs.wall_live = True   # the wall clock runs per case from here (init calls saw FT_BASE)
        return problems

    # ------------------------------------------------------------ setup
    def _map(self, base: int, data: bytes | bytearray):
        size = _align(len(data))
        self.uc.mem_map(base, size, UC_PROT_ALL)
        self.uc.mem_write(base, bytes(data))
        self.regions.append((base, size))

    def _setup_fs(self):
        uc = self.uc
        uc.mem_map(GDT_ADDR, PAGE, UC_PROT_ALL)
        uc.mem_map(TIB_ADDR, PAGE, UC_PROT_ALL)
        # fs:[0] (ExceptionList) -> a terminal SEH record {next=-1, handler} inside the TIB page, so an
        # SEH prologue's saved head is a real pointer (not the -1 sentinel a constant could fake)
        tib = struct.pack("<IIIIIII", SEH_HEAD, STACK_LO + STACK_SIZE, STACK_LO, 0, 0, 0, TIB_ADDR)
        uc.mem_write(TIB_ADDR, tib)
        uc.mem_write(SEH_HEAD, struct.pack("<II", 0xFFFFFFFF, TRAP))
        self.regions += [(GDT_ADDR, PAGE), (TIB_ADDR, PAGE)]

        def desc(base, limit, access, flags):
            return (limit & 0xFFFF) | ((base & 0xFFFFFF) << 16) | (access << 40) | \
                (((limit >> 16) & 0xF) << 48) | (flags << 52) | (((base >> 24) & 0xFF) << 56)
        gdt = [0, desc(0, 0xFFFFF, 0x9A, 0xC), desc(0, 0xFFFFF, 0x92, 0xC), desc(TIB_ADDR, 0xFFF, 0xF2, 0x4)]
        uc.mem_write(GDT_ADDR, b"".join(struct.pack("<Q", d) for d in gdt))
        uc.reg_write(X.UC_X86_REG_GDTR, (0, GDT_ADDR, len(gdt) * 8 - 1, 0))
        # flat 32-bit code/data/stack segments; FS -> a fake TIB (SEH frames read fs:[0])
        for reg, sel in ((X.UC_X86_REG_CS, 1 << 3), (X.UC_X86_REG_DS, 2 << 3), (X.UC_X86_REG_ES, 2 << 3),
                         (X.UC_X86_REG_SS, 2 << 3)):
            uc.reg_write(reg, sel)
        try:
            uc.reg_write(X.UC_X86_REG_FS, (3 << 3) | 3)
            self.fs_ok = True
        except UcError:
            self.fs_ok = False

    def mark_dirty(self, address: int, n: int) -> None:
        """Record one write event over [address, address+n): every covered page is dirty, and its
        revision mark lets capture derivation reread only pages written since the last snapshot."""
        self.write_seq += 1
        lo = address & ~(PAGE - 1)
        hi = _align(address + max(n, 1))
        for pg in range(lo, hi, PAGE):
            self.dirty.add(pg)
            self.digest_pending.add(pg)
            self.write_marks[pg] = self.write_seq

    # ------------------------------------------------------------ hooks
    def _on_cpuid(self, uc, user):
        leaf = uc.reg_read(X.UC_X86_REG_EAX)
        eax, ebx, ecx, edx = self.stubs.cpuid(leaf)
        uc.reg_write(X.UC_X86_REG_EAX, eax)
        uc.reg_write(X.UC_X86_REG_EBX, ebx)
        uc.reg_write(X.UC_X86_REG_ECX, ecx)
        uc.reg_write(X.UC_X86_REG_EDX, edx)
        return 1

    def _on_cpu_flags(self, uc, address, size, user):
        flags = uc.reg_read(X.UC_X86_REG_EFLAGS)
        if not self.stubs.cpu_ac:
            flags &= ~0x00040000
        if not self.stubs.cpu_id:
            flags &= ~0x00200000
        uc.reg_write(X.UC_X86_REG_EFLAGS, flags)

    def _on_write(self, uc, access, address, size, value, user):
        self.mark_dirty(address, size)

    def _on_data_read(self, uc, access, address, size, value, user):
        self._note_data_read(uc.reg_read(X.UC_X86_REG_EIP) if self.model_calls else 0, address, address + size)

    def _on_data_write(self, uc, access, address, size, value, user):
        self._note_data_write(address, address + size)

    def _note_data_read(self, eip: int, lo: int, hi: int) -> None:
        if self.model_calls:         # a global the body under test itself reads after a modelled call
            if (eip in self.coverage.insns if self.trace_original and self.coverage is not None
                    else any(a <= eip < b for a, b in self.recon_code)):
                self.model_reads.setdefault(sum(self.model_calls.values()), set()).update(
                    a for a in range(lo, hi) if a not in self.model_epoch_written)
        if self.trace_original:
            self.data_reads.update(a for a in range(lo, hi) if a not in self.run_written)

    def _note_data_write(self, lo: int, hi: int) -> None:
        if self.model_calls:
            self.model_epoch_written.update(range(lo, hi))
        if self.trace_original:
            self.run_written.update(range(lo, hi))

    def _note_string(self, eip: int, start: int, total: int, write: bool) -> None:
        """The data-section part of a fast string operation, which runs without the memory hooks."""
        if self.trace_original or self.model_calls:
            for a, b in self.data_ranges:
                lo, hi = max(start, a), min(start + total, b)
                if lo < hi:
                    self._note_data_write(lo, hi) if write else self._note_data_read(eip, lo, hi)

    def _on_unmapped(self, uc, access, address, size, value, user):
        self.fault = f"unmapped access at {address:#010x} (eip={uc.reg_read(X.UC_X86_REG_EIP):#010x})"
        # the write hook already marked the page dirty: an unmapped page must not be restored later
        for pg in {address & ~(PAGE - 1), (address + max(size, 1) - 1) & ~(PAGE - 1)}:
            try:
                uc.mem_read(pg, 1)
            except UcError:
                self.dirty.discard(pg)
        return False

    def _on_import(self, uc, address, size, user):
        if address == CALLBACK_TRAP:
            try:
                self.stubs.continue_callback()   # a modelled enumeration's callback just returned
            except Unsupported as e:
                self.external.append(str(e))
                uc.emu_stop()
            return
        if com.COM_TRAPS <= address < com.COM_VTABLES:
            try:
                self.stubs.com.call(address)   # a modelled COM method: logged, returns to the caller
                return
            except Unsupported as e:
                found = com.method_at(address)
                self.external.append(f"{found[0]}::{found[1].name} ({e})" if found else str(e))
                uc.emu_stop()
                return
        if address in self.import_names:
            name = self.import_names[address]
            if self.stubs.handles(name):
                try:
                    self.stubs.call(name)      # returns to the caller; the call is logged
                    return
                except RunEnds:                # an exception nobody here catches: the body never returns
                    self._leave(uc)
                    return
                except Unsupported as e:
                    name = f"{name} ({e})"
            self.external.append(name)
            uc.emu_stop()

    def _is_call_insn(self, address: int) -> bool:
        hit = self._call_insn_cache.get(address)
        if hit is not None:
            return hit
        try:
            b = bytes(self.uc.mem_read(address, 2))
        except UcError:
            b = b""
        hit = bool(b) and (b[0] in (0x9A, 0xE8) or
                           len(b) == 2 and b[0] == 0xFF and ((b[1] >> 3) & 7) in (2, 3))
        self._call_insn_cache[address] = hit
        return hit

    def _fill_from(self, esp: int, n: int) -> int:
        """Lowest address of the n dead bytes below esp that a fill may write (esp: none). On a captured
        stack only what the replay leaves out of its comparison, never captured memory under it."""
        if STACK_LO <= esp <= STACK_LO + STACK_SIZE:
            return max(STACK_LO, esp - n)
        return esp if self.frame_floor is None else min(esp, max(self.frame_floor, esp - n))

    def _fill_callee_frame(self, callee: int) -> None:
        """Make the bytes below a callee's entry esp the same uninitialised fill in every run.

        They are undefined stack residue: arguments and the return address sit at or above esp,
        while live caller locals are higher still. Without this a library helper that copies a
        partially written stack block can inherit whatever earlier reconstructions happened to
        leave there, making genuine uninitialised bytes unmatchable. A helper function of the
        reconstruction holds part of the target's own frame, so it gets that frame's byte.
        """
        esp = self.uc.reg_read(X.UC_X86_REG_ESP)
        lo = self._fill_from(esp, PAGE)
        if lo < esp:
            own = callee == self.target or any(a <= callee < b for a, b in self.recon_code)
            self.uc.mem_write(lo, bytes([self.own_fill]) * (esp - lo) if own else _CALLEE_FILL[PAGE - (esp - lo):])
            self.mark_dirty(lo, esp - lo)

    def _sample_exec(self, address: int) -> None:
        if not any(a <= address < b for a, b in self.sample_ranges):
            return
        self.exec_eip_hits[address] = self.exec_eip_hits.get(address, 0) + 1
        if not self.function_starts or not any(a <= address < b for a, b in self.exec_ranges):
            return
        i = bisect_right(self.function_starts, address) - 1
        if i >= 0:
            owner = self.function_starts[i]
            self.exec_func_hits[owner] = self.exec_func_hits.get(owner, 0) + 1

    def _hotspot_summary(self) -> str:
        return _format_hotspot_payload(_hotspot_payload(self.exec_eip_hits, self.exec_func_hits))

    def _crt_intercept(self, uc, address: int) -> bool:
        """Run one excluded CRT rand/srand call at its entry address.

        The real routines keep their LCG state in the CRT thread-data block. The oracle keeps
        the same state in ImportStubs.crt_rand_state (seeded once per case), applies MSVC's
        state = state*214013 + 2531011 and returns bits 16..30. Both are cdecl functions, so
        the intercept returns through the caller's return address without removing arguments.
        """
        if address not in (CRT_SRAND, CRT_RAND):
            return False
        esp = uc.reg_read(X.UC_X86_REG_ESP)
        ret = struct.unpack("<I", bytes(uc.mem_read(esp, 4)))[0]
        if self.stubs.crt_ptd == 0:
            self.stubs.crt_ptd = self.stubs._alloc(0x74, True) or self.stubs.floor
        ptd = self.stubs.crt_ptd
        if address == CRT_SRAND:
            seed = struct.unpack("<I", bytes(uc.mem_read(esp + 4, 4)))[0]
            self.stubs.crt_rand_state = seed
            self.stubs._write(ptd + 0x14, struct.pack("<I", seed))
            uc.reg_write(X.UC_X86_REG_EAX, ptd)            # _getptd's result, as in the CRT body
            uc.reg_write(X.UC_X86_REG_ECX, seed)
        else:
            state = (self.stubs.crt_rand_state * 214013 + 2531011) & 0xFFFFFFFF
            self.stubs.crt_rand_state = state
            self.stubs._write(ptd + 0x14, struct.pack("<I", state))
            result = (state >> 16) & 0x7FFF
            uc.reg_write(X.UC_X86_REG_EAX, result)
            uc.reg_write(X.UC_X86_REG_ECX, state)
            # The body's final flag writer is `and eax,0x7fff`: CF/OF clear, SF/ZF/PF from
            # the result. AF is architecturally undefined; keep the caller's bit.
            flags = uc.reg_read(X.UC_X86_REG_EFLAGS) & ~0x8D1
            if result == 0:
                flags |= 0x40
            if bin(result & 0xFF).count("1") % 2 == 0:
                flags |= 0x04
            uc.reg_write(X.UC_X86_REG_EFLAGS, flags)
        uc.reg_write(X.UC_X86_REG_ESP, esp + 4)
        uc.reg_write(X.UC_X86_REG_EIP, ret)
        return True

    def _rep_string_fast(self, uc, address, size) -> bool:
        raw = bytes(uc.mem_read(address, size))
        if not raw or raw[-1] not in (0xA4, 0xA5, 0xAA, 0xAB, 0xAC, 0xAD):
            return False
        op = raw[-1]
        width = 1 if op in (0xA4, 0xAA, 0xAC) else (2 if 0x66 in raw[:-1] else 4)
        count = uc.reg_read(X.UC_X86_REG_ECX)
        backward = bool(uc.reg_read(X.UC_X86_REG_EFLAGS) & 0x400)
        esi = uc.reg_read(X.UC_X86_REG_ESI)
        edi = uc.reg_read(X.UC_X86_REG_EDI)
        if count * width > REP_MAX:        # more than any mapping holds: the instruction would run off its end
            self.fault = f"unmapped access in rep string at {address:#010x}: {count:#x} elements"
            uc.emu_stop()
            return True
        if count:
            self.insns += count - 1
        try:
            if op in (0xA4, 0xA5) and count:
                total = count * width
                step = -width if backward else width
                src0 = esi + (count - 1) * step if backward else esi
                dst0 = edi + (count - 1) * step if backward else edi
                overlap = src0 < dst0 + total and dst0 < src0 + total
                if overlap:
                    for k in range(count):
                        uc.mem_write(edi + k * step, bytes(uc.mem_read(esi + k * step, width)))
                else:
                    uc.mem_write(dst0, bytes(uc.mem_read(src0, total)))
                self.mark_dirty(dst0, total)
                self._note_string(address, src0, total, False)
                self._note_string(address, dst0, total, True)
                uc.reg_write(X.UC_X86_REG_ESI, (esi + count * step) & 0xFFFFFFFF)
                uc.reg_write(X.UC_X86_REG_EDI, (edi + count * step) & 0xFFFFFFFF)
            elif op in (0xAA, 0xAB) and count:
                total = count * width
                step = -width if backward else width
                dst0 = edi + (count - 1) * step if backward else edi
                value = uc.reg_read(X.UC_X86_REG_EAX) & ((1 << (8 * width)) - 1)
                uc.mem_write(dst0, value.to_bytes(width, "little") * count)
                self.mark_dirty(dst0, total)
                self._note_string(address, dst0, total, True)
                uc.reg_write(X.UC_X86_REG_EDI, (edi + count * step) & 0xFFFFFFFF)
            elif op in (0xAC, 0xAD) and count:
                step = -width if backward else width
                last = (esi + (count - 1) * step) & 0xFFFFFFFF
                value = int.from_bytes(bytes(uc.mem_read(last, width)), "little")
                eax = uc.reg_read(X.UC_X86_REG_EAX)
                if width == 1:
                    eax = (eax & 0xFFFFFF00) | value
                elif width == 2:
                    eax = (eax & 0xFFFF0000) | value
                else:
                    eax = value
                uc.reg_write(X.UC_X86_REG_EAX, eax)
                uc.reg_write(X.UC_X86_REG_ESI, (esi + count * step) & 0xFFFFFFFF)
                src0 = esi + (count - 1) * step if backward else esi
                self._note_string(address, src0, count * width, False)
        except UcError as e:
            self.fault = f"unmapped access in rep string at {address:#010x}: {e}"
            uc.emu_stop()
            return True
        uc.reg_write(X.UC_X86_REG_ECX, 0)
        uc.reg_write(X.UC_X86_REG_EIP, address + size)
        return True

    def _note_reached(self, cov, address) -> None:
        """Coverage of the instruction about to run: its block, and the branch direction that led to it."""
        if self.pending_branch is not None:
            va, taken, fallthrough = self.pending_branch
            if address == taken:
                self.trace_branches.add((va, True))
                if taken == fallthrough:    # both directions land on the next insn: indistinguishable
                    self.trace_branches.add((va, False))
            elif address == fallthrough:
                self.trace_branches.add((va, False))
            self.pending_branch = None
        if address in cov.blocks:
            self.trace_blocks.add(address)

    def _memory_digest(self) -> int:
        """All memory changed so far outside the stacks and the harness: what a skipped callee could read.
        Not fs:[0]: a body with an SEH frame has its own head there until it returns, and the reconstructions
        have no SEH frames (/EHs-c-). Only the pages written since the last digest of the run are read again."""
        for pg in self.digest_pending:
            if any(a <= pg < b for a, b in self.digest_excl):
                continue
            cur, base = bytes(self.uc.mem_read(pg, PAGE)), self._baseline_page(pg)
            if pg == TIB_ADDR and base is not None:
                cur = base[:4] + cur[4:]
            if base is not None:
                cur, base = _mask_exempt(pg, cur), _mask_exempt(pg, base)
            part = 0 if cur == base else int(hashlib.sha1(pg.to_bytes(4, "little") + cur).hexdigest()[:15], 16)
            self.digest_sum ^= self.digest_pages.get(pg, 0) ^ part
            self.digest_pages[pg] = part
        self.digest_pending.clear()
        return self.digest_sum

    def _leave(self, uc) -> None:
        """stop=<n>: the body never returns, so after its n-th modelled call the run ends as if it had returned
        with the registers it was entered with. What the two bodies did up to there is compared as usual."""
        self.stopped = True
        for r, v in self.entry_regs.items():
            uc.reg_write(GPR_ID[r], v)
        uc.reg_write(X.UC_X86_REG_EFLAGS, self.entry_flags)
        uc.reg_write(X.UC_X86_REG_ESP, self.entry_esp + 4)
        uc.reg_write(X.UC_X86_REG_EIP, self.return_pc)
        self.stubbed_calls += 1

    def _run_callee_model(self, uc, address, model) -> None:
        """model=0x<callee>: log the call's declared inputs, give its seeded outcome and return."""
        esp = uc.reg_read(X.UC_X86_REG_ESP)
        regs = {r: uc.reg_read(GPR_ID[r]) for r in ("eax", "ecx", "edx", "ebx", "ebp", "esi", "edi")}
        regs["eflags"] = uc.reg_read(X.UC_X86_REG_EFLAGS)
        read = lambda a, n: bytes(uc.mem_read(a, n))
        count = self.model_calls.get(address, 0)
        self.model_calls[address] = count + 1
        self.model_epoch_written = set()
        try:
            # a replay runs on the captured stack, at its own address
            stack = ((STACK_LO, STACK_LO + STACK_SIZE) if STACK_LO <= esp < STACK_LO + STACK_SIZE else (esp, self.stack_top))
            seen = model.observe(read, regs, esp, stack)
            self.stubs.log.append(("model", address) + seen + (self._memory_digest(),))
            outcome = model.outcome(self.stubs.seed, count, self.model_invert, regs,
                                    lambda n: struct.unpack("<I", uc.mem_read(esp + 4 * n, 4))[0])
            out, flags = outcome[:2]
            for at, data in list(model.effects(read, regs, outcome, esp)):
                uc.mem_write(at, data)
                self.mark_dirty(at, len(data))
            ret = struct.unpack("<I", read(esp, 4))[0]
            if self.stop_calls and sum(self.model_calls.values()) >= self.stop_calls:
                self._leave(uc)
                return
        except UcError:
            self.fault = f"model of {address:#010x}: a pointer input or written address is not mapped"
            uc.emu_stop()
            return
        for r, v in out.items():
            uc.reg_write(GPR_ID[r], v)
        eflags = uc.reg_read(X.UC_X86_REG_EFLAGS) & ~0x8D5
        for f, bit in calleemodel.FLAG_BITS.items():
            eflags |= bit if flags[f] else 0
        uc.reg_write(X.UC_X86_REG_EFLAGS, eflags)
        uc.reg_write(X.UC_X86_REG_ESP, esp + 4 + model.pop)
        if model.st0 is not None:
            uc.mem_write(FLOAT_RETURN + 0x40, struct.pack("<dI", model.st0, ret))
            ret = FLOAT_RETURN
        uc.reg_write(X.UC_X86_REG_EIP, ret)
        self.stubbed_calls += 1

    def _on_code(self, uc, address, size, user):
        self.insns += 1
        # an instruction this run has found to need nothing (see the end), with nothing pending before it
        if (address in self.plain_insns and not self._call_pending and self.pending_branch is None
                and self.rep_addr is None and self.insns & 63 != 1):
            return
        if self._call_pending:
            self._call_pending = False
            self._fill_callee_frame(address)
        if self._crt_intercept(uc, address):
            return
        if self.insns & 63 == 1:
            self._sample_exec(address)
        model = self.callee_models.get(address)
        if model is not None:
            if self.coverage is not None and self.trace_original:
                self._note_reached(self.coverage, address)    # a conditional jump straight to the callee
            self._run_callee_model(uc, address, model)
            return
        pop = self.stub_returns.get(address)
        if pop is not None:      # replay: a bridge returns at once (ret N), both runs alike
            esp = uc.reg_read(X.UC_X86_REG_ESP)
            ret = struct.unpack("<I", bytes(uc.mem_read(esp, 4)))[0]
            flags = uc.reg_read(X.UC_X86_REG_EFLAGS)
            # An observed event like an import call: which bridge, its register inputs and arithmetic
            # flags, and the memory written so far outside the stack (what the real bridge would read),
            # so the original and the reconstruction must make the same bridge calls in the same order.
            modelled = address in self.modelled_stubcalls
            regs = () if modelled else tuple(uc.reg_read(GPR_ID[r]) for r in ("eax", "ecx", "edx", "ebx", "ebp", "esi", "edi"))
            # entry flags are not an input: every stubbed bridge starts pushal + a flag writer
            self.stubs.log.append(("stubcall" if modelled else "bridge", address) + regs +
                                  (self._memory_digest(),))
            # The real bridges (pushal; call ...; popal; ret) keep the registers but return the flags their
            # subsystem leaves: return fixed scrambled flags, so code that must take them from the call
            # (not keep its own) is told apart. Same value in both runs for the same call.
            k = hashlib.sha1(f"{address:x}/{self.stubbed_calls}".encode()).digest()[0]
            arith = ((k & 1) | (k & 2) << 1 | (k & 4) << 2 | (k & 8) << 3 | (k & 16) << 3 | (k & 32) << 6) & 0x8D5
            uc.reg_write(X.UC_X86_REG_EFLAGS, (flags & ~0x8D5) | arith)
            uc.reg_write(X.UC_X86_REG_ESP, esp + 4 + pop)
            uc.reg_write(X.UC_X86_REG_EIP, ret)
            self.stubbed_calls += 1
            return
        if address == self.return_pc:
            tag = uc.reg_read(X.UC_X86_REG_FPTAG)
            self.return_fp = (sum(((tag >> (2 * k)) & 3) != 3 for k in range(8)),
                              uc.reg_read(X.UC_X86_REG_FPCW))
        if any(a <= address < b for a, b in self.excluded_code):
            self.fault = f"out-of-scope executable section at {address:#010x}"
            uc.emu_stop()
            return
        if address in self.rep_sites:
            if self.coverage is not None and self.trace_original:
                self._note_reached(self.coverage, address)    # the fast path returns before the recording below
            if self._rep_string_fast(uc, address, size):
                return
        # rep movs/stos/lods never write flags, but Unicorn (2.1.x, with these hooks installed)
        # can return CF/AF corrupted after one: keep the flags from before the instruction.
        if self.rep_addr is not None and address != self.rep_addr:
            uc.reg_write(X.UC_X86_REG_EFLAGS,
                         (uc.reg_read(X.UC_X86_REG_EFLAGS) & ~0x8D5) | (self.rep_flags & 0x8D5))
            self.rep_addr = None
        if address in self.rep_sites and address != self.rep_addr:
            self.rep_flags, self.rep_addr = uc.reg_read(X.UC_X86_REG_EFLAGS), address
        is_call = self._is_call_insn(address)
        cov = self.coverage if self.trace_original else None
        plain = not is_call and address != self.return_pc and address not in self.rep_sites
        if cov is None:
            self._call_pending = is_call
            if plain:
                self.plain_insns.add(address)
            return
        if plain and address not in cov.blocks and address not in cov.conds and address not in cov.branches:
            self.plain_insns.add(address)
        self._note_reached(cov, address)
        if address in cov.conds:    # outcome of a setcc/cmovcc, from the flags it is about to read
            self.trace_branches.add((address, bool(_CC[cov.conds[address]](uc.reg_read(X.UC_X86_REG_EFLAGS)))))
        if address in cov.branches:
            taken, fallthrough = cov.branches[address]
            self.pending_branch = (address, taken, fallthrough)
        self._call_pending = is_call

    def _baseline_page(self, pg: int) -> bytes | None:
        """A page as the case started: the applied capture state (replay) or the pristine image."""
        ap = getattr(self, "applied_pages", None)
        if ap is not None and pg in ap:
            return ap[pg]
        for a, n in self.regions:
            if a <= pg < a + n:
                data = self.pristine.get(a)
                return data[pg - a: pg - a + PAGE] if data is not None else _ZERO_PAGE
        return None

    def set_fast(self, on: bool) -> None:
        """Without the per-instruction hook (no coverage, no rep-flag repair, no instruction count).
        NOT equivalent to a normal run: Unicorn 2.1.x corrupts CF/OF/AF after a rep string op that
        directly follows a flag writer while the memory-write hook is installed, and only the
        per-instruction hook repairs it (oracle review 2026-10-23). For measurements only: no run
        whose result is compared, recorded or derived from may use it."""
        uc = self.uc
        if on and self._code_hook is not None:
            uc.hook_del(self._code_hook)
            self._code_hook = None
            for a in [*self.stub_returns, *self.callee_models]:
                self._fast_hooks.append(uc.hook_add(UC_HOOK_CODE, self._on_code, begin=a, end=a))
            for lo, hi in self.excluded_code:
                self._fast_hooks.append(uc.hook_add(UC_HOOK_CODE, self._on_code, begin=lo, end=hi - 1))
            self._fast_hooks.append(uc.hook_add(UC_HOOK_CODE, self._on_code, begin=STUB, end=STUB + 0x2FF))
        elif not on and self._code_hook is None:
            for h in self._fast_hooks:
                uc.hook_del(h)
            self._fast_hooks = []
            self._code_hook = uc.hook_add(UC_HOOK_CODE, self._on_code)

    # ------------------------------------------------------------ run
    def reset(self):
        for page in self.dirty:
            for a, n in self.regions:
                if a <= page < a + n:
                    o = page - a
                    data = self.pristine.get(a)
                    self.uc.mem_write(page, data[o: o + PAGE] if data is not None else _ZERO_PAGE)
                    break
        self.dirty.clear()
        self.fault = None
        self.external = []

    def call(self, target: int, *, regs: dict[str, int], stack: bytes, st_in: list[float],
             n_st_out: int, capture_flags: bool, maxinsn: int, input_flags: int = 0x202,
             stack_noise: bytes | None = None, esp_at: int | None = None,
             frstor: bytes | None = None, stack_top: int | None = None,
             fpucw_override: int | None = None, timeout_ms: int | None = None) -> RunResult:   # [capture-replay patch]
        """esp_at: place the stack block at this address (regs stack arguments: the reconstruction's
        arguments sit at the same absolute addresses as the original's)."""
        uc = self.uc
        self.stubs.reset()                                    # same model state for every run of a case
        self.digest_pending, self.digest_pages, self.digest_sum = set(self.dirty), {}, 0
        self.model_calls, self.model_reads, self.model_epoch_written = {}, {}, set()
        self.fault, self.external, self.stubbed_calls = None, [], 0   # no run inherits the last one's status
        self.rep_addr, self.pending_branch = None, None
        self._call_pending = False
        self.plain_insns: set[int] = set()      # per run: models, stubs, coverage and code may differ in the next
        self.target = target
        stack_top = STACK_LO + STACK_SIZE if stack_top is None else stack_top   # [capture-replay patch]
        self.stack_top = stack_top
        code = bytearray()
        if frstor is not None:                                # [capture-replay patch] replay x87 state
            self.uc.mem_write(FRSTOR_SLOT, bytes(frstor))
            code += b"\xDD\x25" + struct.pack("<I", FRSTOR_SLOT)   # frstor [image]
        else:
            code += b"\xDB\xE3"                                   # fninit
            code += b"\xD9\x2D" + struct.pack("<I", CW_SLOT)      # fldcw [cw]
            for k in reversed(range(len(st_in))):                 # st(n-1) first, st0 last
                code += b"\xDD\x05" + struct.pack("<I", ST_IN + 8 * k)
        call_at = STUB + len(code)
        code += b"\xE8" + struct.pack("<i", target - (call_at + 5))
        self.return_pc, self.return_fp = call_at + 5, None
        if capture_flags:
            code += b"\x9C" + b"\x8F\x05" + struct.pack("<I", FLAGS_SLOT)   # pushfd; pop [slot]
        for k in range(n_st_out):
            code += b"\xDB\x3D" + struct.pack("<I", ST_EXT_OUT + 16 * k)  # fstp tbyte [raw]
            code += b"\xDB\x2D" + struct.pack("<I", ST_EXT_OUT + 16 * k)  # fld tbyte [raw]
            code += b"\xDD\x1D" + struct.pack("<I", ST_OUT + 8 * k)      # fstp qword [slot]
        jmp_at = STUB + len(code)
        code += b"\xE9" + struct.pack("<i", SENTINEL - (jmp_at + 5))
        uc.mem_write(STUB, bytes(code))
        uc.ctl_remove_cache(STUB, STUB + 0x300)   # up to eight raw x87 outputs
        uc.mem_write(CW_SLOT, struct.pack("<H", self.fpucw if fpucw_override is None else fpucw_override))   # [capture-replay patch]
        for k, v in enumerate(st_in):
            uc.mem_write(ST_IN + 8 * k, struct.pack("<d", v))
        esp = stack_top - 0x1000 - _align(len(stack), 16) if esp_at is None else esp_at   # [capture-replay patch]
        lo = self._fill_from(esp, OWN_FRAME_FILL)
        self.own_fill = _uninit_byte(self.stubs.seed) if self.stack_fill is None else self.stack_fill
        uc.mem_write(lo, bytes([self.own_fill]) * (esp - lo))
        self.mark_dirty(lo, esp - lo)
        if stack_noise is not None:
            # Vary undeclared caller-stack slots while retaining the supplied arguments,
            # the stub's return address and the fixed uninitialised-frame bytes below them.
            noise = stack_noise[PAGE:PAGE + stack_top - esp]
            if noise:
                uc.mem_write(esp, noise)
            self.mark_dirty(esp, stack_top - esp)
        uc.mem_write(esp, stack)
        caller_stack_before = bytes(uc.mem_read(esp, stack_top - esp))   # [capture-replay patch]
        self.entry_regs = {r: regs.get(r, CANARY[r]) for r in GPRS}
        self.entry_flags, self.entry_esp = input_flags, esp - 4     # the stub's call pushes the return address
        for r, v in self.entry_regs.items():
            uc.reg_write(GPR_ID[r], v)
        uc.reg_write(X.UC_X86_REG_ESP, esp)
        uc.reg_write(X.UC_X86_REG_EFLAGS, input_flags)
        self.trace_blocks, self.trace_branches = set(), set()
        self.pending_branch, self.insns = None, 0
        self.exec_eip_hits, self.exec_func_hits = {}, {}
        self.run_written = set()
        self.mark_dirty(esp, stack_top - esp)   # [capture-replay patch]
        res = RunResult(status="ok", entry_esp=esp)
        self.stopped = False
        try:
            if timeout_ms is None:
                uc.emu_start(STUB, SENTINEL, count=maxinsn)
            else:
                uc.emu_start(STUB, SENTINEL, timeout=max(1000, int(timeout_ms * 1000)), count=maxinsn)
        except UcError as e:
            res.status, res.detail = "fault", self.fault or str(e)
        eip = uc.reg_read(X.UC_X86_REG_EIP)
        res.site = eip
        res.hot_eips = list(self.exec_eip_hits.items())
        res.hot_funcs = list(self.exec_func_hits.items())
        res.hotspots = self._hotspot_summary()
        m_eip = re.search(r"eip=(0x[0-9a-fA-F]+)", self.fault or "")
        if m_eip:
            res.site = int(m_eip.group(1), 16)
        if self.fault:
            res.status, res.detail = "fault", self.fault
        elif res.status == "ok" and self.external:
            res.status, res.detail = "external", self.external[0]
        elif res.status == "ok" and eip != SENTINEL:
            res.status = "timeout"
            res.detail = f"stopped at {eip:#010x} after instruction budget"
            if res.hotspots:
                res.detail += "; " + res.hotspots
        if self.fault and res.status == "ok":
            res.status, res.detail = "fault", self.fault
        res.regs = {r: uc.reg_read(GPR_ID[r]) for r in GPRS}
        res.st_bits = [bytes(uc.mem_read(ST_OUT + 8 * k, 8)) for k in range(n_st_out)]
        res.st_extended = [bytes(uc.mem_read(ST_EXT_OUT + 16 * k, 10)) for k in range(n_st_out)]
        res.st = [struct.unpack("<d", v)[0] for v in res.st_bits]
        res.esp = uc.reg_read(X.UC_X86_REG_ESP)
        res.stack_delta = res.esp - esp
        if self.return_fp is not None:
            res.st_depth, res.fpucw = self.return_fp
        if esp <= res.esp <= stack_top:   # [capture-replay patch]
            res.caller_stack = bytes(uc.mem_read(res.esp, stack_top - res.esp))
            res.caller_stack_before = caller_stack_before[res.stack_delta:]
        if capture_flags:
            res.flags = struct.unpack("<I", bytes(uc.mem_read(FLAGS_SLOT, 4)))[0]
        res.imports = list(self.external)
        res.stub_log = list(self.stubs.log)
        res.stub_trace = list(self.stubs.trace_log)
        res.model_reads = self.model_reads
        res.model_calls = dict(self.model_calls)
        res.stopped = self.stopped
        res.insns = self.insns
        res.blocks, res.branches = self.trace_blocks.copy(), self.trace_branches.copy()
        return res

    def snapshot_dirty(self, exclude: list[tuple[int, int]]) -> dict[int, bytes]:
        out = {}
        for p in self.dirty:
            if any(a <= p < b for a, b in exclude):
                continue
            out[p] = bytes(self.uc.mem_read(p, PAGE))
        return out


# ---------------------------------------------------------------- input generation
class CaseGen:
    def __init__(self, spec: Spec, seed: int, heap_base: int = HEAP_BASE):
        self.spec = spec
        self.rng = random.Random(seed)
        self.next_buf = SCRATCH
        self.next_heap = heap_base
        self.buffers: list[tuple[int, bytes]] = []
        self.heap_blocks: dict[int, int] = {}      # @heap inputs: block base -> size, adopted by ImportStubs
        self.constants: list[int] = []
        self.com_pins: dict[int, dict] = {}       # object address -> pinned state from com=<iface>{k=v}

    def alloc(self, data: bytes, heap: bool = False) -> int:
        if heap:
            a = self.next_heap
            if len(data) > HEAP_SIZE or a + max(len(data), 1) > HEAP_BASE + HEAP_SIZE:
                raise ValueError("heap-owned input blocks exhaust the modelled process heap")
            self.next_heap = (a + max(len(data), 1) + 0x17) & ~0xF   # ImportStubs._alloc's layout
            self.heap_blocks[a] = len(data)
        else:
            a = self.next_buf
            self.next_buf = _align(a + len(data) + PAGE)  # guard gap between buffers
        if pin := getattr(data, "com_pin", None):
            self.com_pins[a] = {k: (self.rng.choice(v) if isinstance(v, tuple) else v)
                                for k, v in pin.items()}
        refs = getattr(data, "self_refs", ())
        if refs:                                      # layout "self" fields: this buffer's own address
            data = bytearray(data)
            for off, bias in refs:
                struct.pack_into("<I", data, off, (a + bias) & 0xFFFFFFFF)
            data = bytes(data)
        self.buffers.append((a, data))
        return a

    def scalar(self, t: ArgType):
        r = self.rng
        if t.kind in ("f32", "f64"):
            if getattr(t, "choices", ()) and (getattr(t, "exclusive", False) or r.randrange(4)):
                return float(r.choice(t.choices))
            if t.lo is not None:
                return r.uniform(t.lo, t.hi)
            return r.choice([0.0, 1.0, -1.0, 0.5, r.uniform(-1, 1), r.uniform(-1, 1), r.uniform(-1000, 1000),
                             r.uniform(-1e6, 1e6), r.uniform(-1, 1) * 1e-6])
        bits = {"i8": 8, "u8": 8, "i16": 16, "u16": 16, "i32": 32, "u32": 32}[t.kind]
        if getattr(t, "choices", ()) and (getattr(t, "exclusive", False) or r.randrange(4)):
            v = r.choice(t.choices)
            return v & ((1 << bits) - 1) if t.kind.startswith("u") else v
        low = int(t.lo) if t.lo is not None else (0 if t.kind.startswith("u") else -(1 << (bits - 1)))
        high = int(t.hi) if t.hi is not None else ((1 << bits) - 1 if t.kind.startswith("u") else (1 << (bits - 1)) - 1)
        directed = [v for v in self.constants if low <= v <= high]
        if directed and r.randrange(2):
            v = r.choice(directed)
        elif t.lo is not None:
            edges = sorted({low, high} | {v for v in (-1, 0, 1) if low <= v <= high})
            v = r.choice(edges) if r.randrange(3) == 0 else r.randint(low, high)
        else:
            v = r.choice([0, 1, -1, 2, r.randint(-100, 100), r.randint(0, 255), r.randint(-2 ** 15, 2 ** 15),
                          r.getrandbits(bits)])
        return v & ((1 << bits) - 1) if t.kind.startswith("u") else v

    def fill(self, size: int, fill: str) -> bytes:
        r = self.rng
        if fill == "zero":
            return bytes(size)
        if fill == "bytes":
            return r.randbytes(size)
        if fill == "f32":
            return b"".join(struct.pack("<f", r.uniform(-100, 100)) for _ in range(size // 4)).ljust(size, b"\0")
        if fill == "f64":
            return b"".join(struct.pack("<d", r.uniform(-100, 100)) for _ in range(size // 8)).ljust(size, b"\0")
        if fill == "i32":
            return b"".join(struct.pack("<i", r.randint(-1000, 1000)) for _ in range(size // 4)).ljust(size, b"\0")
        if fill == "bink":
            # An already-open video handle as input: the public BINK prefix is coherent and
            # small enough for BinkCopyToBuffer's bounded model; the private tail is zero.
            width, height = r.choice(((320, 240), (640, 480), (512, 256), (256, 256)))
            frames = r.choice((1, 2, 15, 60, 300))
            frame = r.choice((1, 1, max(1, frames // 2), frames, frames + 1))
            frame = min(max(1, frame), frames + 1)
            rate, div = r.choice(((15, 1), (25, 1), (30, 1), (30000, 1000)))
            header = struct.pack("<7I", width, height, frames, frame, max(0, frame - 1), rate, div)
            return header.ljust(size, bytes(1))
        if fill.startswith("layout="):
            return self.layout(fill.split("=", 1)[1], size)
        if fill.startswith("{"):        # inline buffer (spec.struct_fill): typed fields, nested pointers
            from .spec import _width, struct_fill
            background, fields = struct_fill(fill)
            buf = bytearray(r.randbytes(size) if background == "bytes" else bytes(size))
            for off, count, stride, t in fields:
                for k in range(count):
                    kind, v = self.value(Arg(t))
                    o = off + k * stride
                    if kind == "f32":
                        struct.pack_into("<f", buf, o, v)
                    elif kind == "f64":
                        struct.pack_into("<d", buf, o, v)
                    else:
                        buf[o: o + _width(t)] = (v & 0xFFFFFFFF).to_bytes(4, "little")[: _width(t)]
            return bytes(buf)
        if fill.startswith("msvcvec["):   # MSVC6 _First/_Last/_End vector state in this object
            from .spec import msvcvec_fill
            cfg = msvcvec_fill(fill)
            rec = cfg["record"]

            def draw_count(lo, hi, nonzero=False):
                if nonzero:
                    lo = max(lo, 1)
                if lo == hi:
                    return lo
                edges = [lo, hi]
                if lo == 0 <= 1 <= hi:
                    edges.append(1)
                return r.choice(edges) if r.randrange(2) else r.randint(lo, hi)

            size_range, spare_range = cfg["size"], cfg["spare"]
            mode = r.randrange(8)
            if mode == 0 and size_range[0] == 0 and spare_range[0] == 0:
                count = spare = 0                      # the null empty vector
            elif mode == 1 and size_range[0] == 0 and spare_range[1] > 0:
                count, spare = 0, draw_count(*spare_range, nonzero=True)   # allocated but empty
            elif mode in (2, 3) and spare_range[0] == 0:
                count, spare = draw_count(*size_range), 0                  # full: insertion grows
            elif mode in (4, 5) and spare_range[1] > 0:
                count = draw_count(*size_range)
                spare = draw_count(*spare_range, nonzero=True)             # spare capacity
            else:
                count = draw_count(*size_range)
                spare = draw_count(*spare_range)
            capacity = count + spare
            first = last = end = 0
            if capacity:
                backing = self.fill(capacity * rec, cfg["elements"])
                first = self.alloc(backing, heap=True)
                last = first + count * rec
                end = first + capacity * rec
            buf = bytearray(size)
            struct.pack_into("<I", buf, cfg["first"], first)
            struct.pack_into("<I", buf, cfg["last"], last)
            struct.pack_into("<I", buf, cfg["end"], end)
            return bytes(buf)
        if fill.startswith("com="):     # a COM object: first dword = that interface's synthetic vtable
            iface, pin = com.parse_com_fill(fill)   # {k=v} pins state keys on the seeded object
            raw = struct.pack("<I", com.vtable(iface)) + bytes(max(0, size - 4))
            return _Buf(raw, com_pin=pin) if pin else raw
        if "[" in fill or "{" in fill:   # typed range / value-set fill, e.g. i16[-32767..32767], u8{0x20,0x22}
            from .spec import _type
            t = _type(fill)
            width = {"i8": 1, "u8": 1, "i16": 2, "u16": 2, "i32": 4, "u32": 4, "f32": 4, "f64": 8}[t.kind]
            out = bytearray()
            for _ in range(size // width):
                v = self.scalar(t)
                if t.kind in ("f32", "f64"):
                    out += struct.pack("<f" if t.kind == "f32" else "<d", v)
                else:
                    out += (int(v) & ((1 << (8 * width)) - 1)).to_bytes(width, "little")
            return bytes(out.ljust(size, bytes(1)))
        raise ValueError(fill)

    def layout(self, name: str, size: int) -> bytes:
        def layout_size(spec: dict) -> int:   # top-level "size": decimal int or a "0x.." string
            v = spec.get("size", 0)
            return int(v, 0) if isinstance(v, str) else int(v)
        if "+" in name:   # a+b: the first layout sets size and background, later ones overlay their fields
            names = name.split("+")
            specs = [json.loads((LAYOUT_DIR / f"{n}.json").read_text()) for n in names]
            size = max([size] + [layout_size(sp) for sp in specs])
            first = self.layout(names[0], size)
            buf, refs = bytearray(first), list(first.self_refs)
            for n in names[1:]:
                self._apply_fields(n, json.loads((LAYOUT_DIR / f"{n}.json").read_text()), buf, refs)
            return _Buf(buf, refs)
        spec = json.loads((LAYOUT_DIR / f"{name}.json").read_text())
        n_bytes = max(size, layout_size(spec))
        background = spec.get("fill", "zero")   # unlisted bytes: zero (default) or random "bytes"
        if background not in ("zero", "bytes"):
            raise ValueError(f"layout {name}: fill must be zero or bytes")
        buf = bytearray(self.rng.randbytes(n_bytes) if background == "bytes" else bytes(n_bytes))
        refs: list[tuple[int, int]] = []
        self._apply_fields(name, spec, buf, refs)
        return _Buf(buf, refs)

    def _apply_fields(self, name: str, spec: dict, buf: bytearray, refs: list | None = None) -> None:
        num = lambda v: int(v, 0) if isinstance(v, str) else int(v)
        for f in spec["fields"]:
            ty = f["type"]
            n = {"i8": 1, "u8": 1, "i16": 2, "u16": 2, "i32": 4, "u32": 4, "f32": 4, "f64": 8, "ptr": 4, "self": 4,
                 "vec": 4}[ty]
            if ty == "vec":
                # a correlated dynamic-array state (the scan/grow vector idiom): the records pointer
                # at off is null only when the capacity is zero, otherwise a heap-owned block of
                # capacity*slots_per_capacity*record bytes, so HeapReAlloc of it is valid; count
                # leading records are used. With free_off the used records' marker dword is nonzero
                # and the free ones' zero, so a scan for a free slot ends exactly at count:
                # count == capacity*slots_per_capacity reaches the grow path, count below it the
                # reuse path. count_off == capacity_off is the exact-count vector that reallocs on
                # every append (no spare capacity); parallel names sibling arrays sharing the same
                # capacity state but allocated as separate heap blocks.
                rec = num(f.get("record", 0))
                cap_off = num(f.get("capacity_off", -1))
                if rec < 1 or cap_off < 0:
                    raise ValueError(f"layout {name}: vec needs record and capacity_off")
                if num(f.get("count", 1)) != 1:
                    raise ValueError(f"layout {name}: vec cannot repeat")
                cnt_off = num(f["count_off"]) if "count_off" in f else None
                idx_off = num(f["index_off"]) if "index_off" in f else None
                free_at = num(f.get("free_off", -1))
                if free_at >= 0 and free_at + 4 > rec:
                    raise ValueError(f"layout {name}: vec free_off outside the record")
                scale = num(f.get("slots_per_capacity", 1))
                if not 1 <= scale <= 4096:
                    raise ValueError(f"layout {name}: vec slots_per_capacity must be 1..4096")
                parallel = f.get("parallel", [])
                if not isinstance(parallel, list) or len(parallel) > 8:
                    raise ValueError(f"layout {name}: vec parallel must be a list of at most 8 arrays")
                arrays = [(num(f["off"]), rec, f.get("fill", "bytes"))]
                for extra in parallel:
                    if not isinstance(extra, dict):
                        raise ValueError(f"layout {name}: vec parallel entries must be objects")
                    if "off" not in extra or "record" not in extra:
                        raise ValueError(f"layout {name}: vec parallel entries need off and record")
                    arrays.append((num(extra["off"]), num(extra["record"]),
                                   extra.get("fill", f.get("fill", "bytes"))))
                if cnt_off == cap_off and scale != 1:
                    raise ValueError(f"layout {name}: count_off == capacity_off needs slots_per_capacity 1")
                writes = [cap_off] + [w for w in (cnt_off, idx_off) if w is not None]
                for poff, prec, _ in arrays:
                    if prec < 1:
                        raise ValueError(f"layout {name}: vec parallel array needs a positive record")
                    writes.append(poff)
                for w in writes:
                    if w < 0 or w + 4 > len(buf):
                        raise ValueError(f"layout {name}: vec field at {w:#x} outside the {len(buf):#x}-byte buffer")
                if refs is not None:   # the vec dwords overwrite any earlier self fields they overlap
                    refs[:] = [r for r in refs
                               if not any(w <= r[0] < w + 4 or r[0] <= w < r[0] + 4 for w in writes)]
                r = self.rng
                capacity = r.choice((0, 0, 1, 1, 1, 2, 2, 3, 4, 5, 6, 8, 0x10))
                slots = capacity * scale
                if cnt_off == cap_off:      # an exact-count vector: no spare capacity at all
                    count = capacity
                else:
                    count = slots if slots == 0 or r.randrange(3) == 0 else r.randint(0, slots)
                block = bytearray(self.fill(max(slots * rec, 4), f.get("fill", "bytes")))
                if free_at >= 0:
                    for k in range(count):           # used records: a nonzero free-scan marker
                        o = k * rec + free_at
                        if not any(block[o:o + 4]):
                            struct.pack_into("<I", block, o, r.randint(1, 0x7FFFFFFF) | 0x80000000)
                    for k in range(count, slots):     # free records: a zero marker
                        block[k * rec + free_at: k * rec + free_at + 4] = bytes(4)
                absent = capacity == 0 and r.randrange(4) < 3
                values = []
                for k, (poff, prec, pfill) in enumerate(arrays):
                    if absent:
                        values.append(0)             # an empty vector usually has no buffers yet
                    elif k == 0:
                        values.append(self.alloc(bytes(block), heap=True))
                    else:
                        values.append(self.alloc(self.fill(max(slots * prec, 4), pfill), heap=True))
                    struct.pack_into("<I", buf, poff, values[-1])
                struct.pack_into("<I", buf, cap_off, capacity)
                if cnt_off is not None:
                    struct.pack_into("<I", buf, cnt_off, count)
                if idx_off is not None:                # cached/pending slot: none, or an in-range one
                    idx = 0xFFFFFFFF if not slots or r.randrange(2) else r.randrange(slots)
                    struct.pack_into("<I", buf, idx_off, idx)
                continue
            if ty == "self":   # dword = this buffer's own address + bias (patched by alloc): a cyclic node
                if refs is None:
                    raise ValueError(f"layout {name}: self fields need an allocated buffer (not a fixed global)")
                count, stride = num(f.get("count", 1)), num(f.get("stride", 4))
                for k in range(count):
                    off = num(f["off"]) + k * stride
                    if off + 4 > len(buf):
                        raise ValueError(f"layout {name}: field at {off:#x} outside the {len(buf):#x}-byte buffer")
                    refs[:] = [r for r in refs if r[0] != off] + [(off, num(f.get("bias", 0)))]
                continue
            if refs is not None:   # a later field overwrites an earlier self field at the same offset
                count0, stride0 = num(f.get("count", 1)), num(f.get("stride", n))
                hit = {num(f["off"]) + k * stride0 for k in range(count0)}
                refs[:] = [r for r in refs if not any(h <= r[0] < h + n or r[0] <= h < r[0] + 4 for h in hit)]
            bound = lambda v: None if v is None else (float(v) if ty in ("f32", "f64") else num(v))  # hex strings too
            if f.get("heap") and ty != "ptr":
                raise ValueError(f"layout {name}: heap=true applies to ptr fields only")
            t = ArgType(ty, bound(f.get("lo")), bound(f.get("hi")), num(f.get("size", 0)), f.get("fill", "bytes"),
                        heap=bool(f.get("heap", False)))
            if "values" not in f:
                choices = None
            elif ty in ("f32", "f64"):     # numbers are values; hex strings are bit patterns
                fmt = ("<f", "<I") if ty == "f32" else ("<d", "<Q")
                choices = [num(v) if isinstance(v, str) else struct.unpack(fmt[1], struct.pack(fmt[0], v))[0]
                           for v in f["values"]]
            else:
                choices = [num(v) for v in f["values"]]
            into = f.get("points_into")   # a record address inside a fixed game array: base + k*stride
            if into is not None:
                if ty not in ("u32", "i32"):
                    raise ValueError(f"layout {name}: points_into needs a u32 field")
                into = tuple(num(into[k]) for k in ("base", "stride", "lo", "hi"))
            count, stride = num(f.get("count", 1)), num(f.get("stride", n))
            for k in range(count):          # repeated records: off + k*stride
                off = num(f["off"]) + k * stride
                if off + n > len(buf):
                    raise ValueError(f"layout {name}: field at {off:#x} outside the {len(buf):#x}-byte buffer")
                if choices is not None:
                    buf[off: off + n] = (self.rng.choice(choices) & ((1 << (8 * n)) - 1)).to_bytes(n, "little")
                elif into is not None:
                    if f.get("nullable") and self.rng.randrange(4) == 0:
                        value = 0
                    else:
                        value = (into[0] + self.rng.randint(into[2], into[3]) * into[1]) & 0xFFFFFFFF
                    struct.pack_into("<I", buf, off, value)
                elif ty == "ptr":
                    if f.get("nullable") and self.rng.randrange(4) == 0:
                        value = 0
                    else:
                        value = self.alloc(self.fill(t.size, t.fill), heap=t.heap) + num(f.get("bias", 0))
                    struct.pack_into("<I", buf, off, value)
                elif ty == "f32":
                    struct.pack_into("<f", buf, off, self.scalar(t))
                elif ty == "f64":
                    struct.pack_into("<d", buf, off, self.scalar(t))
                else:
                    buf[off: off + n] = (self.scalar(t) & ((1 << (8 * n)) - 1)).to_bytes(n, "little")

    def value(self, a: Arg):
        """Return ('int', u32) | ('f32', float) | ('f64', float)."""
        t = a.t
        if t.kind == "rec":
            return ("int", (t.base + self.rng.randint(int(t.lo), int(t.hi)) * t.stride) & 0xFFFFFFFF)
        if t.kind == "ptr":
            if t.nullable and self.rng.randrange(4) == 0:
                return ("int", 0)
            return ("int", self.alloc(self.fill(t.size, t.fill), heap=t.heap) + t.bias)
        v = self.scalar(t)
        if t.kind in ("f32", "f64"):
            return (t.kind, v)
        return ("int", v & 0xFFFFFFFF)


def _input_value(g: CaseGen, a: Arg, input_roots: dict):
    """Generate one input, resolving cross-argument input types.

    ``vecpos`` is deliberately resolved here rather than by corr=: it is a scalar argument,
    so it must be part of the argument stream before the stack image is built. Its source is the
    already-generated object input named by the type; parse() binds its record size and vector-field
    offsets from that object's msvcvec fill.
    """
    t = a.t
    if t.kind != "vecpos":
        return g.value(a)
    root = input_roots.get(t.ref)
    if root is None:
        raise ValueError(f"vecpos source {t.ref!r} has not been generated")
    data = next((buf for base, buf in reversed(g.buffers) if base == root), None)
    if data is None:
        raise ValueError(f"vecpos source {t.ref} ({root:#x}) is not the base of a generated input buffer")
    first = struct.unpack_from("<I", data, t.vec_first)[0]
    last = struct.unpack_from("<I", data, t.vec_last)[0]
    if first == 0:
        if last != 0:
            raise ValueError("msvcvec state has a null first pointer but a nonzero last pointer")
        return ("int", 0)
    if last < first or (last - first) % t.vec_record:
        raise ValueError("msvcvec first/last are not record-aligned vector bounds")
    count = (last - first) // t.vec_record
    if count == 0:
        index = 0                     # insertion at the (possibly allocated) empty end
    else:
        mode = g.rng.randrange(4)      # insertion positions: both ends, just before the tail, interior
        if mode == 0:
            index = 0
        elif mode == 1:
            index = count
        elif mode == 2:
            index = count - 1
        else:
            index = g.rng.randint(0, count)
    return ("int", (first + index * t.vec_record) & 0xFFFFFFFF)


class _InputImage:
    """The generated input buffers as one lazy-copy-on-write memory image for corr= rules."""

    def __init__(self, buffers):
        self.items = list(buffers)

    def _locate(self, addr: int, width: int):
        for i in range(len(self.items) - 1, -1, -1):   # later overlapping input writes win
            base, data = self.items[i]
            if base <= addr and addr + width <= base + len(data):
                return i, addr - base
        raise ValueError(f"corr address {addr:#x} is outside the generated inputs")

    def read(self, addr: int, width: int) -> bytes:
        i, off = self._locate(addr, width)
        return bytes(self.items[i][1][off:off + width])

    def write(self, addr: int, data: bytes) -> None:
        i, off = self._locate(addr, len(data))
        base, old = self.items[i]
        if not isinstance(old, bytearray):
            old = bytearray(old)
            self.items[i] = (base, old)
        old[off:off + len(data)] = data

    def flush_into(self, buffers) -> None:
        for i, (base, data) in enumerate(self.items):
            if isinstance(data, bytearray):
                buffers[i] = (base, bytes(data))


class _NullCorrPath(Exception):
    """A corr path element is unreachable because a validly nullable input pointer is null."""


def _corr_path_address(path, image: _InputImage, roots: dict, index: int = 0) -> int:
    try:
        cur = int(path.root, 0)                       # an absolute generated-memory address
    except ValueError:
        if path.root not in roots:
            raise ValueError(f"corr path root {path.root!r} is not an input register or argument") from None
        cur = roots[path.root] & 0xFFFFFFFF           # input roots are values (usually pointers)
        if cur == 0:
            raise _NullCorrPath
    for step in path.steps:
        if step == "*":
            cur = struct.unpack("<I", image.read(cur, 4))[0]
            if cur == 0:
                raise _NullCorrPath
        elif step == "#":
            cur = (cur + index * path.stride) & 0xFFFFFFFF
        else:
            cur = (cur + step) & 0xFFFFFFFF
    return cur


def _apply_correlations(g: CaseGen, spec: Spec, roots: dict) -> None:
    """Apply corr= post-generation rules to one case's input image.

    The independent generator still allocates every declared input first (so allocation order and
    hidden-input behaviour stay unchanged); these rules then overwrite the declared target bytes.
    Rule order is significant, exactly as written in the spec.
    """
    if not spec.corr:
        return
    image = _InputImage(g.buffers)
    for rule in spec.corr:
        for k in range(rule.target.count):
            sk = 0 if rule.source.count == 1 else k
            try:
                target = _corr_path_address(rule.target, image, roots, k)
                source = _corr_path_address(rule.source, image, roots, sk)
            except _NullCorrPath:
                continue       # a nullable object is absent in this case; leave the independent draws
            if rule.op in ("copy", "copy_always"):
                if rule.op == "copy_always" or g.rng.randrange(2):
                    image.write(target, image.read(source, rule.width))
            elif rule.op == "nonzero_if":
                source_value = struct.unpack("<I", image.read(source, 4))[0]
                if source_value == 0:
                    image.write(target, bytes(rule.width))
            elif rule.op in ("const_if_zero", "const_if_nonzero"):
                source_value = int.from_bytes(image.read(source, rule.width), "little")
                if (source_value == 0) == (rule.op == "const_if_zero"):
                    image.write(target, rule.value.to_bytes(rule.width, "little"))
            elif rule.op == "near_fixed":
                raw = image.read(source, 4)
                base = struct.unpack("<i", raw)[0] * rule.scale
                if not math.isfinite(base):
                    raise ValueError(f"corr near_fixed source at {source:#x} overflows a float")
                if rule.radius == 0 or g.rng.randrange(4) == 0:
                    value = base
                else:
                    value = base + g.rng.uniform(-rule.radius, rule.radius)
                try:
                    data = struct.pack("<f", value)
                except (OverflowError, struct.error):
                    try:
                        data = struct.pack("<f", base)
                    except (OverflowError, struct.error):
                        raise ValueError(f"corr near_fixed value at {target:#x} does not fit f32") from None
                image.write(target, data)
            elif rule.op in ("near", "near64"):
                width, fmt = (4, "<f") if rule.op == "near" else (8, "<d")
                raw = image.read(source, width)
                base = struct.unpack(fmt, raw)[0]
                if not math.isfinite(base):
                    raise ValueError(f"corr {rule.op} source at {source:#x} is not a finite float")
                if rule.radius == 0 or g.rng.randrange(4) == 0:
                    value = base
                else:
                    value = base + g.rng.uniform(-rule.radius, rule.radius)
                try:
                    data = struct.pack(fmt, value)
                except (OverflowError, struct.error):
                    data = raw
                image.write(target, data)
            else:
                raise ValueError(f"unknown corr operation {rule.op!r}")
    image.flush_into(g.buffers)


class _Buf(bytes):
    """Layout bytes plus the offsets of its "self" fields (patched with the buffer address on
    alloc); com_pin carries the pinned state of a com=<iface>{k=v} fill to CaseGen.com_pins."""
    def __new__(cls, data, refs=(), com_pin=None):
        obj = super().__new__(cls, bytes(data))
        obj.self_refs = list(refs)
        obj.com_pin = dict(com_pin) if com_pin else None
        return obj


def _push(vals) -> bytes:
    out = b""
    for kind, v in vals:
        if kind == "int":
            out += struct.pack("<I", v)
        elif kind == "f32":
            out += struct.pack("<f", v)
        else:
            out += struct.pack("<d", v)
    return out


# ---------------------------------------------------------------- comparison
def _close(a: float, b: float, tol: float) -> bool:
    if a == b:
        return True
    return tol > 0 and abs(a - b) <= tol * max(1.0, abs(a), abs(b))


def _float_bits(raw: bytes, width: int = 8) -> bytes:
    if width == 8:
        return raw
    value = struct.unpack("<d", raw)[0]
    try:
        return struct.pack("<f", value)
    except OverflowError:
        return struct.pack("<f", float("-inf") if value < 0 else float("inf"))


def _float_equal(a: bytes, b: bytes, tol: float, width: int = 8) -> bool:
    a, b = _float_bits(a, width), _float_bits(b, width)
    if a == b:
        return True
    if tol == 0:
        return False
    fmt = "<f" if width == 4 else "<d"
    left, right = struct.unpack(fmt, a)[0], struct.unpack(fmt, b)[0]
    if (left == 0 and right == 0) or not math.isfinite(left) or not math.isfinite(right):
        return False
    return _close(left, right, tol)


def _double_extended(raw: bytes) -> bytes:
    """Exact x87 extended representation of a binary64 encoding."""
    bits = struct.unpack("<Q", raw)[0]
    sign, exponent, fraction = bits >> 63, (bits >> 52) & 0x7FF, bits & ((1 << 52) - 1)
    if exponent == 0x7FF:
        extended_exponent, significand = 0x7FFF, (1 << 63) | (fraction << 11)
    elif exponent:
        extended_exponent, significand = exponent - 1023 + 16383, (1 << 63) | (fraction << 11)
    elif fraction:
        shift = 64 - fraction.bit_length()
        extended_exponent, significand = 15372 - shift, fraction << shift
    else:
        extended_exponent, significand = 0, 0
    return struct.pack("<QH", significand, (sign << 15) | extended_exponent)


def _f32(x: float) -> float:
    try:
        return struct.unpack("<f", struct.pack("<f", x))[0]
    except OverflowError:
        return x


def _fmt(b8: bytes) -> str:
    """Show an 8-byte slot as hex plus its plausible float/int readings."""
    d = struct.unpack("<d", b8)[0]
    f0, f1 = struct.unpack("<ff", b8)
    i0, i1 = struct.unpack("<ii", b8)
    return f"{b8.hex()} (f64 {d:.9g} | f32 {f0:.7g},{f1:.7g} | i32 {i0},{i1})"


_MEMORY_EXEMPT: list[tuple[int, int]] | None = None


def _memory_exempt() -> list[tuple[int, int]]:
    """specs/memory_exempt.json: write-only bytes no game code reads (debugger notification data
    such as the CRT's __NLG_Destination, which holds a frame pointer); never compared. Evidence
    per range."""
    global _MEMORY_EXEMPT
    if _MEMORY_EXEMPT is None:
        path = Path(__file__).resolve().parent.parent / "specs" / "memory_exempt.json"
        try:
            ranges = json.loads(path.read_text()).get("ranges", [])
        except (OSError, ValueError):
            ranges = []
        out = []
        for r in ranges:
            if not r.get("evidence"):
                continue
            lo, hi = int(r["lo"], 16), int(r["hi"], 16)
            count = int(r.get("count", 1))
            stride = int(r.get("stride", "0"), 16) if isinstance(r.get("stride"), str) else int(r.get("stride", 0))
            if count < 1 or count > 4096 or hi < lo or (count > 1 and stride <= 0):
                continue
            out.extend((lo + k * stride, hi + k * stride) for k in range(count))
        _MEMORY_EXEMPT = out
    return _MEMORY_EXEMPT


def _mask_exempt(page: int, data: bytes) -> bytes:
    hits = [(max(lo, page), min(hi, page + PAGE)) for lo, hi in _memory_exempt() if lo < page + PAGE and hi > page]
    if not hits:
        return data
    buf = bytearray(data)
    for lo, hi in hits:
        buf[lo - page: hi - page] = bytes(hi - lo)
    return bytes(buf)


def caller_stack_difference(base: int, original: bytes, reconstruction: bytes, max_groups: int = 3) -> str:
    """The caller-owned stack mismatch with enough evidence to debug it: absolute address,
    original bytes and reconstruction bytes for the first differing runs. Up to eight bytes
    starting at each run are shown (including following context for a short run); +N is the
    full differing run."""
    n = max(len(original), len(reconstruction))
    groups = []
    k = 0
    while k < n:
        a = original[k] if k < len(original) else None
        b = reconstruction[k] if k < len(reconstruction) else None
        if a == b:
            k += 1
            continue
        lo = k
        while k < n:
            a = original[k] if k < len(original) else None
            b = reconstruction[k] if k < len(reconstruction) else None
            if a == b:
                break
            k += 1
        groups.append((lo, k))

    def shown(buf: bytes, lo: int, width: int) -> str:
        raw = buf[lo:lo + width]
        return raw.hex() if raw else "<missing>"

    parts = []
    for lo, hi in groups[:max_groups]:
        width = hi - lo
        show = 8                       # context around the differing byte(s), not just the run itself
        more = "..." if width > show else ""
        parts.append(f"at {base + lo:#010x} (run +{width:#x}): original {shown(original, lo, show)}{more} vs "
                     f"reconstruction {shown(reconstruction, lo, show)}{more}")
    hidden = len(groups) - min(len(groups), max_groups)
    if hidden:
        parts.append(f"{hidden} more differing run{'s' if hidden != 1 else ''}")
    if len(original) != len(reconstruction):
        parts.append(f"lengths original {len(original)} vs reconstruction {len(reconstruction)}")
    return "caller-owned stack memory differs: " + "; ".join(parts)


def _mask_stack_pointer_pair(pa: bytes, pb: bytes) -> tuple[bytes, bytes]:
    outa, outb = bytearray(pa), bytearray(pb)
    for o in range(0, min(len(outa), len(outb)) - 3, 4):
        va = struct.unpack_from("<I", outa, o)[0]
        vb = struct.unpack_from("<I", outb, o)[0]
        if not (STACK_LO <= va < STACK_LO + STACK_SIZE and STACK_LO <= vb < STACK_LO + STACK_SIZE):
            continue
        if va & 3 or vb & 3 or abs(va - vb) > PAGE:
            continue
        outa[o:o + 4] = outb[o:o + 4] = bytes(4)
    return bytes(outa), bytes(outb)


def dead_frame_pair(r: str, orig: "RunResult", va: int, recon: "RunResult", vb: int, floor: int | None = None) -> bool:
    """Both runs left an address of their own finished frames in ecx or edx (a C library routine's pointer
    to one of its locals): below the entry esp, so nothing there outlives the call, and the two frames are
    laid out differently. The register counterpart of _mask_stack_pointer_pair; eax is a return value."""
    lo = STACK_LO if STACK_LO <= orig.entry_esp <= STACK_LO + STACK_SIZE else floor
    return r in ("ecx", "edx") and lo is not None and lo <= va < orig.entry_esp and lo <= vb < recon.entry_esp


def compare_pages(a: dict[int, bytes], b: dict[int, bytes], pristine_of, tol: float,
                  frame_neutral: bool = False) -> list[str]:
    diffs = []
    for p in sorted(set(a) | set(b)):
        pa = _mask_exempt(p, a.get(p) or pristine_of(p))
        pb = _mask_exempt(p, b.get(p) or pristine_of(p))
        if pa == pb:
            continue
        if frame_neutral:
            pa, pb = _mask_stack_pointer_pair(pa, pb)
            if pa == pb:
                continue
        for o in range(0, PAGE, 8):
            qa, qb = pa[o: o + 8], pb[o: o + 8]
            if qa == qb:
                continue
            # Memory is untyped here. Reinterpreting arbitrary integers/pointers
            # as tiny floats used to hide changes whenever tol was enabled.
            # Tolerance is therefore restricted to explicit floating outputs.
            diffs.append(f"mem {p + o:#010x}: original {_fmt(qa)} vs reconstruction {_fmt(qb)}")
            if len(diffs) >= 8:
                return diffs
    return diffs


# ---------------------------------------------------------------- driver
def _ignored_flags(addr: int) -> set[str]:
    """specs/flag_exempt.json: regs-convention flags the oracle does not compare for one function
    (stack-address-dependent garbage from a compiled-C callee that no caller reads; lead evidence)."""
    path = Path(__file__).resolve().parent.parent / "specs" / "flag_exempt.json"
    try:
        entry = json.loads(path.read_text()).get(f"{addr:#010x}")
    except (OSError, ValueError):
        return set()
    if not entry or not entry.get("evidence"):
        return set()
    return {f for f in entry.get("flags", []) if f in FLAG_BITS}


def epilogue_stack_flags(gp4: Binary, addr: int, function_starts: set[int] | None = None,
                         max_insns: int = 20000, executed: "set[tuple[int, bool]] | frozenset | None" = None,
                         decoded: "dict[int, object] | None" = None) -> bool:
    """True when, on every path from `addr` to a `ret`, the last instruction that writes EFLAGS is an
    `add esp, imm` / `sub esp, imm` (the epilogue's frame release; `lea esp`/`mov esp`/`pop`/`ret`
    write no flags and are looked through). The arithmetic flags then derive from the stack
    address alone - an emulator artefact, not data - and the gate does not compare them.

    Conservative: any other flag writer, any call (the callee's flags), the caller's entry flags,
    a tail jump to another function, an indirect jump, or an undecodable byte on some path to a
    `ret` makes it False. Forward dataflow, state per instruction = "the flags come from an esp
    adjustment", meet = AND.

    executed: the branch directions one run of the original took. Only those are followed, so the answer
    is about that run; a conditional jump the run reached without a recorded direction makes it False.
    decoded: an instruction cache to share between calls."""
    import capstone
    from capstone import x86_const as C
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    starts = function_starts or set()
    state: dict[int, bool] = {}
    work = [(addr, False)]                 # entry: the flags are the caller's
    decoded = {} if decoded is None else decoded
    rets = 0
    while work:
        va, s = work.pop()
        if va in state and (state[va] is False or s is True):
            continue                       # no change (state only moves True -> False)
        state[va] = s if va not in state else (state[va] and s)
        if len(state) > max_insns:
            return False
        if va not in decoded:
            if not gp4.in_image(va):
                return False
            decoded[va] = next(md.disasm(gp4.read(va, 16), va), None)
        i = decoded[va]
        if i is None:
            return False
        s = state[va]
        mn = i.mnemonic
        try:
            _, wr = i.regs_access()
        except capstone.CsError:
            return False
        if mn == "call":
            s = False
        elif C.X86_REG_EFLAGS in wr:
            ops = i.operands
            s = (mn in ("add", "sub") and len(ops) == 2 and ops[0].type == C.X86_OP_REG
                 and ops[0].reg == C.X86_REG_ESP and ops[1].type == C.X86_OP_IMM)
        nxt = va + i.size
        imm = i.operands[0].imm if i.operands and i.operands[0].type == C.X86_OP_IMM else None
        if mn in ("ret", "retf"):
            if not s:
                return False
            rets += 1
        elif mn == "jmp":
            if imm is None or (imm != addr and imm in starts):
                return False               # indirect or tail jump: the flags come from elsewhere
            work.append((imm, s))
        elif mn.startswith("j") or mn.startswith("loop"):
            if imm is None:
                return False
            ways = [(d, t) for d, t in ((True, imm), (False, nxt)) if executed is None or (va, d) in executed]
            if not ways:
                return False
            work += [(t, s) for _d, t in ways]
        elif mn in ("int3", "hlt", "ud2"):
            continue                       # the path never returns
        else:
            if nxt in starts and nxt != addr:
                return False               # falls into another function
            work.append((nxt, s))
    return rets > 0


def flags_not_compared(gp4: Binary, addr: int, compared: set[str] | frozenset,
                       function_starts: set[int] | None = None) -> tuple[set[str], str | None]:
    """The flags the oracle skips for `addr` and the warning that says why: specs/flag_exempt.json,
    plus every flag when epilogue_stack_flags holds and some compared flag was left. One rule for
    the emu gate (differential) and the capture replay (gp4re.capture.replay_differential)."""
    ignored = _ignored_flags(addr)
    if not (set(compared) - ignored) or not epilogue_stack_flags(gp4, addr, function_starts):
        return ignored, None
    dropped = sorted(set(compared) - ignored)
    return ignored | set(FLAG_BITS), (
        f"flags not compared ({', '.join(dropped)}): on every exit path the original's last flag "
        f"writer is the epilogue's esp adjustment (add/sub esp, imm), so they depend only on the "
        f"stack address")


_PATH_FLAGS: dict[tuple, bool] = {}
_PATH_DECODED: dict[tuple, dict] = {}


def path_flags_ignored(gp4: Binary, addr: int, orig, compared, ignored: set[str],
                       function_starts: set[int] | None = None) -> set[str]:
    """The flags to skip for one case: `ignored`, plus all of them when on the path this run of the
    original took the last flag writer is the epilogue's esp adjustment (epilogue_stack_flags with the
    executed directions). For functions where only some exits end that way; every other path still
    has its flags compared."""
    if not (set(compared) - ignored):
        return ignored
    path = frozenset(orig.branches)
    key = (id(gp4), addr, path)
    if key not in _PATH_FLAGS:
        _PATH_FLAGS[key] = epilogue_stack_flags(gp4, addr, function_starts, executed=path,
                                                decoded=_PATH_DECODED.setdefault((id(gp4), addr), {}))
    return ignored | set(FLAG_BITS) if _PATH_FLAGS[key] else ignored


def _heavy(addr: int) -> dict | None:
    """specs/heavy.json: lead-proven fixed-work functions (every loop count a constant, inputs
    only data) whose single run is too long for the default case count: run `cases` cases and
    `ni_cases` hidden-input checks instead (lead evidence required). `ni_cases` 0 skips the
    hidden-input variation runs entirely, including the new-path checks: only for routines whose
    evidence shows no register, flag or stack input is read at all (every input is declared,
    varied data), since each variation is a full run of the routine."""
    path = Path(__file__).resolve().parent.parent / "specs" / "heavy.json"
    try:
        entry = json.loads(path.read_text()).get(f"{addr:#010x}")
    except (OSError, ValueError):
        return None
    if not entry or not entry.get("evidence") or int(entry.get("cases", 0)) < 1:
        return None
    return entry


def _stubcall_evidence(addr: int) -> dict[int, str]:
    """specs/stubcalls.json: lead-approved callee stubs for one target. The model is strong -
    the callee's instructions do not run - so a spec cannot use it without target/callee evidence."""
    path = Path(__file__).resolve().parent.parent / "specs" / "stubcalls.json"
    try:
        entries = json.loads(path.read_text()).get(f"{addr:#010x}", {})
    except (OSError, ValueError):
        return {}
    out = {}
    for callee, entry in entries.items():
        try:
            ca = int(callee, 16)
        except ValueError:
            continue
        if isinstance(entry, dict) and entry.get("evidence"):
            out[ca] = entry["evidence"]
    return out

SKIP_PROBE_WALL = 120.0   # s: comparison run of an emu=skip spec (cases that avoid the skipped API)

_CONSTANTS: list[tuple[int, int]] | None = None


def _is_constant(addr: int) -> bool:
    """specs/constants.json: never-written data ranges that fuzzing must not overwrite."""
    global _CONSTANTS
    if _CONSTANTS is None:
        path = Path(__file__).resolve().parent.parent / "specs" / "constants.json"
        try:
            ranges = json.loads(path.read_text()).get("ranges", [])
            _CONSTANTS = [(int(r["lo"], 16), int(r["hi"], 16)) for r in ranges if r.get("evidence")]
        except (OSError, ValueError, KeyError):
            _CONSTANTS = []
    return any(lo <= addr < hi for lo, hi in _CONSTANTS)


_RUNTIME_STATE: list[tuple[int, int]] | None = None


def _is_runtime_state(addr: int) -> bool:
    """specs/runtime_state.json: runtime-initialised CRT/D3DX state that is not game input.

    The list only affects the unvaried-input diagnostic: these bytes still hold their real
    initialised values and are never a licence for fuzzing to overwrite them.
    """
    global _RUNTIME_STATE
    if _RUNTIME_STATE is None:
        path = Path(__file__).resolve().parent.parent / "specs" / "runtime_state.json"
        try:
            ranges = json.loads(path.read_text()).get("ranges", [])
            _RUNTIME_STATE = [(int(r["lo"], 16), int(r["hi"], 16)) for r in ranges if r.get("evidence")]
        except (OSError, ValueError, KeyError, TypeError):
            _RUNTIME_STATE = []
    return any(lo <= addr < hi for lo, hi in _RUNTIME_STATE)


def _is_unvaried_exempt(addr: int) -> bool:
    """Bytes the unvaried-input warning must not name: runtime state or lead-proven constants."""
    return _is_constant(addr) or _is_runtime_state(addr)


def obligation_entry(addr: int) -> dict:
    """specs/coverage_obligations.json: paths only a game mode reaches (e.g. network play), computed
    by tools/mode_obligations.py. Not dead code: left out of the coverage threshold but reported as
    open on every verdict and accept."""
    path = Path(__file__).resolve().parent.parent / "specs" / "coverage_obligations.json"
    if not path.exists():
        return {}
    entry = json.loads(path.read_text()).get(f"{addr:#010x}") or {}
    if entry and not str(entry.get("evidence", "")).strip():
        raise ValueError(f"coverage obligation for {addr:#010x} has no evidence")
    return entry


WAIVER_COLUMNS = ("function", "block_start", "faulting_address", "kind", "reason", "date", "by")
WAIVER_KINDS = ("fault", "dead")
DEAD_PROOF_MIN_CHARS = 24
_HEX_REF = re.compile(r"\b0x[0-9a-fA-F]+\b")


def _hex_value(value: str, key: str, line: int) -> int:
    try:
        return int(value, 16)
    except ValueError:
        raise ValueError(f"specs/coverage_waivers.tsv line {line}: {key} {value!r} is not hexadecimal") from None


def _coverage_waiver_rows() -> list[dict]:
    """Every row of specs/coverage_waivers.tsv, schema-checked. The file is small and global-schema
    errors must fail closed even when the row names another function."""
    path = Path(__file__).resolve().parent.parent / "specs" / "coverage_waivers.tsv"
    if not path.exists():
        return []
    out = []
    for n, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        if not line.strip() or line.startswith("#"):
            continue
        cols = line.split("\t")
        if tuple(c.strip() for c in cols) == WAIVER_COLUMNS:
            continue
        if len(cols) != len(WAIVER_COLUMNS) or not all(c.strip() for c in cols):
            raise ValueError(f"specs/coverage_waivers.tsv line {n}: needs {len(WAIVER_COLUMNS)} non-empty "
                             f"tab-separated columns {WAIVER_COLUMNS}")
        row = dict(zip(WAIVER_COLUMNS, (c.strip() for c in cols)))
        if row["kind"] not in WAIVER_KINDS:
            raise ValueError(f"specs/coverage_waivers.tsv line {n}: kind {row['kind']!r} must be "
                             f"one of {WAIVER_KINDS}")
        if row["kind"] == "dead" and (len(row["reason"]) < DEAD_PROOF_MIN_CHARS
                                   or not _HEX_REF.search(row["reason"])):
            raise ValueError(f"specs/coverage_waivers.tsv line {n}: a dead waiver needs a proof reason "
                             f"with instruction addresses, not just a label or an address")
        row["function_addr"] = _hex_value(row["function"], "function", n)
        va, sep, direction = row["block_start"].partition(":")
        if sep and direction not in ("taken", "fallthrough"):
            raise ValueError(f"specs/coverage_waivers.tsv line {n}: block_start {row['block_start']!r} must be "
                             f"<va>, <va>:taken or <va>:fallthrough")
        block_va = _hex_value(va, "block_start", n)
        row["direction"] = (block_va, direction == "taken") if sep else None
        row["block_start"] = None if sep else block_va
        row["faulting_address"] = _hex_value(row["faulting_address"], "faulting_address", n)
        out.append(row)
    return out


def validate_coverage_waivers() -> None:
    """Schema-check specs/coverage_waivers.tsv (used by the lint gate as well as coverage)."""
    _coverage_waiver_rows()


def coverage_waivers(addr: int) -> list[dict]:
    """specs/coverage_waivers.tsv (lead file; owner decision 2026-12-11): target-body blocks reachable
    only on paths where the ORIGINAL then faults (kind=fault), plus lead-proven dead blocks and
    directions (kind=dead, owner ruling 2026-12-19). The coverage gate drops only those blocks of
    that function and reports the waiver in the verdict. Workers never write it.
    block_start may also be "<va>:taken" or "<va>:fallthrough": that direction of the conditional
    branch at <va> (which must be one of the function's conditional branches, checked by
    check_waiver_directions) is waived like a lead-proven dead direction; such rows carry
    "direction": (va, taken) and block_start None."""
    return [row for row in _coverage_waiver_rows() if row["function_addr"] == addr]


def waiver_label(w: dict) -> str:
    """'0x004d4b5f:taken' for a direction waiver, '0x004d29f5' for a block waiver."""
    if w["direction"] is None:
        return f"{w['block_start']:#010x}"
    va, taken = w["direction"]
    return f"{va:#010x}:{'taken' if taken else 'fallthrough'}"


def check_waiver_directions(addr: int, cov: "Coverage") -> None:
    """A direction waiver must name a conditional branch of the function (cov.branches)."""
    for w in coverage_waivers(addr):
        if w["direction"] is not None and w["direction"][0] not in cov.branches:
            raise ValueError(f"specs/coverage_waivers.tsv: {addr:#010x} waives {waiver_label(w)}, but "
                             f"{w['direction'][0]:#010x} is not a conditional branch of the function")


def _exemption_entry(addr: int) -> dict:
    """Lead-proven dead paths (specs/coverage_exempt.json) plus the mode obligations: both leave the
    coverage threshold; only the exemptions are claimed dead."""
    path = Path(__file__).resolve().parent.parent / "specs" / "coverage_exempt.json"
    entry = {}
    if path.exists():
        entry = json.loads(path.read_text()).get(f"{addr:#010x}") or {}
        if entry and not str(entry.get("evidence", "")).strip():
            raise ValueError(f"coverage exemption for {addr:#010x} has no evidence")
    rows = coverage_waivers(addr)
    waived = [f"{w['block_start']:#010x}" for w in rows if w["direction"] is None]
    if waived:                                       # lead waivers: blocks after which the original faults
        entry = {**entry, "blocks": list(entry.get("blocks", [])) + waived}
    waived_dirs = [waiver_label(w) for w in rows if w["direction"] is not None]
    if waived_dirs:                                  # lead waivers: directions after which the original faults
        entry = {**entry, "branches": list(entry.get("branches", [])) + waived_dirs}
    ob = obligation_entry(addr)
    if ob:
        entry = {**entry, "blocks": list(entry.get("blocks", [])) + list(ob.get("blocks", [])),
                 "branches": list(entry.get("branches", [])) + list(ob.get("branches", []))}
    return entry


def _coverage_exemptions(addr: int) -> set[int]:
    """Lead-proven dead blocks (specs/coverage_exempt.json); each entry carries its proof."""
    return {int(b, 16) for b in _exemption_entry(addr).get("blocks", [])}


def _dead_directions(addr: int) -> set[tuple[int, bool]]:
    """Lead-proven dead branch directions, e.g. "0x00418c9e:taken"."""
    out = set()
    for d in _exemption_entry(addr).get("branches", []):
        va, _, direction = d.partition(":")
        if direction not in ("taken", "fallthrough"):
            raise ValueError(f"bad exempt branch direction {d!r}")
        out.add((int(va, 16), direction == "taken"))
    return out


def _byte_ranges(addresses: set[int]) -> list[tuple[int, int]]:
    out: list[tuple[int, int]] = []
    for a in sorted(addresses):
        if out and out[-1][0] + out[-1][1] == a:
            out[-1] = (out[-1][0], out[-1][1] + 1)
        else:
            out.append((a, 1))
    return out


# Hand-written code (R1 asm core; R3 GP3-heritage Watcom-style C/asm): its callers may rely on
# registers surviving a call, unlike VC6-compiled code (progress/regions.json).
ASM_REGIONS = [(0x401000, 0x446160), (0x510000, 0x560000)]


def differential(gp4: Binary, dll: Binary, rec: Impl, spec: Spec, *, fpucw: int, globals_info: list[int] | None = None,
                 cases: int | None = None, function_starts: set[int] | None = None,
                 _wall: float | None = None, original_only: bool = False) -> dict:
    """original_only (gp4re work probe): run only the original on the spec's cases - validity,
    invalid-input sites, hidden inputs, coverage - with no reconstruction run or comparison."""
    m = Machine(gp4, dll, fpucw=spec.fpucw if spec.fpucw is not None else fpucw,
                function_starts=function_starts)
    m.stubs.com.failures = spec.comfail
    from .config import oracle
    if spec.stubcalls:
        bad = [a for a in spec.stubcalls
               if not any(sec.executable and sec.in_scope and sec.va <= a < sec.end for sec in gp4.sections)]
        if bad:
            return {"gate": "emu", "status": "fail",
                    "reason": "stubcall addresses outside GP4's in-scope executable sections: " +
                              ",".join(f"{a:#x}" for a in bad)}
        unapproved = [a for a in spec.stubcalls if a not in _stubcall_evidence(rec.addr)]
        if unapproved:
            return {"gate": "emu", "status": "fail",
                    "reason": "stubcall needs lead evidence in specs/stubcalls.json for this target/callee: " +
                              ",".join(f"{a:#x}" for a in unapproved)}
    try:
        models = calleemodel.load(rec.addr, spec.models) if spec.models else {}
    except calleemodel.ModelError as e:
        return {"gate": "emu", "status": "fail", "reason": str(e)}
    init_problems = m.run_init(list(oracle("init_calls")))
    if init_problems:
        return {"gate": "emu", "status": "fail", "reason": "initialization failed", "problems": init_problems}
    m.stub_returns.update((a, 0) for a in spec.stubcalls)
    m.modelled_stubcalls.update(spec.stubcalls)
    m.callee_models.update(models)
    m.stop_calls = spec.stop
    m.stubs.alloc_fail = spec.allocfail
    m.stubs.alloc_fail_pin = spec.allocfail_at
    m.stubs.env_pin = spec.env
    m.stack_fill = spec.stackfill
    m.stubs.file_rules = FileRules(spec.files) if spec.files else None
    if spec.emu_skip and not original_only:
        # A runtime-only exception still runs the comparison on every case that never reaches
        # the unmodelled API: a mismatch (or hidden input) there fails the function; cases the
        # original cannot finish (external, fault, timeout) leave it pending the in-game check.
        import dataclasses
        probe = differential(gp4, dll, rec, dataclasses.replace(spec, emu_skip=None), fpucw=fpucw,
                             globals_info=globals_info, cases=min(cases or spec.cases, 64),
                             function_starts=function_starts, _wall=SKIP_PROBE_WALL)
        if probe.get("status") == "fail":
            return probe
        # The skip explains only cases that stop at an unmodelled API. A probe case where the
        # original itself faults or runs out of instructions means the spec's inputs are invalid,
        # so nothing was compared on it: the skip must not turn that into accepted-runtime.
        stuck = {k: v for k, v in (probe.get("invalid_reasons") or {}).items() if not k.startswith("external")}
        if stuck:
            return {"gate": "emu", "status": "fail",
                    "reason": "emu=skip, but the original also faults or times out on probe cases the skip does not "
                              f"explain ({stuck}; sites {probe.get('invalid_sites')}): fix the input domain so the "
                              "original only stops at the unmodelled API",
                    "probe": {k: probe.get(k) for k in ("passed", "invalid", "invalid_reasons", "invalid_sites")}}
        note = ({"note": "every probe case passed: the skip is unnecessary - remove it for a full T1 run"}
                if probe.get("status") == "pass" else {})
        return {"gate": "emu", "status": "skipped", "reason": spec.emu_skip, **note,
                "probe": {k: probe.get(k) for k in ("passed", "invalid", "invalid_reasons", "reason")}}
    narrow_unchecked: list[str] = []
    if spec.ret == "void" and spec.conv != "regs":   # eax not compared: no direct caller may read it
        from .retwidth import check as _retwidth
        starts = sorted(function_starts or ())
        import bisect
        def _owner(va):
            k = bisect.bisect_right(starts, va) - 1
            return starts[k] if k >= 0 else None
        violations, _ = _retwidth(gp4, rec.addr, 0, _owner)
        if violations:
            return {"gate": "emu", "status": "fail",
                    "reason": "return type void, but a caller of the original reads eax after the call: declare "
                              "the return (i32/u32, or u8/u16 when only al/ax is read)", "callers": violations[:6]}
    if spec.ret in NARROW_RET:     # only al/ax compared: every direct caller must ignore the rest of eax
        from .retwidth import check as _retwidth
        starts = sorted(function_starts or ())
        import bisect
        def _owner(va):
            k = bisect.bisect_right(starts, va) - 1
            return starts[k] if k >= 0 else None
        violations, narrow_unchecked = _retwidth(gp4, rec.addr, 1 if spec.ret in ("u8", "i8") else 2, _owner)
        if violations:
            return {"gate": "emu", "status": "fail",
                    "reason": f"return type {spec.ret} compares only {NARROW_RET[spec.ret][1]}, but a caller of the "
                              f"original reads more of eax: declare i32/u32", "callers": violations[:6]}
    # Caller liveness (C6, gp4re/liveness.py): what some caller reads after the call decides which
    # registers and flags are compared (and which scratch registers the hook restores). It replaces
    # the asm-caller ecx/edx refusal: a live ecx/edx is compared, after the hook's restore of the ones
    # the original provably keeps.
    from . import liveness as _live
    cmp_set = _live.gate_set(gp4, rec.addr, spec)
    try:
        cov = target_coverage(gp4, rec.addr, function_starts)
    except (ValueError, SystemExit) as e:
        return {"gate": "emu", "status": "inconclusive", "reason": f"coverage unavailable: {e}"}
    exempt = (_coverage_exemptions(rec.addr) | cov.traps) & cov.blocks
    if exempt:
        starts = sorted(cov.blocks)
        def _block_of(va):
            prior = [b for b in starts if b <= va]
            return prior[-1] if prior else None
        dead_branches = {va for va in list(cov.branches) + list(cov.conds) if _block_of(va) in exempt}
        cov = Coverage(cov.insns, cov.blocks - exempt, cov.branches, cov.constants, cov.conds)
    m.coverage = cov
    n = spec.cases if cases is None else cases
    if n < 1:
        return {"gate": "emu", "status": "fail", "reason": "case count must be positive"}
    limit = max(n, int(oracle("max_cases")))
    phase2_budget = float(oracle("time_budget_s"))   # the extra coverage search; starts after the n cases
    heavy = _heavy(rec.addr)
    if heavy:                                       # lead-listed fixed-work routine: few long cases
        n = limit = int(heavy["cases"])
    deadline = None
    exclude = [(STACK_LO, STACK_LO + STACK_SIZE), (REGS_ADDR & ~0xFFFF, (REGS_ADDR & ~0xFFFF) + 0x10000),
               (TRAP, TRAP + TRAP_SIZE)]
    pristine = {}
    for a, sz in m.regions:
        pristine[a] = (sz, m.pristine.get(a))

    baseline_pages: dict[int, bytes] = {}

    def pristine_of(p):
        if p in baseline_pages:
            return baseline_pages[p]
        for a, (sz, data) in pristine.items():
            if a <= p < a + sz:
                return data[p - a: p - a + PAGE] if data is not None else _ZERO_PAGE
        return bytes(PAGE)

    ret_float = spec.ret in ("f32", "f64")
    n_st_out = 1 if ret_float else len(spec.st_outputs)
    capture_flags = spec.conv == "regs" or bool(cmp_set.flags)
    passed = invalid = 0
    invalid_reasons: dict[str, int] = {}
    invalid_sites: dict[str, int] = {}
    invalid_hotspots: dict[str, str] = {}
    invalid_hotspot_data: dict[str, dict] = {}
    invalid_call_tails: dict[str, list] = {}
    hotspot_acc: dict[str, dict[str, dict[int, int]]] = {}
    warnings: set[str] = set()
    if narrow_unchecked:
        warnings.add(f"return type {spec.ret}: {len(narrow_unchecked)} caller path(s) could not be checked statically "
                     f"(e.g. {narrow_unchecked[0]})")
    if spec.stubcalls:
        warnings.add("stubcall=" + "+".join(f"{a:#x}" for a in spec.stubcalls) +
                     ": callee instructions are not run; the oracle checks the call sequence under the spec's "
                     "register-preserving, no-memory-effect model")
    if spec.models:
        warnings.add("model=" + "+".join(f"{a:#x}" for a in spec.models) +
                     ": these callees are not run; the oracle compares their declared inputs and all memory at each "
                     "call and returns seeded outcomes (specs/callee_models.json)")
    if heavy:
        if int(heavy.get("ni_cases", 1)) == 0:
            warnings.add(f"heavy fixed-work routine: {n} cases, hidden-input checks skipped (specs/heavy.json "
                         "evidence: no register/flag/stack inputs)")
        else:
            warnings.add(f"heavy fixed-work routine: {n} cases, {heavy.get('ni_cases', 1)} hidden-input checks (specs/heavy.json)")
    seen_blocks: set[int] = set()
    seen_branches: set[tuple[int, bool]] = set()
    check_waiver_directions(rec.addr, cov)
    dead_dirs = {d for d in _dead_directions(rec.addr) if d[0] in cov.branches or d[0] in cov.conds}
    seen_branches |= dead_dirs
    if exempt:   # directions into, or branches inside, lead-proven dead blocks are not obligations
        for va, (taken, fall) in cov.branches.items():
            for direction, target in ((True, taken), (False, fall)):
                if va in dead_branches or target in exempt:
                    seen_branches.add((va, direction))
        for va in cov.conds:
            if va in dead_branches:
                seen_branches |= {(va, True), (va, False)}
    ignored_flags, epi_warning = flags_not_compared(gp4, rec.addr, cmp_set.flags, function_starts)
    if epi_warning:
        warnings.add(epi_warning)
    ni_checked = 0
    ni_target = max(0, int(oracle("ni_cases")))
    ni_skip = False
    if heavy:
        # ni_cases 0 (lead-proven, evidence required): the routine reads no register, flag or
        # stack input at all - every input is declared, varied data - so the hidden-input
        # variation runs (each a full run of a fixed-work routine) are skipped entirely.
        ni_raw = int(heavy.get("ni_cases", 1))
        ni_target = max(0, ni_raw)
        ni_skip = ni_raw == 0
    varied: set[int] = set()
    m.data_reads = set()
    attempted = 0
    import_models: dict[str, int] = {}   # modelled import calls made by passing cases (gp4re/stubs.py)

    n_points = len(cov.branches) + len(cov.conds)     # branches plus branchless conditionals

    def coverage_ok():
        return (len(seen_blocks) / len(cov.blocks) >= float(oracle("min_block_coverage")) and
                (not n_points or len(seen_branches) / (2 * n_points) >= float(oracle("min_branch_coverage"))))

    try:
        wall_cap = float(oracle("max_wall_s"))
    except KeyError:
        wall_cap = 300.0
    wall_cap = max(wall_cap, float(getattr(spec, "wall", 0) or 0))   # spec wall=<s> for heavy routines
    if _wall is not None:
        wall_cap = _wall
    started = time.monotonic()

    def run_timeout_ms() -> int:
        # emu_start's wall timeout keeps one corrupted case (for example a wild pointer
        # overwriting its own return path) inside the gate's overall wall budget.
        remaining = wall_cap - (time.monotonic() - started)
        return max(1, int(remaining * 1000))

    for i in range(limit):
        if i >= n:
            if deadline is None:   # measured from here so a loaded machine still searches as long
                deadline = time.monotonic() + phase2_budget
            if coverage_ok() or time.monotonic() >= deadline:
                break
        if time.monotonic() - started > wall_cap:
            return {"gate": "emu", "status": "inconclusive", "cases": attempted, "passed": passed, "invalid": invalid,
                    "invalid_reasons": invalid_reasons, "invalid_sites": invalid_sites,
                    "reason": f"emulation exceeded {wall_cap:.0f}s wall clock (likely an unbounded loop on generated "
                              f"inputs): bound the loop counts/pointers with a layout; a fixed-work routine whose "
                              f"loop counts are all constants (a table sweep) instead needs a specs/heavy.json "
                              f"entry with evidence - say so in the deferral needs"}
        attempted += 1
        seed = (spec.seed * 1_000_003 + rec.addr * 7919 + i) & 0xFFFFFFFF
        g = CaseGen(spec, seed, heap_base=m.stubs.floor)
        m.stubs.seed = seed   # modelled imports: identical state for the original and reconstruction runs
        if i >= n:
            g.constants = cov.constants
        flags = 0x202
        input_roots = {}
        if spec.conv == "regs":
            regs, st_in, desc, stack_vals = {}, [], {}, []
            for a in spec.args:
                if a.t.kind == "rel":   # tied to an earlier register: ref + k*stride
                    kind, v = "int", (regs[a.t.ref] + g.rng.randint(int(a.t.lo), int(a.t.hi)) * a.t.stride) & 0xFFFFFFFF
                else:
                    kind, v = _input_value(g, a, input_roots)
                if a.reg.startswith("st"):
                    continue   # load the sorted contiguous stack below
                input_roots[a.reg] = (v & 0xFFFFFFFF) if kind == "int" else struct.unpack("<I", struct.pack("<f", v))[0]
                if a.reg.startswith("arg"):
                    stack_vals.append((kind, v))
                elif a.reg in FLAG_BITS:
                    flags = (flags & ~(1 << FLAG_BITS[a.reg])) | ((v & 1) << FLAG_BITS[a.reg])
                else:
                    regs[a.reg] = input_roots[a.reg]
                desc[a.reg] = v if kind != "int" else hex(v)
            for a in spec.st_inputs:
                kind, v = g.value(a)
                st_in.append(float(v))
                desc[a.reg] = v
            stack_o = _push(stack_vals)
        else:
            vals = []
            for k, a in enumerate(spec.args):
                if a.t.kind == "rel":   # tied to an earlier argument: ref + k*stride
                    if a.t.ref not in input_roots:
                        return {"gate": "emu", "status": "inconclusive",
                                "reason": f"invalid input relation: {a.t.ref!r} has not been generated"}
                    kind, v = "int", (input_roots[a.t.ref] + g.rng.randint(int(a.t.lo), int(a.t.hi)) * a.t.stride) & 0xFFFFFFFF
                else:
                    kind, v = _input_value(g, a, input_roots)
                vals.append((kind, v))
                input_roots[f"arg{k}"] = (v & 0xFFFFFFFF) if kind == "int" else struct.unpack("<I", struct.pack("<f", v))[0]
            desc = {f"arg{k}": (hex(v) if kind == "int" else v) for k, (kind, v) in enumerate(vals)}
            regs = {}
            stack_vals = list(vals)
            if spec.conv == "thiscall":
                regs["ecx"] = stack_vals.pop(0)[1]
            elif spec.conv == "fastcall":
                for r in ("ecx", "edx"):
                    if stack_vals and stack_vals[0][0] == "int":
                        regs[r] = stack_vals.pop(0)[1]
            input_roots.update(regs)
            stack_o = _push(stack_vals)
            st_in = []
        if spec.globals.startswith("fuzz"):
            fuzz_part, _, layout_part = spec.globals.partition("+layout=")
        else:
            fuzz_part, layout_part = "", spec.globals[len("layout="):] if spec.globals.startswith("layout=") else ""
        if spec.globals.startswith("fuzz") and globals_info:
            kind = fuzz_part.split(":", 1)[1] if ":" in fuzz_part else "f32"
            for gaddr in globals_info:
                if _is_constant(gaddr):   # lead-proven constant tables keep their image values
                    continue
                v = g.scalar(ArgType(kind))
                data = struct.pack("<I", v & 0xFFFFFFFF) if kind == "i32" else struct.pack({"f32": "<f", "f64": "<d"}[kind], v)
                g.buffers.append((gaddr, data))
        if layout_part:
            from .input_layouts import global_buffers
            try:
                for layout_name in layout_part.split("+"):   # applied after any fuzz: later fields win on overlap
                    g.buffers.extend(global_buffers(g, layout_name, gp4, regs=regs))
            except (ValueError, KeyError, OSError, struct.error) as e:
                return {"gate": "emu", "status": "inconclusive", "reason": f"invalid global input layout: {e}"}
        if spec.gfields:   # inline fixed-address fields (spec gfields=): applied last, so they win on overlap
            from .spec import _width
            for addr, count, stride, t in spec.gfields:
                for k in range(count):
                    a = addr + k * stride
                    sec = gp4.section_of(a)
                    if not sec or not sec.in_scope or not sec.writable or a + _width(t) > sec.end:
                        return {"gate": "emu", "status": "inconclusive",
                                "reason": f"gfields address {a:#x} is outside GP4's writable in-scope data"}
                    kind, v = g.value(Arg(t))
                    if kind == "f32":
                        data = struct.pack("<f", v)
                    elif kind == "f64":
                        data = struct.pack("<d", v)
                    else:
                        data = (v & 0xFFFFFFFF).to_bytes(4, "little")[: _width(t)]
                    g.buffers.append((a, data))
        try:
            _apply_correlations(g, spec, input_roots)
        except (ValueError, struct.error) as e:
            return {"gate": "emu", "status": "inconclusive", "reason": f"invalid input correlation: {e}"}
        bufs = list(g.buffers)
        m.stubs.input_blocks = dict(g.heap_blocks)   # reset() adopts them anew for every run of this case
        for a, data in bufs:
            varied.update(range(a, a + len(data)))

        def load_inputs():
            for a, data in bufs:
                m.uc.mem_write(a, data)
                m.mark_dirty(a, len(data))

        # ---- original
        m.stubs.com.pinned = dict(g.com_pins)   # com=<iface>{k=v} pins this case's object state
        m.reset()
        load_inputs()
        baseline_pages = m.snapshot_dirty(exclude)
        m.trace_original = True
        orig = m.call(rec.addr, regs=regs, stack=stack_o, st_in=st_in, n_st_out=n_st_out,
                      capture_flags=capture_flags, maxinsn=spec.maxinsn, input_flags=flags,
                      timeout_ms=run_timeout_ms())
        if orig.status != "ok":
            invalid += 1
            key = orig.status + (": " + orig.detail if orig.status == "external" else "")
            invalid_reasons[key] = invalid_reasons.get(key, 0) + 1
            if orig.status in ("fault", "timeout"):   # where the ORIGINAL stopped: points at the callee to bound
                site_key = f"{orig.status}@{orig.site:#010x}"
                invalid_sites[site_key] = invalid_sites.get(site_key, 0) + 1
                if orig.stub_log and len(invalid_call_tails.setdefault(site_key, [])) < 2:
                    invalid_call_tails[site_key].append([repr(x)[:180] for x in orig.stub_log[-5:]])
                if orig.status == "timeout" and orig.hotspots:
                    agg = hotspot_acc.setdefault(site_key, {"eip": {}, "fn": {}})
                    for key, rows in (("eip", orig.hot_eips), ("fn", orig.hot_funcs)):
                        for a, n in rows:
                            agg[key][a] = agg[key].get(a, 0) + n
                    payload = _hotspot_payload(agg["eip"], agg["fn"])
                    invalid_hotspot_data[site_key] = payload
                    invalid_hotspots[site_key] = _format_hotspot_payload(payload)
            if invalid >= 8 and invalid >= passed:
                break   # PASS needs every case valid: stop early, report the invalid-input reasons
            continue
        orig.dirty = m.snapshot_dirty(exclude)
        if orig.st_depth != n_st_out:
            return _fail(rec, i, desc, f"x87 output contract declares {n_st_out} values but original returns {orig.st_depth}", passed, invalid)
        if spec.conv == "regs" and orig.fpucw != m.fpucw:
            return {"gate": "emu", "status": "inconclusive", "reason": "original changes x87 control word, unsupported by gp4::Regs",
                    "case": i, "passed": passed, "invalid": invalid,
                    "fpucw_in": hex(m.fpucw), "fpucw_out": hex(orig.fpucw)}
        new_path = bool(set(orig.blocks) - seen_blocks) or bool(set(orig.branches) - seen_branches)
        seen_blocks.update(orig.blocks)
        seen_branches.update(orig.branches)

        # Missing inputs are tested on the ORIGINAL, independently of whether
        # the reconstruction happens to repeat the same fixed-canary result: on the
        # first ni_cases valid cases and on every case that reaches new code (bounded),
        # so an input read only on a rare path (an early exit returning eax) is found too.
        # A heavy entry with ni_cases 0 is the lead's proof that no such input exists:
        # the variation runs (each a full fixed-work sweep) are skipped for it entirely.
        if not ni_skip and (ni_checked < ni_target or (new_path and ni_checked < ni_target + 48)):
            entry = {r: regs.get(r, CANARY[r]) for r in GPRS}
            declared_flags = {a.reg for a in spec.args if a.reg in FLAG_BITS}
            noise_rng = random.Random(seed ^ 0x4E494348)
            variations = [(r, {**regs, r: noise_rng.getrandbits(32)}, flags, None)
                          for r in GPRS if r not in regs]
            variations += [(o, regs, flags ^ (1 << bit), None)
                           for o, bit in FLAG_BITS.items() if o not in declared_flags]
            variations.append(("undeclared stack", regs, flags, noise_rng.randbytes(4 * PAGE)))
            for label, vregs, vflags, noise in variations:
                m.reset()
                load_inputs()
                variant = m.call(rec.addr, regs=vregs, stack=stack_o, st_in=st_in, n_st_out=n_st_out,
                                 capture_flags=capture_flags, maxinsn=spec.maxinsn,
                                 input_flags=vflags, stack_noise=noise, timeout_ms=run_timeout_ms())
                if variant.status != "ok":
                    return _fail(rec, i, desc, f"hidden input {label}: varying it makes original {variant.status}: {variant.detail}", passed, invalid)
                variant.dirty = m.snapshot_dirty(exclude)
                ventry = {r: vregs.get(r, CANARY[r]) for r in GPRS}
                dependencies = _ni_problems(orig, variant, spec, entry, ventry, flags, vflags, cmp_set)
                dependencies += compare_pages(orig.dirty, variant.dirty, pristine_of, 0)
                calls_differ = first_difference(orig.stub_log, variant.stub_log)
                if calls_differ:
                    dependencies.append(calls_differ)
                if dependencies:
                    return _fail(rec, i, desc, f"hidden input {label}: " + "; ".join(dependencies[:8]), passed, invalid)
            ni_checked += 1
        all_set = cmp_set
        if spec.models:
            def again():
                m.reset()
                load_inputs()
                return m.call(rec.addr, regs=regs, stack=stack_o, st_in=st_in, n_st_out=n_st_out,
                              capture_flags=capture_flags, maxinsn=spec.maxinsn, input_flags=flags,
                              timeout_ms=run_timeout_ms())
            missed, cmp_set = contract_check(m, orig, again, exclude, pristine_of, cmp_set)
            if missed:
                return _fail(rec, i, desc, CONTRACT + missed, passed, invalid)
        if original_only:
            passed += 1
            cmp_set = all_set
            continue

        # ---- reconstruction
        m.reset()
        load_inputs()
        m.trace_original = False
        if spec.conv == "regs":
            block = bytearray(REGS_SIZE)
            for k, r in enumerate(GPRS):
                struct.pack_into("<I", block, 4 * k, regs.get(r, CANARY[r]))
            struct.pack_into("<I", block, 0x1C, flags)
            for k, v in enumerate(st_in):
                struct.pack_into("<d", block, 0x20 + 8 * k, v)
                block[0x68 + 10 * k: 0x72 + 10 * k] = _double_extended(struct.pack("<d", v))
            struct.pack_into("<ii", block, 0x60, len(st_in), len(spec.st_outputs))
            struct.pack_into("<II", block, 0x108, (1 << len(st_in)) - 1, 0)   # st_xin_mask, st_xout_mask
            m.uc.mem_write(REGS_ADDR, bytes(block))
            m.dirty.add(REGS_ADDR & ~(PAGE - 1))
            # __cdecl(gp4::Regs*, arg0, ...): the arguments at the original's addresses, Regs* below them
            recon = m.call(rec.impl, regs={}, stack=struct.pack("<I", REGS_ADDR) + stack_o, st_in=[], n_st_out=0,
                           capture_flags=False, maxinsn=spec.maxinsn * 16, input_flags=flags,
                           esp_at=orig.entry_esp - 4 if stack_o else None, timeout_ms=run_timeout_ms())
            # a stopped run ends with its entry registers, whatever the body had put in Regs by then
            out_block = bytes(block) if recon.stopped else bytes(m.uc.mem_read(REGS_ADDR, REGS_SIZE))
        else:
            recon = m.call(rec.impl, regs=regs, stack=stack_o, st_in=[], n_st_out=n_st_out,
                           capture_flags=bool(cmp_set.flags), maxinsn=spec.maxinsn * 16, input_flags=flags,
                           timeout_ms=run_timeout_ms())
            for r in cmp_set.restore:       # the hook puts back the scratch registers the original keeps
                recon.regs[r] = regs.get(r, CANARY[r])
        if recon.status != "ok":
            failed = _fail(rec, i, desc, f"reconstruction {recon.status}: {recon.detail}", passed, invalid)
            failed["input_dump"] = generated_input_dump(bufs, input_roots)
            failed["import_trace"] = import_trace_dump(orig.stub_trace, recon.stub_trace)
            return failed
        recon.dirty = m.snapshot_dirty(exclude)

        # ---- compare
        problems = [STOP_DIFFERS] if orig.stopped != recon.stopped else []
        case_flags = path_flags_ignored(gp4, rec.addr, orig, cmp_set.flags, ignored_flags, function_starts)
        if len(case_flags) > len(ignored_flags):
            warnings.add("flags not compared in the cases whose exit path ends with the epilogue's esp adjustment "
                         "(add/sub esp, imm): they depend only on the stack address there")
        if spec.conv == "regs":
            for k, r in enumerate(GPRS):
                rv = struct.unpack_from("<I", out_block, 4 * k)[0]
                bits = cmp_set.regs.get(r, 0)        # live bits only: no caller reads the rest
                if (rv ^ orig.regs[r]) & bits and not dead_frame_pair(r, orig, orig.regs[r], recon, rv):
                    problems.append(f"{r}: original {orig.regs[r]:#010x} vs reconstruction {rv:#010x}"
                                    + ("" if bits == 0xFFFFFFFF else f" (live bits {bits:#010x})"))
            xout_mask = struct.unpack_from("<I", out_block, 0x10C)[0]
            for k, o in enumerate(spec.st_outputs):
                if (xout_mask >> k) & 1:      # reconstruction returned the full 80-bit value
                    ext = out_block[0xB8 + 10 * k: 0xC2 + 10 * k]
                    if ext != orig.st_extended[k]:
                        problems.append(f"{o}: original 80-bit {orig.st_extended[k][::-1].hex()} "
                                        f"({orig.st[k]!r}) vs reconstruction {ext[::-1].hex()}")
                    continue
                if orig.st_extended[k] != _double_extended(orig.st_bits[k]):
                    return {"gate": "emu", "status": "inconclusive",
                            "reason": f"original {o} is an 80-bit value a double cannot hold: return it with "
                                      f"gp4::x87::set_out_st(r, {k}, Ext)",
                            "case": i, "inputs": desc, "passed": passed, "invalid": invalid,
                            "st_extended": [v.hex() for v in orig.st_extended], "st_binary64": [v.hex() for v in orig.st_bits]}
                raw = out_block[0x20 + 8 * k: 0x28 + 8 * k]
                rv = struct.unpack("<d", raw)[0]
                if not _float_equal(orig.st_bits[k], raw, spec.tol):
                    problems.append(f"{o}: original {orig.st[k]!r} vs reconstruction {rv!r}")
            rflags = struct.unpack_from("<I", out_block, 0x1C)[0]
            for o, bit in FLAG_BITS.items():
                if o in case_flags or o not in cmp_set.flags:   # no caller reads it
                    continue
                if ((orig.flags >> bit) & 1) != ((rflags >> bit) & 1):
                    problems.append(f"{o}: original {(orig.flags >> bit) & 1} vs reconstruction {(rflags >> bit) & 1}")
        elif spec.ret in ("i32", "u32"):
            if orig.regs["eax"] != recon.regs["eax"]:
                problems.append(f"return eax: original {orig.regs['eax']:#010x} vs reconstruction {recon.regs['eax']:#010x}")
        elif spec.ret in NARROW_RET:
            mask, reg = NARROW_RET[spec.ret]
            if orig.regs["eax"] & mask != recon.regs["eax"] & mask:
                problems.append(f"return {reg}: original {orig.regs['eax'] & mask:#x} vs reconstruction "
                                f"{recon.regs['eax'] & mask:#x}")
        elif spec.ret == "i64":
            if (orig.regs["eax"], orig.regs["edx"]) != (recon.regs["eax"], recon.regs["edx"]):
                problems.append("return edx:eax differs")
        elif ret_float:
            a, b = orig.st[0], recon.st[0]
            equal = (orig.st_extended[0] == recon.st_extended[0] if spec.tol == 0 else
                     _float_equal(orig.st_bits[0], recon.st_bits[0], spec.tol, 4 if spec.ret == "f32" else 8))
            if not equal:
                problems.append(f"return st0: original {a!r} vs reconstruction {b!r}")
        if spec.conv != "regs":
            if orig.st_depth != recon.st_depth:
                problems.append(f"x87 stack depth: original {orig.st_depth} vs reconstruction {recon.st_depth}")
            if orig.fpucw != recon.fpucw:
                problems.append(f"x87 control word: original {orig.fpucw:#x} vs reconstruction {recon.fpucw:#x}")
            for r in ("ebx", "esi", "edi", "ebp"):
                if orig.regs[r] != recon.regs[r]:
                    problems.append(f"callee-saved {r}: original {orig.regs[r]:#010x} vs reconstruction {recon.regs[r]:#010x}")
            for r in ("eax", "ecx", "edx"):   # scratch bits some caller reads after the call (C6)
                bits = cmp_set.regs.get(r, 0)
                if (orig.regs[r] ^ recon.regs[r]) & bits and not dead_frame_pair(r, orig, orig.regs[r], recon, recon.regs[r]):
                    problems.append(f"{r} (read by a caller, live bits {bits:#010x}"
                                    + (", restored by the hook" if r in cmp_set.restore else "")
                                    + f"): original {orig.regs[r]:#010x} vs reconstruction {recon.regs[r]:#010x}")
            for o, bit in FLAG_BITS.items():
                if o in cmp_set.flags and o not in case_flags and ((orig.flags ^ recon.flags) >> bit) & 1:
                    problems.append(f"{o} (read by a caller): original {(orig.flags >> bit) & 1} vs reconstruction "
                                    f"{(recon.flags >> bit) & 1}")
        if orig.stopped:
            pass                                      # no return, so nothing popped
        elif spec.conv == "regs" and (stack_o or spec.pop):
            if orig.stack_delta != spec.pop:
                problems.append(f"stack balance: the original pops {orig.stack_delta} bytes but the spec declares "
                                f"pop={spec.pop}")
            if recon.stack_delta != 0:
                problems.append(f"stack balance: the reconstruction must be __cdecl (ESP delta {recon.stack_delta})")
        elif orig.stack_delta != recon.stack_delta:
            problems.append(f"stack balance: original ESP delta {orig.stack_delta} vs reconstruction {recon.stack_delta}")
        if spec.conv == "regs":
            # The C wrapper has one extra stack argument below the original's
            # caller-owned interval; compare the same absolute live addresses.
            live_recon = bytes(m.uc.mem_read(orig.esp, len(orig.caller_stack)))
        else:
            live_recon = recon.caller_stack
        dead = cmp_set.dead(spec)                    # its own incoming arguments, which no caller reads again
        if orig.caller_stack[dead:] != live_recon[dead:]:
            problems.append(caller_stack_difference(orig.esp + dead, orig.caller_stack[dead:], live_recon[dead:]))
        problems += compare_pages(orig.dirty, recon.dirty, pristine_of, spec.tol, frame_neutral=True)
        calls_differ = first_difference(orig.stub_log, recon.stub_log)
        if calls_differ:
            problems.insert(0, calls_differ)
        elif spec.models:
            reads_differ = model_reads_difference(orig.model_reads, recon.model_reads)
            if reads_differ:
                problems.insert(0, reads_differ)
        if problems:
            failed = _fail(rec, i, desc, "; ".join(problems[:12]), passed, invalid)
            failed["input_dump"] = generated_input_dump(bufs, input_roots)
            failed["import_trace"] = import_trace_dump(orig.stub_trace, recon.stub_trace)
            return failed
        cmp_set = all_set
        for call_entry in orig.stub_log:
            import_models[call_entry[0]] = import_models.get(call_entry[0], 0) + 1
        passed += 1

    status = "pass" if passed and invalid == 0 and coverage_ok() and ni_checked >= min(ni_target, passed) else "inconclusive"
    if passed == 0:
        status = "inconclusive"
    if original_only:
        status = "probe"
    unvaried_bytes = {a for a in m.data_reads - varied if not _is_unvaried_exempt(a)}
    unvaried = _byte_ranges(unvaried_bytes)
    if unvaried:
        total = sum(n for _, n in unvaried)
        shown = ", ".join(f"{a:#010x}+{n}" for a, n in unvaried[:8]) + (" ..." if len(unvaried) > 8 else "")
        warnings.add(f"unvaried data inputs: {total} bytes of game data read by the original were never varied "
                     f"({shown}); the pass rests on their static values - state needs a layout, constant tables are fine")
    coverage = {"blocks_hit": len(seen_blocks), "blocks_total": len(cov.blocks),
                "block_fraction": len(seen_blocks) / len(cov.blocks),
                "branch_directions_hit": len(seen_branches), "branch_directions_total": 2 * n_points,
                "branch_fraction": len(seen_branches) / (2 * n_points) if n_points else 1.0,
                "missing_blocks": [hex(a) for a in sorted(cov.blocks - seen_blocks)][:20],
                "missing_branch_directions": [f"{va:#x}:{'taken' if taken else 'fallthrough'}"
                                              for va in sorted(set(cov.branches) | set(cov.conds))
                                              for taken in (False, True) if (va, taken) not in seen_branches][:20],
                **({"exempt_blocks": [hex(a) for a in sorted(exempt)]} if exempt else {}),
                **({"exempt_branches": [f"{va:#x}:{'taken' if t else 'fallthrough'}" for va, t in sorted(dead_dirs)]}
                   if dead_dirs else {})}
    return {"gate": "emu", "status": status, "cases": attempted, "requested_cases": n,
            "passed": passed, "invalid": invalid, "coverage": coverage, "ni_checked": ni_checked,
            "invalid_reasons": invalid_reasons, "invalid_sites": invalid_sites,
            "invalid_hotspots": invalid_hotspots, "invalid_hotspot_data": invalid_hotspot_data,
            **({"invalid_call_tails": invalid_call_tails} if invalid_call_tails else {}),
            "warnings": sorted(warnings), "fs_ok": m.fs_ok,
            "unvaried_inputs": [[hex(a), n] for a, n in unvaried],
            **({"import_models": import_models} if import_models else {}),
            **({"reason": "insufficient target-body coverage"} if not coverage_ok() else {}),
            "_seen": {"blocks": sorted(seen_blocks & cov.blocks), "branches": sorted(seen_branches),
                      "n_blocks": len(cov.blocks), "n_points": n_points}}


def _ni_problems(base: RunResult, variant: RunResult, spec: Spec, entry: dict, ventry: dict,
                 flags: int, vflags: int, cmp_set=None) -> list[str]:
    problems = []
    if cmp_set is not None:
        regs_cmp, flags_cmp = cmp_set.regs, cmp_set.flags
    elif spec.conv == "regs":                    # no liveness set: the pre-C6 fixed sets
        regs_cmp, flags_cmp = {r: 0xFFFFFFFF for r in GPRS}, set(FLAG_BITS)
    else:
        regs_cmp, flags_cmp = {}, set()
    if spec.conv == "regs":
        for r in GPRS:
            bits = regs_cmp.get(r, 0)
            # A preserved register (or the part of it the original leaves alone) may naturally
            # reflect its changed entry value; a value computed from another omitted input may not.
            through = ~((base.regs[r] ^ entry[r]) | (variant.regs[r] ^ ventry[r]))
            if (base.regs[r] ^ variant.regs[r]) & bits & ~through:
                problems.append(f"output {r} changes")
        for o, bit in FLAG_BITS.items():
            if o not in flags_cmp:
                continue
            a, b = (base.flags >> bit) & 1, (variant.flags >> bit) & 1
            if a == ((flags >> bit) & 1) and b == ((vflags >> bit) & 1):
                continue
            if a != b:
                problems.append(f"output {o} changes")
    else:
        ret_regs = ("eax", "edx") if spec.ret == "i64" else (("eax",) if spec.ret in ("i32", "u32") else ())
        for r in ret_regs:
            if base.regs[r] != variant.regs[r] and not (base.stopped and variant.stopped):   # stopped: no return value
                problems.append(f"return {r} changes")
        if spec.ret in NARROW_RET:
            mask, reg = NARROW_RET[spec.ret]
            if base.regs["eax"] & mask != variant.regs["eax"] & mask and not (base.stopped and variant.stopped):
                problems.append(f"return {reg} changes")
        for r in ("ebx", "esi", "edi", "ebp"):
            if base.regs[r] == entry[r] and variant.regs[r] == ventry[r]:
                continue
            if base.regs[r] != variant.regs[r]:
                problems.append(f"callee-saved {r} changes")
        for r in ("eax", "ecx", "edx"):          # live scratch bits (C6) are outputs too
            bits = regs_cmp.get(r, 0)
            through = ~((base.regs[r] ^ entry[r]) | (variant.regs[r] ^ ventry[r]))
            if (base.regs[r] ^ variant.regs[r]) & bits & ~through:
                problems.append(f"live {r} changes")
        for o, bit in FLAG_BITS.items():
            if o in flags_cmp and base.flags is not None and variant.flags is not None:
                a, b = (base.flags >> bit) & 1, (variant.flags >> bit) & 1
                if not (a == ((flags >> bit) & 1) and b == ((vflags >> bit) & 1)) and a != b:
                    problems.append(f"live {o} changes")
    for k, (a, b) in enumerate(zip(base.st_extended, variant.st_extended)):
        if a != b:
            problems.append(f"output st{k} changes")
    if base.stack_delta != variant.stack_delta:
        problems.append("stack balance changes")
    if base.st_depth != variant.st_depth or base.fpucw != variant.fpucw:
        problems.append("x87 state changes")
    if len(base.caller_stack) == len(variant.caller_stack):
        dead = 0 if cmp_set is None else cmp_set.dead(spec)
        for k, (a, b) in enumerate(zip(base.caller_stack, variant.caller_stack)):
            if k < dead:
                continue
            changed = (a != base.caller_stack_before[k] or b != variant.caller_stack_before[k])
            if changed and a != b:
                problems.append(f"caller-stack effect at +{k:#x} changes")
                break
    return problems


def _hex_input_rows(base: int, data: bytes, width: int = 0x100) -> list[str]:
    """A compact hex/dword dump of one generated input buffer (full-output diagnostics)."""
    shown = data[:width]
    rows = []
    for off in range(0, len(shown), 16):
        chunk = shown[off:off + 16]
        raw = " ".join(f"{b:02x}" for b in chunk)
        words = []
        for k in range(0, len(chunk) - len(chunk) % 4, 4):
            words.append(f"{struct.unpack_from('<I', chunk, k)[0]:08x}")
        rows.append(f"+{off:04x} {raw:<47}  {' '.join(words)}")
    if len(data) > width:
        rows.append(f"... {len(data) - width:#x} more bytes")
    return rows


def generated_input_dump(buffers: list[tuple[int, bytes]], roots: dict,
                         max_buffers: int = 8, width: int = 0x100) -> list[str]:
    """Label and dump the generated memory of the failing case.

    The normal case line prints only scalar input values. Workers debugging renderer/object
    mismatches need the actual generated fields (vector states, mode bytes, nested records),
    so the full try output carries a bounded dump. It is diagnostic data only: no comparison
    or verdict reads it.
    """
    labels = {}
    for name, value in (roots or {}).items():
        for k, (base, data) in enumerate(buffers):
            if base <= value < base + max(len(data), 1):
                labels.setdefault(k, []).append(f"{name}={value:#010x}" + ("" if value == base else f" (base+{value - base:#x})"))
    out = []
    for k, (base, data) in enumerate(buffers[:max_buffers]):
        where = ("heap input" if HEAP_BASE <= base < HEAP_BASE + HEAP_SIZE else
                 "generated input" if SCRATCH <= base else "game-data input")
        label = " [" + ", ".join(labels.get(k, [])) + "]" if labels.get(k) else ""
        out.append(f"{where} {base:#010x}, {len(data):#x} bytes{label}")
        out += _hex_input_rows(base, bytes(data), width)
    if len(buffers) > max_buffers:
        out.append(f"... {len(buffers) - max_buffers} more generated buffers")
    return out


def _trace_value(v) -> str:
    return repr(v) if isinstance(v, str) else f"{v:#x}"


def _trace_entry(k: int, entry: tuple) -> str:
    name, args, result = entry
    text = f"#{k} {name}(" + ", ".join(_trace_value(v) for v in args) + ")"
    return text + (" -> <callback>" if result is None else f" -> {result:#010x}")


def import_trace_dump(original: list[tuple], reconstruction: list[tuple], radius: int = 3) -> list[str]:
    """The compared import calls with their modelled results, centred on the first difference."""
    if not original and not reconstruction:
        return []
    first = None
    for k, (a, b) in enumerate(zip(original, reconstruction)):
        if a[:2] != b[:2]:
            first = k
            break
    if first is None and len(original) != len(reconstruction):
        first = min(len(original), len(reconstruction))
    if first is None:
        lo = max(0, len(original) - radius)
        windows = (("original", original, lo), ("reconstruction", reconstruction, lo))
    else:
        lo = max(0, first - 1)
        windows = (("original", original, lo), ("reconstruction", reconstruction, lo))
    out = []
    for label, rows, start in windows:
        end = min(len(rows), (first + radius) if first is not None else len(rows))
        out.append(f"{label} import trace" + (f" from #{start}" if start else ""))
        out += [_trace_entry(k, rows[k]) for k in range(start, end)]
        if end < len(rows):
            out.append(f"... {len(rows) - end} later {label} import calls")
    return out


def _fail(rec: Impl, case: int, desc: dict, why: str, passed: int, invalid: int) -> dict:
    return {"gate": "emu", "status": "fail", "case": case, "inputs": desc, "mismatch": why,
            "passed_before_failure": passed, "invalid": invalid}
