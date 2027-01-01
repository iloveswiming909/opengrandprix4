"""Calling-convention / test-input spec carried by every reconstruction.

Grammar (whitespace-insensitive)::

    spec    := conv "(" [arg ("," arg)*] ")" "->" ret [";" opt]*
    conv    := cdecl | stdcall | thiscall | fastcall | regs
    arg     := type                       # stack/ecx/edx args for compiled conventions
             | reg ":" type               # regs convention: eax..ebp, st0..st7, arithmetic flags
    type    := i32 | u32 | i16 | u16 | i8 | u8 | f32 | f64 [ "[" lo ".." hi "]" ]
             | ptr "[" size "]" ["+" bias] [":" fill ["@heap"]]   # nptr[...]: null in ~1/4 of cases;
                                                      # +bias: the value points bias bytes into the buffer;
                                                      # @heap: the block belongs to the modelled process heap
             | rec "[" base "," stride "," lo ".." hi "]"   # base + k*stride, k in lo..hi
             | vecpos "[" (argN | reg) "]"               # insertion cursor of an earlier msvcvec input
    fill    := f32 | f64 | i32 | bytes | zero | layout=<name> | com=<Interface>   # gp4re/com.py
             | com=<Interface>{key=int,...}   # pins state keys; int|int is a per-case choice
             | "{" ["*bytes" ","] field ("," field)* "}"     # inline buffer, unlisted bytes zero
             | bink                                 # a coherent public BINK header (gp4re/stubs.py)
             | msvcvec "[" record=...,first=...,last=...,end=...,size=lo..hi,spare=lo..hi "]"
                                                      # MSVC _First/_Last/_End vector state
    field   := off ["*" count ["/" stride]] ":" type          # e.g. {8:ptr[0x40]:bytes, 0xc:u32[0..15]}
    ret     := void | i32 | u32 | u8 | i8 | u16 | i16 | f32 | f64 | i64 | "(" out ("," out)* ")" | "()"
               # u8/i8 compare al only, u16/i16 ax only (compiled bool/char/short returns that leave
               # the upper eax bits undefined); the emu gate fails them if any direct caller of the
               # original reads eax beyond that width (gp4re/retwidth.py)
    out     := eax|ebx|ecx|edx|esi|edi|ebp|st0..st7|cf|pf|af|zf|sf|of
    opt     := tol=<float> | cases=<n> | fpucw=<hex> | globals=keep|fuzz:<f32|f64|i32>|[fuzz:<k>+]layout=<name>[+<name>...]
             | emu=skip:<reason> | maxinsn=<n> | seed=<n> | env=<pin>[+<pin>] (dsound:usable, tick:wide; messages, mouse, noqpc, throw: gp4re/winstubs.py)
             | stubcall=0x<addr>[+0x<addr>...]   # direct no-argument callee(s) return at once in both runs;
               # only with lead evidence in specs/stubcalls.json for this target/callee pair: an output-only
               # bridge/initialiser whose GPRs survive the call, with the memory effects the spec preloads
               # or the target never reads stated in the source comment
             | model=0x<addr>[+0x<addr>...]      # callee(s) that cannot run in the emulator (menu runner,
               # link wait): both runs get seeded outcomes of the contract in specs/callee_models.json and
               # their inputs are compared at each call (gp4re/calleemodel.py)
             | comfail=off[:<Method>[+<Method>...]]   # no injected COM failures (for the named methods
               # only, e.g. off:IDirect3DDevice8::CreateVertexBuffer or off:CreateVertexBuffer): for code that ignores an HRESULT and would
               # crash on a failed call (a failure is then outside the domain the original survives)
             | comfail=fail:<Method>[+<Method>...]   # these always fail (both forms: off:A+B,fail:C): keeps a
               # case out of an expensive or unmodelled path behind a successful creation
             | allocfail=<n>   # in about half the cases one of the first n HeapAlloc calls of the case
               # returns 0 (allocfail=1: the first), so null-allocation branches are reachable; off by
               # default (production 1, wave 1 checkpoint)
             | allocfail=@<k>  # pinpoint: in about half the cases exactly the k-th HeapAlloc of the
               # case returns 0, every other allocation succeeds (same stream as allocfail=<n>)
             | allocfail=@<k>,@<k>...  # list: in about half the cases one index of the list, chosen
               # uniformly from the case seed (same stream), is the one HeapAlloc that returns 0
             | allocfail=<size>#<n>  # by size: in about half the cases one of the first n HeapAlloc calls of
               # exactly <size> bytes returns 0 (allocfail=0xb30#3), whatever else the path allocates before
             | stackfill=<byte>   # what uninitialised locals hold in every case (default: a byte per case,
               # 0 in a quarter of them). Only for a function that reads one as an unterminated string
               # or an index: say in the source comment which bytes the original never writes
             | files={<glob>[!]:<content>, ...}   # contents of the files the function opens, instead of
               # random bytes: buf[N]:{off:type,...} | text[lo..hi]{tok|tok} | empty | <name> of
               # specs/files/<name>.json; `!`: opens and reads never fail (gp4re/filedata.py)
             | gfields={addr:type, addr*count/stride:type, ...}   # fixed-address game data, applied
               # after globals= (same field grammar as an inline buffer; addresses in writable data)
             | corr={path:op[path,...], ...}   # post-generation correlations between declared inputs;
               # see CorrPath below (copy/copy_always, nonzero_if, const_if_zero/nonzero, near/near64, near_fixed)

Examples::

    cdecl(ptr[0x60]:f64, f32) -> f32
    thiscall(ptr[0x200]:f32, i32[0..21]) -> void
    regs(edx:ptr[0x60]:f64) -> ()
    regs(esi:ptr[0x400]:layout=car, st0:f64[-1..1]) -> (eax, st0); tol=1e-9

For ``regs`` the reconstruction is ``void __cdecl fn(gp4::Regs* r)`` (see
include/gp4/gp4.h); for the others it has the stated C signature.
"""
from __future__ import annotations

import re
import math
from typing import NamedTuple
from dataclasses import dataclass, field

GPRS = ("eax", "ebx", "ecx", "edx", "esi", "edi", "ebp")
FLAG_BITS = {"cf": 0, "pf": 2, "af": 4, "zf": 6, "sf": 7, "of": 11}
ENV_PINS = ("dsound:usable", "tick:wide", "messages", "mouse", "noqpc", "throw")
INT_TYPES = {"i8": 1, "u8": 1, "i16": 2, "u16": 2, "i32": 4, "u32": 4}
CONVS = ("cdecl", "stdcall", "thiscall", "fastcall", "regs")


class SpecError(ValueError):
    pass


@dataclass
class ArgType:
    kind: str                # int name | f32 | f64 | ptr
    lo: float | None = None
    hi: float | None = None
    size: int = 0            # ptr buffer size
    fill: str = "bytes"      # ptr fill
    nullable: bool = False   # nptr: null in about a quarter of the cases
    base: int = 0            # rec[base,stride,lo..hi]: value = base + k*stride
    stride: int = 0
    ref: str = ""            # rel[input,stride,lo..hi]: value = <earlier input reg/arg> + k*stride
    choices: tuple = ()      # u32{a,b,c}: drawn from the set in about 3/4 of the cases
    exclusive: bool = False  # u32{=a,b,c}: drawn only from the set (indexes, pointers)
    bias: int = 0            # ptr[N]+B: the value is buffer + B (a count kept at ptr-4, a biased base)
    heap: bool = False       # ptr fill @heap: allocate in the modelled process heap, not scratch memory
    vec_record: int = 0    # vecpos: resolved from the referenced argument's msvcvec fill
    vec_first: int = 0
    vec_last: int = 0


@dataclass
class Arg:
    t: ArgType
    reg: str | None = None   # regs convention location (eax.. / st0..)


@dataclass(frozen=True)
class CorrPath:
    """A generated-input memory path used by corr=.

    The root is an absolute address (``0x501000``), an ordinal input (``arg0``) or a register.
    Steps are byte offsets (signed ints), the string ``"*"`` (dereference the dword at the
    current address) or the string ``"#"`` (add the rule element index times ``stride``).
    ``arg0+0x48*+0x88`` therefore means: take input arg0's value as a pointer, read the dword at
    pointer+0x48 (an array pointer), and name array+0x88. A ``#count/stride`` step repeats the
    path where written: ``...+0x88#3/0xa0`` walks array records, while ``0x501040#3/4*`` walks
    a table of pointers and dereferences entry k.
    """
    root: str
    steps: tuple = ()
    count: int = 1
    stride: int = 0


@dataclass(frozen=True)
class CorrRule:
    target: CorrPath
    op: str                 # copy | copy_always | nonzero_if | const_if_zero/nonzero | near | near64 | near_fixed
    source: CorrPath
    width: int = 4          # copy/nonzero_if width in bytes
    radius: float = 0.0     # near/near64/near_fixed maximum added delta
    scale: float = 1.0      # near_fixed float units per signed fixed-point unit
    value: int = 0            # const_if_zero/nonzero constant, masked to width


class SizeFail(NamedTuple):
    """allocfail=<size>#<n>: one of the first n HeapAlloc calls of exactly `size` bytes returns 0."""
    size: int
    n: int


@dataclass
class Spec:
    conv: str
    args: list[Arg]
    ret: str | None                 # compiled conventions
    outs: list[str] = field(default_factory=list)  # regs convention
    tol: float = 0.0
    cases: int = 200
    fpucw: int | None = None
    globals: str = "keep"
    emu_skip: str | None = None
    maxinsn: int = 4_000_000          # per run; raise with maxinsn=<n> for long legitimate loops
    stop: int = 0                     # a body that never returns: its run ends after this many modelled calls
    wall: int = 0                     # emu gate wall clock (s) for very heavy routines; 0 = config default
    seed: int = 0
    gfields: list = field(default_factory=list)   # [(addr, count, stride, ArgType)] from gfields={...}
    stackfill: int | None = None                  # stackfill=<byte>: every case's uninitialised locals hold it
    files: list = field(default_factory=list)     # [(glob, sure, content)] from files={...} (gp4re/filedata.py)
    corr: list = field(default_factory=list)      # [CorrRule] from corr={...}, applied after generation
    env: str = ""                               # env=<machine-state pins>, +-separated
    comfail: object = True                        # True, False (comfail=off) or the set of methods that always
                                                  # succeed; `!<Method>` in the set always fails
    allocfail: int = 0                            # allocfail=<n>: one of the first n HeapAllocs fails in ~half the cases
    allocfail_at: object = 0                      # allocfail=@<k>: exactly the k-th HeapAlloc fails in ~half the cases;
                                                  # allocfail=@<k>,@<k>...: a tuple, one of them fails in ~half;
                                                  # allocfail=<size>#<n>: a SizeFail
    pop: int = 0                                  # regs: bytes of stack arguments the routine pops (ret N)
    raw: str = ""
    replay: str = ""                              # [capture-replay patch] replay=<session>[+...]
    derive: int = 0                               # replay: derived entry states per session (0 = capture.DERIVE_MAX)
    replay_maxinsn: int = 0                       # replay: instruction budget per run on real states (0 = maxinsn)
    forward: tuple = (1, 1)                       # replay: (ticks, every) the parent runs forward when deriving
    stubcalls: tuple[int, ...] = ()                 # stubcall=0x<addr>[+0x<addr>...]: no-argument callees
    models: tuple[int, ...] = ()                    # model=0x<addr>[+0x<addr>...]: gp4re/calleemodel.py
                                                    # replaced by an immediate register-preserving return

    @property
    def stack_args(self) -> list[Arg]:
        """regs convention: arg0, arg1, ... are the dwords at [esp+4], [esp+8], ... on entry."""
        return [a for a in self.args if a.reg and a.reg.startswith("arg")]

    @property
    def st_inputs(self) -> list[Arg]:
        return sorted((a for a in self.args if a.reg and a.reg.startswith("st")), key=lambda a: a.reg)

    @property
    def st_outputs(self) -> list[str]:
        return sorted(o for o in self.outs if o.startswith("st"))


def _bound(text: str) -> float:
    """A range bound: decimal/float, or a hexadecimal integer such as 0x3fff or -0x80."""
    if re.fullmatch(r"[-+]?0[xX][0-9a-fA-F]+", text):
        return float(int(text, 16))
    try:
        return float(text)
    except ValueError:
        raise SpecError(f"bad range bound {text!r}") from None


def msvcvec_fill(fill: str) -> dict | None:
    """Parse and validate an ``msvcvec[...]`` pointer-buffer fill.

    The fill describes the MSVC6 vector triple `_First/_Last/_End` inside the object.
    ``size`` is the number of constructed records and ``spare`` the number of unconstructed
    record slots after them; capacity is their sum. Capacity zero is the null empty vector
    (all three pointers zero), while positive capacity allocates exactly that many record
    bytes in the modelled heap. ``elements`` chooses the backing fill (bytes by default).
    """
    if not fill.startswith("msvcvec"):
        return None
    m = re.fullmatch(r"msvcvec\[(.*)\]", fill, re.S)
    if not m:
        raise SpecError("msvcvec fill needs msvcvec[record=...,first=...,last=...,end=...,size=lo..hi,spare=lo..hi]")
    params = {}
    for part in (x.strip() for x in m.group(1).split(",")):
        if not part:
            continue
        key, sep, value = part.partition("=")
        if not sep or key in params:
            raise SpecError(f"bad or duplicate msvcvec parameter {part!r}")
        params[key.strip()] = value.strip()
    required = {"record", "first", "last", "end", "size", "spare"}
    missing = required - set(params)
    unknown = set(params) - required - {"elements"}
    if missing or unknown:
        raise SpecError(f"msvcvec parameters: missing {sorted(missing) or 'none'}, unknown {sorted(unknown) or 'none'}")
    try:
        record = int(params["record"], 0)
        offsets = {k: int(params[k], 0) for k in ("first", "last", "end")}
    except ValueError:
        raise SpecError("msvcvec record and offsets must be integers") from None
    ranges = {}
    for key in ("size", "spare"):
        mr = re.fullmatch(r"(0x[0-9a-fA-F]+|\d+)\.\.(0x[0-9a-fA-F]+|\d+)", params[key])
        if not mr:
            raise SpecError(f"msvcvec {key} must be a nonnegative integer range lo..hi")
        lo, hi = int(mr.group(1), 0), int(mr.group(2), 0)
        if lo < 0 or hi < lo or hi > 4096:
            raise SpecError(f"msvcvec {key} range must be 0 <= lo <= hi <= 4096")
        ranges[key] = (lo, hi)
    elements = params.get("elements", "bytes")
    if elements not in ("bytes", "zero", "f32", "f64", "i32"):
        raise SpecError("msvcvec elements must be bytes, zero, f32, f64 or i32")
    if not 1 <= record <= 0x100000:
        raise SpecError("msvcvec record must be 1..0x100000 bytes")
    if any(v < 0 or v > 0xFFFFFF for v in offsets.values()) or len(set(offsets.values())) != 3:
        raise SpecError("msvcvec first/last/end offsets must be distinct nonnegative dword offsets")
    if (ranges["size"][1] + ranges["spare"][1]) * record > 0x100000:
        raise SpecError("msvcvec backing store may not exceed 1 MiB")
    return {"record": record, **offsets, **ranges, "elements": elements}


def _type(tok: str) -> ArgType:
    tok = tok.strip()
    m = re.fullmatch(r"(n?)ptr\[(0x[0-9a-fA-F]+|\d+)\](?:\+(0x[0-9a-fA-F]+|\d+))?(?::(.+))?", tok)
    if m:
        nullable, bias = bool(m.group(1)), int(m.group(3), 0) if m.group(3) else 0
        m = re.fullmatch(r"n?ptr\[(0x[0-9a-fA-F]+|\d+)\](?:\+(?:0x[0-9a-fA-F]+|\d+))?(?::(.+))?", tok)
        fill = (m.group(2) or "bytes").strip()
        heap = fill.endswith("@heap")
        if heap:
            fill = fill[:-5].rstrip()
            if not fill:
                raise SpecError("ptr fill @heap needs a fill before the ownership suffix")
        ranged = re.fullmatch(r"(i8|u8|i16|u16|i32|u32|f32|f64)\[([-+0-9.eExXa-fA-F]+)\.\.([-+0-9.eExXa-fA-F]+)\]", fill)
        valueset = re.fullmatch(r"(i8|u8|i16|u16|i32|u32|f32|f64)\{=?[-+0-9.xXa-fA-F, ]+\}", fill)
        if ranged or valueset:   # every element of the buffer drawn from this typed range / value set
            _type(fill)   # validates the range or set against the element type
        elif fill.startswith("{") and fill.endswith("}"):   # inline buffer: nested pointers and typed fields
            _, fields = struct_fill(fill)
            size = int(m.group(1), 0)
            for off, count, stride, t in fields:
                if off + (count - 1) * stride + _width(t) > size:
                    raise SpecError(f"inline field at {off:#x} (x{count}) runs past the {size:#x}-byte buffer")
        elif fill.startswith("msvcvec["):
            cfg = msvcvec_fill(fill)
            buf_size = int(m.group(1), 0)
            for key in ("first", "last", "end"):
                if cfg[key] + 4 > buf_size:
                    raise SpecError(f"msvcvec {key} field runs past the {buf_size:#x}-byte buffer")
        elif fill.startswith("com="):
            from .com import parse_com_fill
            try:
                parse_com_fill(fill)
            except ValueError as e:
                raise SpecError(str(e)) from None
        elif not (fill in ("f32", "f64", "i32", "bytes", "zero", "bink") or fill.startswith("layout=")):
            raise SpecError(f"bad ptr fill {fill!r}")
        size = int(m.group(1), 0)
        if size <= 0:
            raise SpecError("pointer buffers must have positive size")
        if fill.startswith("layout=") and not re.fullmatch(r"layout=[A-Za-z0-9_-]+(\+[A-Za-z0-9_-]+)*", fill):
            raise SpecError("layout names must be plain file stems (layout=a or layout=a+b)")
        if bias >= size:
            raise SpecError(f"ptr[{size:#x}]+{bias:#x}: the bias must lie inside the buffer")
        return ArgType("ptr", size=size, fill=fill, nullable=nullable, bias=bias, heap=heap)
    m = re.fullmatch(r"vecpos\[(arg\d+|eax|ebx|ecx|edx|esi|edi|ebp)\]", tok)
    if m:   # the insertion cursor of an earlier argument's msvcvec state
        return ArgType("vecpos", ref=m.group(1))
    m = re.fullmatch(r"rec\[(0x[0-9a-fA-F]+|\d+),(0x[0-9a-fA-F]+|\d+),(0x[0-9a-fA-F]+|\d+)\.\.(0x[0-9a-fA-F]+|\d+)\]", tok)
    if m:   # a record-aligned address into a fixed array (e.g. esi = 0x66fef0 + k*0x41c)
        base, stride, lo, hi = (int(m.group(k), 0) for k in (1, 2, 3, 4))
        if stride < 1 or lo > hi or base + hi * stride > 0xFFFFFFFF:
            raise SpecError("rec[base,stride,lo..hi] needs stride >= 1, lo <= hi and a 32-bit range")
        return ArgType("rec", float(lo), float(hi), base=base, stride=stride)
    m = re.fullmatch(r"(f32|f64)\{(=?)([-+0-9.eExXa-fA-F, ]+)\}", tok)
    if m:   # a float drawn mostly ({a,b}) or only ({=a,b}) from a value set
        try:
            vals = tuple(float(v.strip()) for v in m.group(3).split(",") if v.strip())
        except ValueError:
            raise SpecError(f"value set {tok!r}: elements must be decimal floats")
        if not vals or not all(math.isfinite(v) for v in vals):
            raise SpecError(f"value set {tok!r} must be nonempty and finite")
        return ArgType(m.group(1), choices=vals, exclusive=bool(m.group(2)))
    m = re.fullmatch(r"(i8|u8|i16|u16|i32|u32)\{(=?)([-+0-9xXa-fA-F, ]+)\}", tok)
    if m:   # an integer drawn mostly ({a,b}) or only ({=a,b}) from a value set
        bits = INT_TYPES[m.group(1)] * 8
        signed = m.group(1).startswith("i")
        vals = tuple(int(v.strip(), 0) for v in m.group(3).split(",") if v.strip())
        lower = -(1 << (bits - 1)) if signed else 0
        upper = (1 << (bits - int(signed))) - 1
        if signed:   # i32{0xfffffff0} is -16: a hex literal in two's complement is accepted
            vals = tuple(v - (1 << bits) if upper < v < (1 << bits) else v for v in vals)
        if not vals or any(v < lower or v > upper for v in vals):
            raise SpecError(f"value set {tok!r} must be nonempty and fit its type")
        return ArgType(m.group(1), choices=vals, exclusive=bool(m.group(2)))
    num = r"(-?0x[0-9a-fA-F]+|-?\d+)"
    m = re.fullmatch(rf"rel\[(arg\d+|e[abcd]x|esi|edi|ebp),{num},{num}\.\.{num}\]", tok)
    if m:   # tied to an earlier input register or stack argument (ebp = edi + k*0x160)
        stride, lo, hi = int(m.group(2), 0), int(m.group(3), 0), int(m.group(4), 0)
        if stride == 0 or lo > hi or abs(stride) * max(abs(lo), abs(hi)) > 0xFFFFFFFF:
            raise SpecError("rel[input,stride,lo..hi] needs a nonzero stride, lo <= hi and a 32-bit range")
        return ArgType("rel", float(lo), float(hi), stride=stride, ref=m.group(1))
    m = re.fullmatch(r"(i8|u8|i16|u16|i32|u32|f32|f64)(?:\[([-+0-9.eExXa-fA-F]+)\.\.([-+0-9.eExXa-fA-F]+)\])?", tok)
    if not m:
        raise SpecError(f"bad type {tok!r}")
    lo = _bound(m.group(2)) if m.group(2) else None
    hi = _bound(m.group(3)) if m.group(3) else None
    if lo is not None:
        if not math.isfinite(lo) or not math.isfinite(hi) or lo > hi:
            raise SpecError("input range must be finite and ordered")
        if m.group(1) in INT_TYPES:
            bits = INT_TYPES[m.group(1)] * 8
            signed = m.group(1).startswith("i")
            lower = -(1 << (bits - 1)) if signed else 0
            upper = (1 << (bits - int(signed))) - 1
            if not lo.is_integer() or not hi.is_integer() or lo < lower or hi > upper:
                raise SpecError("integer input range must fit its type")
    return ArgType(m.group(1), lo, hi)


def _width(t: ArgType) -> int:
    return {"f32": 4, "f64": 8, "ptr": 4, "rec": 4, "rel": 4, "vecpos": 4}.get(t.kind) or INT_TYPES[t.kind]


def struct_fill(fill: str) -> tuple[str, list[tuple[int, int, int, ArgType]]]:
    """An inline buffer '{[*bytes,] off[*count[/stride]]:type, ...}' -> (background, fields).

    Every type the spec allows works for a field, including nested pointers with their own fill
    (another inline buffer, a layout, com=<Interface>) and value sets such as u32{=0x5f0758} for a
    real GP4 vtable pointer. Unlisted bytes are zero unless the first item is *bytes."""
    background, fields = "zero", []
    for part in (p.strip() for p in _split_args(fill[1:-1])):
        if not part:
            continue
        if part in ("*bytes", "*zero"):
            background = part[1:]
            continue
        m = re.fullmatch(r"(0x[0-9a-fA-F]+|\d+)(?:\*(0x[0-9a-fA-F]+|\d+)(?:/(0x[0-9a-fA-F]+|\d+))?)?\s*:\s*(.+)", part, re.S)
        if not m:
            raise SpecError(f"bad inline field {part!r} (off[*count[/stride]]:type)")
        t = _type(m.group(4))
        if t.kind in ("rel", "vecpos"):
            raise SpecError(f"{t.kind}[...] ties inputs: it is not a buffer field")
        count = int(m.group(2), 0) if m.group(2) else 1
        stride = int(m.group(3), 0) if m.group(3) else _width(t)
        if not 1 <= count <= 4096 or stride < _width(t):
            raise SpecError(f"inline field {part!r}: count 1..4096 and stride >= its width")
        fields.append((int(m.group(1), 0), count, stride, t))
    if not fields:
        raise SpecError("an inline buffer needs at least one field")
    return background, fields


def _corr_path(text: str) -> CorrPath:
    """Parse a corr= memory path (see CorrPath)."""
    original = text
    text = re.sub(r"\s+", "", text.strip())
    m = re.match(r"(arg\d+|eax|ebx|ecx|edx|esi|edi|ebp|0x[0-9a-fA-F]+|\d+)", text)
    if not m:
        raise SpecError(f"bad corr path root in {original!r}")
    root, pos, steps = m.group(1), m.end(), []
    count, stride = 1, 0
    while pos < len(text):
        if text[pos] == "*":
            steps.append("*")
            pos += 1
            continue
        if text[pos] == "#":
            if count != 1:
                raise SpecError(f"bad corr path {original!r} (only one #count/stride step)")
            mrep = re.match(r"#(0x[0-9a-fA-F]+|\d+)/(0x[0-9a-fA-F]+|\d+)", text[pos:])
            if not mrep:
                raise SpecError(f"bad corr path repeat in {original!r} (want #count/stride)")
            count, stride = int(mrep.group(1), 0), int(mrep.group(2), 0)
            if not 1 <= count <= 4096 or not 1 <= stride <= 0x100000:
                raise SpecError(f"corr path repeat in {original!r} needs count 1..4096 and stride 1..0x100000")
            steps.append("#")
            pos += len(mrep.group(0))
            continue
        moff = re.match(r"[+-](?:0x[0-9a-fA-F]+|\d+)", text[pos:])
        if not moff:
            raise SpecError(f"bad corr path step at {text[pos:]!r} in {original!r}")
        steps.append(int(moff.group(0), 0))
        pos += len(moff.group(0))
    if not root.startswith("arg") and root not in GPRS:
        value = int(root, 0)
        if not 0 <= value <= 0xFFFFFFFF:
            raise SpecError(f"corr path root in {original!r} is outside the 32-bit address space")
    return CorrPath(root, tuple(steps), count, stride)


def _corr_rules(text: str) -> list[CorrRule]:
    """Parse ``{target:op[source,...], ...}`` correlation rules."""
    if not (text.startswith("{") and text.endswith("}")):
        raise SpecError("corr={target:op[source,...], ...} needs braces")
    rules = []
    for part in (p.strip() for p in _split_args(text[1:-1])):
        if not part:
            continue
        target_text, sep, call = part.partition(":")
        if not sep:
            raise SpecError(f"bad corr rule {part!r} (want target:op[source,...])")
        mop = re.fullmatch(r"(copy|copy_always|nonzero_if|const_if_zero|const_if_nonzero|near|near64|near_fixed)\[(.*)\]", call.strip(), re.S)
        if not mop:
            raise SpecError(f"bad corr operation in {part!r} "
                            "(copy, copy_always, nonzero_if, const_if_zero/nonzero, near, near64 or near_fixed)")
        op, args_text = mop.group(1), mop.group(2)
        args = [a.strip() for a in _split_args(args_text)]
        if not args or not args[0]:
            raise SpecError(f"corr operation {op} needs a source path")
        target, source = _corr_path(target_text), _corr_path(args[0])
        if source.count not in (1, target.count):
            raise SpecError(f"corr rule {part!r}: source repeat count must be 1 or the target count")
        width, radius, scale, value = 4, 0.0, 1.0, 0
        if op in ("copy", "copy_always", "nonzero_if"):
            if len(args) > 2:
                raise SpecError(f"corr {op} takes {op}[source] or {op}[source,width]")
            if len(args) == 2:
                try:
                    width = int(args[1], 0)
                except ValueError:
                    raise SpecError(f"corr {op} width must be an integer") from None
                if width not in (1, 2, 4, 8):
                    raise SpecError(f"corr {op} width must be 1, 2, 4 or 8")
        elif op in ("const_if_zero", "const_if_nonzero"):
            if len(args) not in (2, 3):
                raise SpecError(f"corr {op} takes {op}[source,value] or {op}[source,value,width]")
            try:
                value = int(args[1], 0)
                if len(args) == 3:
                    width = int(args[2], 0)
            except ValueError:
                raise SpecError(f"corr {op} value and width must be integers") from None
            if width not in (1, 2, 4, 8):
                raise SpecError(f"corr {op} width must be 1, 2, 4 or 8")
            bits = width * 8
            if value < -(1 << (bits - 1)) or value >= (1 << bits):
                raise SpecError(f"corr {op} value does not fit {width} bytes")
            value &= (1 << bits) - 1
        elif op == "near_fixed":
            if len(args) != 3:
                raise SpecError("corr near_fixed takes near_fixed[source,scale,radius]")
            try:
                scale, radius = float(args[1]), float(args[2])
            except ValueError:
                raise SpecError("corr near_fixed scale and radius must be floats") from None
            if not math.isfinite(scale) or not math.isfinite(radius) or radius < 0:
                raise SpecError("corr near_fixed scale must be finite and radius finite and nonnegative")
        else:
            if len(args) != 2:
                raise SpecError(f"corr {op} takes {op}[source,radius]")
            try:
                radius = float(args[1])
            except ValueError:
                raise SpecError(f"corr {op} radius must be a float") from None
            if not math.isfinite(radius) or radius < 0:
                raise SpecError(f"corr {op} radius must be finite and nonnegative")
        rules.append(CorrRule(target, op, source, width, radius, scale, value))
    if not rules:
        raise SpecError("corr needs at least one rule")
    return rules


def _resolve_vecpos(t: ArgType, earlier: list[Arg], conv: str) -> None:
    """Bind a vecpos input to the vector schema of the earlier argument it names."""
    target = None
    if conv == "regs":
        for arg in earlier:
            if arg.reg == t.ref:
                target = arg
                break
    elif re.fullmatch(r"arg\d+", t.ref):
        index = int(t.ref[3:])
        if index < len(earlier):
            target = earlier[index]
    if target is None:
        raise SpecError(f"vecpos[{t.ref}] must name an earlier input argument")
    cfg = msvcvec_fill(target.t.fill) if target.t.kind == "ptr" else None
    if cfg is None:
        raise SpecError(f"vecpos[{t.ref}] needs that argument to be ptr[...]:msvcvec[...]")
    if target.t.nullable or target.t.bias:
        raise SpecError(f"vecpos[{t.ref}] needs a non-null, unbiased vector object pointer")
    t.vec_record, t.vec_first, t.vec_last = cfg["record"], cfg["first"], cfg["last"]


def parse(text: str) -> Spec:
    raw = text.strip()
    head, *opts = [p.strip() for p in raw.split(";")]
    m = re.fullmatch(r"(\w+)\s*\((.*)\)\s*->\s*(.+)", head)
    if not m:
        raise SpecError(f"cannot parse spec head {head!r}")
    conv, argstr, retstr = m.group(1), m.group(2).strip(), m.group(3).strip()
    if conv not in CONVS:
        raise SpecError(f"unknown convention {conv!r}")
    args: list[Arg] = []
    for a in filter(None, (x.strip() for x in _split_args(argstr))):
        if conv == "regs":
            reg, _, t = a.partition(":")
            reg = reg.strip()
            if re.fullmatch(r"arg\d+", reg):        # a stack argument at [esp+4+4k]
                if reg != f"arg{sum(1 for x in args if x.reg.startswith('arg'))}":
                    raise SpecError("regs stack arguments are named arg0, arg1, ... in order")
                arg_type = _type(t)
                if arg_type.kind in ("f64", "rel"):
                    raise SpecError(f"{reg}: a regs stack argument is one dword (int, ptr or f32)")
                if arg_type.kind == "vecpos":
                    _resolve_vecpos(arg_type, args, conv)
                args.append(Arg(arg_type, reg))
                continue
            if reg not in GPRS and reg not in FLAG_BITS and not re.fullmatch(r"st[0-7]", reg):
                raise SpecError(f"bad register {reg!r}")
            arg_type = _type(t)
            if reg.startswith("st") and arg_type.kind not in ("f32", "f64"):
                raise SpecError("x87 inputs must be f32 or f64")
            if reg in GPRS and arg_type.kind == "f64":
                raise SpecError("a GPR cannot contain a 64-bit float")
            if reg in FLAG_BITS and (arg_type.kind not in INT_TYPES or arg_type.lo != 0 or arg_type.hi != 1):
                raise SpecError("flag inputs need an integer type with range [0..1]")
            if arg_type.kind == "rel" and (reg not in GPRS or arg_type.ref not in [x.reg for x in args]):
                raise SpecError(f"{reg}: rel[{arg_type.ref},...] must name an earlier input register")
            if arg_type.kind == "vecpos":
                _resolve_vecpos(arg_type, args, conv)
            args.append(Arg(arg_type, reg))
        else:
            t = _type(a)
            if t.kind == "rel":
                mrel = re.fullmatch(r"arg(\d+)", t.ref)
                if not mrel or int(mrel.group(1)) >= len(args):
                    raise SpecError("rel[argN,stride,lo..hi] must name an earlier stack argument")
            if t.kind == "vecpos":
                _resolve_vecpos(t, args, conv)
            args.append(Arg(t))
    spec = Spec(conv=conv, args=args, ret=None, raw=raw)
    if conv == "regs":
        outs = retstr.strip("()").strip()
        spec.outs = [o.strip() for o in outs.split(",") if o.strip()]
        for o in spec.outs:
            if o not in GPRS and o not in FLAG_BITS and not re.fullmatch(r"st[0-7]", o):
                raise SpecError(f"bad output {o!r}")
        input_names = [a.reg for a in args]
        if len(input_names) != len(set(input_names)) or len(spec.outs) != len(set(spec.outs)):
            raise SpecError("duplicate input or output register")
        for names in ([a.reg for a in spec.st_inputs], spec.st_outputs):
            if names != [f"st{i}" for i in range(len(names))]:
                raise SpecError("x87 inputs and outputs must be contiguous from st0")
    else:
        if retstr not in ("void", "i32", "u32", "u8", "i8", "u16", "i16", "f32", "f64", "i64"):
            raise SpecError(f"bad return type {retstr!r}")
        spec.ret = retstr
        if conv == "thiscall" and (not args or args[0].t.kind not in ("ptr", "u32", "i32")):
            raise SpecError("thiscall needs a pointer/int 'this' as first arg")
    seen_options = set()
    for o in opts:
        if not o:
            continue
        k, _, v = o.partition("=")
        k, v = k.strip(), v.strip()
        if k in seen_options:
            raise SpecError(f"duplicate option {k!r}")
        seen_options.add(k)
        if k == "tol":
            spec.tol = float(v)
        elif k == "cases":
            spec.cases = int(v)
        elif k == "fpucw":
            spec.fpucw = int(v, 16)
        elif k == "globals":
            spec.globals = v
        elif k == "emu":
            if not v.startswith("skip"):
                raise SpecError("emu= only supports skip:<reason>")
            spec.emu_skip = v.partition(":")[2] or "unspecified"
        elif k == "maxinsn":
            spec.maxinsn = int(v)
        elif k == "replay_maxinsn":
            spec.replay_maxinsn = int(v)
            if not 0 < spec.replay_maxinsn <= 4_000_000_000:
                raise SpecError("replay_maxinsn=<n> must be 1..4000000000")
        elif k == "wall":
            spec.wall = int(v)
            if not 0 < spec.wall <= 3600:
                raise SpecError("wall=<seconds> must be 1..3600")
        elif k == "seed":
            spec.seed = int(v)
        elif k == "replay":                        # [capture-replay patch]
            if not re.fullmatch(r"[A-Za-z0-9_.-]+(\+[A-Za-z0-9_.-]+)*", v):
                raise SpecError("replay=<session>[+<session>...] names capture session directories")
            spec.replay = v
        elif k == "forward":
            t, _, e = v.partition(":")
            try:
                spec.forward = (int(t), int(e or 1))
            except ValueError:
                raise SpecError("forward=<ticks>[:<every>] takes integers")
            if not (1 <= spec.forward[0] <= 3000 and 1 <= spec.forward[1] <= spec.forward[0]):
                raise SpecError("forward=<ticks>:<every> needs 1 <= ticks <= 3000 and 1 <= every <= ticks")
        elif k == "derive":
            spec.derive = int(v)
            if not 1 <= spec.derive <= 20000:
                raise SpecError("derive=<n> (derived replay states per session) must be 1..20000")
        elif k == "pop":
            spec.pop = int(v, 0)
            if conv != "regs" or not 0 <= spec.pop <= 0x400 or spec.pop % 4:
                raise SpecError("pop=<bytes> (a multiple of 4, at most 0x400) is for the regs convention")
        elif k == "env":
            pins = v.split("+")
            if not v or any(pin not in ENV_PINS for pin in pins) or len(set(pins)) != len(pins):
                raise SpecError(f"env= supports {', '.join(ENV_PINS)}, +-separated")
            spec.env = v
        elif k == "comfail":
            if v == "on":
                spec.comfail = True
            elif v == "off":
                spec.comfail = False
            else:
                names: set[str] = set()
                for part in v.split(","):
                    kind, _, rest = part.strip().partition(":")
                    if kind not in ("off", "fail") or not re.fullmatch(
                            r"[A-Za-z0-9_]+(::[A-Za-z0-9_]+)?(\+[A-Za-z0-9_]+(::[A-Za-z0-9_]+)?)*", rest):
                        raise SpecError("comfail=on|off|off:<Method>[+<Method>...]|fail:<Method>[+<Method>...]")
                    names |= {n if kind == "off" else "!" + n for n in rest.split("+")}
                spec.comfail = frozenset(names)
        elif k == "allocfail" and v.startswith("@"):
            parts = [p.strip() for p in v.split(",")]
            if not all(p.startswith("@") for p in parts):
                raise SpecError("allocfail=@<k>[,@<k>...] (every index of the list is written @<k>)")
            try:
                ks = [int(p[1:], 0) for p in parts]
            except ValueError:
                raise SpecError("allocfail=@<k>[,@<k>...] takes integer call indices")
            if not all(1 <= x <= 64 for x in ks) or len(ks) != len(set(ks)):
                raise SpecError("allocfail=@<k>[,@<k>...] (exactly the k-th HeapAlloc call fails) needs "
                                "distinct 1 <= k <= 64")
            spec.allocfail_at = ks[0] if len(ks) == 1 else tuple(ks)
        elif k == "allocfail" and "#" in v:
            try:
                size, _, n = v.partition("#")
                rule = SizeFail(int(size, 0), int(n, 0))
            except ValueError:
                raise SpecError("allocfail=<size>#<n> takes two integers")
            if rule.size < 1 or not 1 <= rule.n <= 64:
                raise SpecError("allocfail=<size>#<n> (one of the first n HeapAlloc calls of <size> bytes fails) "
                                "needs size >= 1 and 1 <= n <= 64")
            spec.allocfail_at = rule
        elif k == "allocfail":
            spec.allocfail = int(v, 0)
            if not 1 <= spec.allocfail <= 64:
                raise SpecError("allocfail=<n> (one of the first n HeapAlloc calls fails) needs 1 <= n <= 64")
        elif k == "stubcall":
            parts = v.split("+")
            if not 1 <= len(parts) <= 8 or any(not re.fullmatch(r"0[xX][0-9a-fA-F]+", x) for x in parts):
                raise SpecError("stubcall=0x<addr>[+0x<addr>...] takes up to 8 hexadecimal addresses")
            vals = tuple(int(x, 16) for x in parts)
            if len(set(vals)) != len(vals) or any(not 0x400000 <= x < 0x10000000 for x in vals):
                raise SpecError("stubcall addresses must be distinct image addresses")
            spec.stubcalls = vals
        elif k == "model":
            parts = v.split("+")
            if not 1 <= len(parts) <= 64 or any(not re.fullmatch(r"0[xX][0-9a-fA-F]+", x) for x in parts):
                raise SpecError("model=0x<addr>[+0x<addr>...] takes up to 64 hexadecimal addresses")
            vals = tuple(int(x, 16) for x in parts)
            if len(set(vals)) != len(vals) or any(not 0x400000 <= x < 0x10000000 for x in vals):
                raise SpecError("model addresses must be distinct image addresses")
            spec.models = vals
        elif k == "stop":
            spec.stop = int(v)
            if not 1 <= spec.stop <= 10000:
                raise SpecError("stop=<n> (modelled calls after which a body that never returns is ended) must be 1..10000")
        elif k == "corr":
            spec.corr = _corr_rules(v)
        elif k == "stackfill":
            spec.stackfill = int(v, 0)
            if not 0 <= spec.stackfill <= 255:
                raise SpecError("stackfill=<byte> must be 0..255")
        elif k == "files":
            from .filedata import parse as parse_files
            spec.files = parse_files(v)
        elif k == "gfields":
            if not (v.startswith("{") and v.endswith("}")):
                raise SpecError("gfields={addr:type, ...} needs braces")
            background, spec.gfields = struct_fill(v)
            if background != "zero":
                raise SpecError("gfields has no background fill (*bytes applies to buffers only)")
        else:
            raise SpecError(f"unknown option {k!r}")
    if not math.isfinite(spec.tol) or spec.tol < 0:
        raise SpecError("tolerance must be finite and nonnegative")
    if spec.stop and not spec.models:
        raise SpecError("stop=<n> counts modelled calls: it needs model=")
    if spec.cases <= 0 or spec.maxinsn <= 0:
        raise SpecError("case and instruction budgets must be positive")
    if spec.globals not in ("keep", "fuzz:f32", "fuzz:f64", "fuzz:i32") and             not re.fullmatch(r"(fuzz:(f32|f64|i32)\+)?layout=[A-Za-z0-9_-]+(\+[A-Za-z0-9_-]+)*", spec.globals):
        raise SpecError("globals must be keep, fuzz:f32/f64/i32, layout=<name>[+<name>...] "
                        "or fuzz:<kind>+layout=<name>[+...] (layout fields override the fuzzed values)")
    if spec.fpucw is not None and not 0 <= spec.fpucw <= 0xFFFF:
        raise SpecError("FPU control word must fit 16 bits")
    return spec


def _split_args(s: str) -> list[str]:
    out, depth, cur = [], 0, ""
    for ch in s:
        if ch in "[{":
            depth += 1
        elif ch in "]}":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur)
            cur = ""
        else:
            cur += ch
    out.append(cur)
    return out
