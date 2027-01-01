"""Capture/replay oracle (verification tier T1r): verify simulation functions against REAL game
states recorded in-game by the hook, instead of generated inputs.

A *session* is a directory ``build/captures/<session>/`` (the hook writes under
``runtime/GP4/captures/<session>/``; :func:`cmd_import` copies it into the repo). It holds:

* ``session.json`` - ``{"exe_sha256", "created", "functions": [addr...], "base": "base.bin", "notes"}``
* ``base.bin`` - the whole writable image range ``[0x601000, 0xb52000)`` at the session's first
  capture: a sequence of ``{u32 page_va, u32 raw_len, u32 comp_len, zlib(page) }`` for every page.
* ``<addr8hex>_<seq6>.cap`` per captured call (see :class:`Capture` for the exact byte layout).

Everything here is little-endian. The format is shared verbatim with ``hook/src/capture.h`` (the
in-game writer); this module is the reader, a synthetic generator used by the tests, and the
replay path that feeds a capture to the existing :class:`gp4re.emu.Machine`.

x87 image layout (verified 2026-10-23 on this CPU + Unicorn 2.1.x, build/review/capture/fpu):
a hardware ``FNSAVE`` and the WOW64 ``CONTEXT.FloatSave`` both store the x87 registers in STACK
order - st(i) at offset ``28 + 10*i``, st(0) at offset 28 - and Unicorn's ``FRSTOR``/``FNSAVE``
use the identical layout. So the captured 108-byte image is loaded into Unicorn unchanged (no
rotation), and :func:`st_inputs` reads st(i) straight from ``28 + 10*i``.
"""
from __future__ import annotations

import hashlib
import json
import re
import struct
import time
import zlib
from dataclasses import dataclass, field
from pathlib import Path

from .binary import Binary
from .filedata import FileRules

PAGE = 0x1000
_ZERO_PAGE = bytes(PAGE)
WRITABLE_LO = 0x601000          # first writable image page (.data); shared with the hook
WRITABLE_HI = 0xB52000          # one past the last image page
N_BASE_PAGES = (WRITABLE_HI - WRITABLE_LO) // PAGE      # 1361
STEP_COUNTER = 0x0063B830       # [0x63b830], the sim step counter, stored in every capture header
MAGIC = b"GP4C"
VERSION = 1                     # what write_capture writes; read_capture also takes 2 (heap base, below)
VERSIONS = (1, 2)
BASE_ZLIB_LEVEL = 1
REG_ORDER = ("eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi", "eflags")
SESSION_NAME_RE = re.compile(r"[A-Za-z0-9_.-]+")


def _pages(lo: int = WRITABLE_LO, hi: int = WRITABLE_HI):
    return range(lo, hi, PAGE)


class CaptureError(ValueError):
    """A malformed capture/base/session file (reported as an invalid replay case, never a crash)."""


# ---------------------------------------------------------------- data model
@dataclass
class Capture:
    """One recorded call. Byte layout of ``<addr>_<seq>.cap``:

      header : 'GP4C', u32 version, u32 func, u32 seq, u32 tid, u32 step, u64 qpc
      regs   : eax ecx edx ebx esp ebp esi edi eflags           (9 x u32, at entry)
      fpu    : 108-byte FNSAVE image (stack order), then u32 mxcsr
      stack  : u32 n, then n bytes copied from [esp, esp+n)      ([esp] is the return address)
      delta  : u32 count, then count x { u32 page_va, u32 comp_len, zlib(4096 bytes) }
      heap   : u32 count, then count x { u32 va, u32 comp_len, zlib(raw) }
      v2     : u32 heap_base (k: heap_base_<k>.bin in the same directory; 0 = none), u32 n,
               n x { u32 va, u32 size }: the heap regions present. A v2 heap record's va has
               bit 0 set when its pages are XORed against the heap base; the regions' pages
               no record covers come from the base. read_capture represents the regions in
               ``heap`` as page-composed lazy bytes, so a v2 capture replays exactly like a v1
               one without duplicating the shared heap base per capture.
    """
    func: int
    seq: int
    regs: dict                       # name -> u32, keys REG_ORDER
    fnsave: bytes                    # 108 bytes, stack order (st(i) at 28+10*i)
    mxcsr: int = 0x1F80
    stack: bytes = b""               # bytes from [esp, esp+n)
    delta: dict = field(default_factory=dict)   # page_va -> 4096 raw bytes
    heap: list = field(default_factory=list)    # (va, bytes or a page-composed LazyHeapRegion)
    tid: int = 0
    step: int = 0
    qpc: int = 0
    version: int = VERSION
    heap_base: int = 0               # v2: the heap base file number the records refer to
    heap_regions: list = field(default_factory=list)   # v2: (va, size) present at the snapshot


def write_capture(path: Path, cap: Capture) -> None:
    out = bytearray()
    out += MAGIC
    out += struct.pack("<IIIII", cap.version, cap.func, cap.seq, cap.tid, cap.step)
    out += struct.pack("<Q", cap.qpc)
    out += struct.pack("<9I", *(cap.regs[r] & 0xFFFFFFFF for r in REG_ORDER))
    if len(cap.fnsave) != 108:
        raise ValueError(f"FNSAVE image must be 108 bytes, got {len(cap.fnsave)}")
    out += cap.fnsave
    out += struct.pack("<I", cap.mxcsr & 0xFFFFFFFF)
    out += struct.pack("<I", len(cap.stack)) + cap.stack
    out += struct.pack("<I", len(cap.delta))
    for va in sorted(cap.delta):
        raw = cap.delta[va]
        if len(raw) != PAGE:
            raise ValueError(f"delta page {va:#x} must be {PAGE} bytes, got {len(raw)}")
        comp = zlib.compress(raw, BASE_ZLIB_LEVEL)
        out += struct.pack("<II", va, len(comp)) + comp
    out += struct.pack("<I", len(cap.heap))
    for va, raw in cap.heap:
        comp = zlib.compress(raw, BASE_ZLIB_LEVEL)
        out += struct.pack("<II", va, len(comp)) + comp
    path.write_bytes(bytes(out))


def _zlib_one(blob: bytes, want: int, where: str) -> bytes:
    """Decompress exactly one complete zlib stream that must consume all of ``blob`` and yield
    ``want`` bytes. Rejects truncated, over-long or trailing-junk records (strict readers)."""
    d = zlib.decompressobj()
    try:
        raw = d.decompress(blob)
        raw += d.flush()
    except zlib.error as e:
        raise CaptureError(f"{where}: zlib error ({e})")
    if not d.eof:
        raise CaptureError(f"{where}: comp_len {len(blob)} does not hold a complete zlib stream")
    if d.unused_data:
        raise CaptureError(f"{where}: {len(d.unused_data)} trailing bytes after the zlib stream")
    if len(raw) != want:
        raise CaptureError(f"{where}: decompressed {len(raw)} bytes, expected {want}")
    return raw


class _PagedData:
    """A decompressed record held as whole pages plus a short tail, so a large v2 heap record
    is never duplicated as one contiguous bytes object before its pages are classified."""

    __slots__ = ("pages", "tail")

    def __init__(self, pages: list[bytes], tail: bytes = b""):
        self.pages, self.tail = pages, tail

    def __len__(self) -> int:
        return len(self.pages) * PAGE + len(self.tail)

    def contiguous(self) -> bytes:
        return b"".join(self.pages) + self.tail


def _zlib_stream_paged(f, comp_len: int, where: str) -> _PagedData:
    """Decompress one framed zlib stream straight into page objects. ``f`` is positioned at the
    stream's first byte and exactly ``comp_len`` compressed bytes are consumed. The strict length
    checks match ``_zlib_one`` without keeping either the compressed record or its whole output."""
    d = zlib.decompressobj()
    left = comp_len
    pages: list[bytes] = []
    pending = bytearray()
    trailing = 0
    while left:
        chunk = f.read(min(left, 1 << 20))
        if not chunk:
            raise CaptureError(f"{where}: compressed data truncated ({left} bytes missing)")
        left -= len(chunk)
        if d.eof:
            trailing += len(chunk)
            continue
        try:
            out = d.decompress(chunk)
        except zlib.error as e:
            raise CaptureError(f"{where}: zlib error ({e})")
        if d.unused_data:
            trailing += len(d.unused_data)
        pending += out
        while len(pending) >= PAGE:
            page = bytes(pending[:PAGE])
            pages.append(_ZERO_PAGE if page == _ZERO_PAGE else page)
            del pending[:PAGE]
    try:
        pending += d.flush()
    except zlib.error as e:
        raise CaptureError(f"{where}: zlib error ({e})")
    while len(pending) >= PAGE:
        page = bytes(pending[:PAGE])
        pages.append(_ZERO_PAGE if page == _ZERO_PAGE else page)
        del pending[:PAGE]
    if not d.eof:
        raise CaptureError(f"{where}: comp_len {comp_len} does not hold a complete zlib stream")
    if trailing:
        raise CaptureError(f"{where}: {trailing} trailing bytes after the zlib stream")
    return _PagedData(pages, bytes(pending))


_HEAP_BASE_CACHE: dict = {}


def read_heap_base(path: Path) -> dict[int, bytes]:
    """``heap_base_<k>.bin``: {u32 va, u32 raw_len, u32 comp_len, zlib} records, split into pages.
    The last one read is cached (consecutive captures share a base)."""
    key = (str(path), path.stat().st_mtime_ns)
    if key in _HEAP_BASE_CACHE:
        return _HEAP_BASE_CACHE[key]
    pages = {}
    with path.open("rb") as f:
        o = 0
        while True:
            hdr = f.read(12)
            if not hdr:
                break
            if len(hdr) != 12:
                raise CaptureError(f"{path.name}: truncated record header at {o}")
            va, raw_len, comp_len = struct.unpack("<III", hdr)
            o += 12
            if va & (PAGE - 1) or raw_len % PAGE:
                raise CaptureError(f"{path.name}: record {va:#x}+{raw_len:#x} is not whole pages")
            data = _zlib_stream_paged(f, comp_len, f"{path.name} {va:#x}")
            o += comp_len
            if len(data) != raw_len:
                raise CaptureError(f"{path.name} {va:#x}: decompressed {len(data)} bytes, expected {raw_len}")
            for k, page in enumerate(data.pages):
                pages[va + k * PAGE] = _ZERO_PAGE if page == _ZERO_PAGE else page
    _HEAP_BASE_CACHE.clear()
    _HEAP_BASE_CACHE[key] = pages
    return pages


def _xor(a: bytes, b: bytes) -> bytes:
    return (int.from_bytes(a, "little") ^ int.from_bytes(b, "little")).to_bytes(len(a), "little")


class LazyHeapRegion:
    """A v2 heap region composed on demand from the shared heap base and this capture's changed
    pages. It implements the small bytes interface the replay needs (len, slicing, equality)
    without duplicating over 100 MiB of mostly unchanged process heap into every capture."""

    __slots__ = ("va", "size", "base", "overlays", "base_key")

    def __init__(self, va: int, size: int, base: dict[int, bytes], overlays: dict[int, bytes], base_key):
        self.va, self.size, self.base, self.overlays, self.base_key = va, size, base, overlays, base_key

    def __len__(self) -> int:
        return self.size

    def __repr__(self) -> str:
        return f"LazyHeapRegion({self.va:#x}+{self.size:#x}, {len(self.overlays)} changed pages)"

    def _page(self, pg: int) -> bytes:
        raw = self.overlays.get(pg)
        if raw is not None:
            return raw
        return self.base.get(pg, _ZERO_PAGE)

    def read(self, offset: int = 0, size: int | None = None, *, share: bool = False) -> bytes:
        if size is None:
            size = self.size - offset
        if offset < 0 or size < 0 or offset + size > self.size:
            raise IndexError(f"heap region slice {offset:#x}+{size:#x} outside {self.size:#x}")
        if not size:
            return b""
        start, end = self.va + offset, self.va + offset + size
        pg = start & ~(PAGE - 1)
        if share and start == pg and size == PAGE:
            return self._page(pg)
        out = bytearray()
        pos = start
        while pos < end:
            pg = pos & ~(PAGE - 1)
            page = self._page(pg)
            off = pos - pg
            n = min(PAGE - off, end - pos)
            out += page[off:off + n]
            pos += n
        return bytes(out)

    def materialize(self) -> bytes:
        return self.read(0, self.size)

    def state_key(self):
        return (self.va, self.size, self.base_key,
                frozenset((pg, hash(raw)) for pg, raw in self.overlays.items()))

    def __getitem__(self, key):
        if isinstance(key, slice):
            start, stop, step = key.indices(self.size)
            if step == 1:
                return self.read(start, max(0, stop - start))
            return self.materialize()[key]
        if not isinstance(key, int):
            raise TypeError(key)
        if key < 0:
            key += self.size
        if key < 0 or key >= self.size:
            raise IndexError(key)
        return self.read(key, 1)[0]

    def __eq__(self, other) -> bool:
        if isinstance(other, LazyHeapRegion):
            return self.materialize() == other.materialize()
        if isinstance(other, (bytes, bytearray)):
            return self.materialize() == bytes(other)
        return NotImplemented


def _heap_base_and_overlays(path: Path, records: list, base_k: int, regions: list, *, strict: bool):
    base, base_key = {}, 0
    if base_k:
        bp = path.parent / f"heap_base_{base_k}.bin"
        if not bp.exists():
            raise CaptureError(f"{path.name}: heap base {bp.name} missing")
        base = read_heap_base(bp)
        base_key = (str(bp), bp.stat().st_mtime_ns)
    regions = sorted(regions)
    starts = [va for va, _ in regions]
    overlays = [{} for _ in regions]
    import bisect
    # page by page: the hook merges contiguous pages into one record even across two adjacent
    # regions (c1b, 2026-12-10), so a record may span regions
    for tag, data in records:
        va, xor = tag & ~1, tag & 1
        if strict and len(data) % PAGE:
            raise CaptureError(f"{path.name}: heap record {va:#x}+{len(data):#x} is not whole pages")
        for k in range(0, len(data), PAGE):
            pg = va + k
            i = bisect.bisect_right(starts, pg) - 1
            if i < 0 or pg + PAGE > regions[i][0] + regions[i][1]:
                if strict:
                    raise CaptureError(f"{path.name}: heap record page {pg:#x} outside the region list")
                continue
            if len(data) < k + PAGE:
                if strict:
                    raise CaptureError(f"{path.name}: heap record page {pg:#x} is short")
                continue
            if isinstance(data, _PagedData):
                idx = k // PAGE
                if idx >= len(data.pages):
                    continue
                d = data.pages[idx]
            else:
                d = memoryview(data)[k:k + PAGE]
            if xor:
                b = base.get(pg)
                if b is None:
                    raise CaptureError(f"{path.name}: XOR record page {pg:#x} has no base page")
                d = _xor(d, b)
            overlays[i][pg] = _ZERO_PAGE if d == _ZERO_PAGE else bytes(d)
    return base, base_key, regions, overlays


def materialize_heap(path: Path, records: list, base_k: int, regions: list, *, strict: bool = True) -> list:
    """The full heap regions of a v2 capture as bytes, kept for validation and small tests."""
    base, _key, regions, overlays = _heap_base_and_overlays(path, records, base_k, regions, strict=strict)
    out = []
    for (va, size), overlay in zip(regions, overlays):
        buf = bytearray(size)
        for pg in range(va, va + size, PAGE):
            raw = overlay.get(pg) or base.get(pg)
            if raw is not None:
                buf[pg - va:pg - va + PAGE] = raw
        out.append((va, bytes(buf)))
    return out


def lazy_heap(path: Path, records: list, base_k: int, regions: list, *, strict: bool = True) -> list:
    """A v2 capture's heap regions in replay form: unchanged pages stay shared heap-base objects
    and only the capture's changed pages belong to the region."""
    base, base_key, regions, overlays = _heap_base_and_overlays(path, records, base_k, regions, strict=strict)
    return [(va, LazyHeapRegion(va, size, base, overlay, base_key))
            for (va, size), overlay in zip(regions, overlays)]


def read_capture(path: Path, *, expect_func: int | None = None, strict: bool = True,
                 materialize: bool = True) -> Capture:
    """``materialize=False`` leaves a v2 capture's heap as its raw records (validation, stats).
    Otherwise v2 regions are lazy page-composed bytes, not one copy of the whole process heap."""
    size = path.stat().st_size
    with path.open("rb") as f:
        o = 0

        def take(n):
            nonlocal o
            b = f.read(n)
            if len(b) != n:
                raise CaptureError(f"{path.name}: truncated (wanted {n} bytes at {o})")
            o += n
            return b

        if take(4) != MAGIC:
            raise CaptureError(f"{path.name}: bad magic")
        version, func, seq, tid, step = struct.unpack("<IIIII", take(20))
        (qpc,) = struct.unpack("<Q", take(8))
        if strict and version not in VERSIONS:
            raise CaptureError(f"{path.name}: version {version} not in {VERSIONS}")
        if strict and expect_func is not None and func != expect_func:
            raise CaptureError(f"{path.name}: header func {func:#010x} != {expect_func:#010x}")
        regs = dict(zip(REG_ORDER, struct.unpack("<9I", take(36))))
        fnsave = take(108)
        (mxcsr,) = struct.unpack("<I", take(4))
        (n,) = struct.unpack("<I", take(4))
        stack = take(n)
        delta = {}
        (count,) = struct.unpack("<I", take(4))
        for _ in range(count):
            page_va, comp_len = struct.unpack("<II", take(8))
            if strict and (page_va & (PAGE - 1)):
                raise CaptureError(f"{path.name}: delta page {page_va:#x} is not page-aligned")
            if strict and not (WRITABLE_LO <= page_va < WRITABLE_HI):
                raise CaptureError(f"{path.name}: delta page {page_va:#x} outside the writable range")
            delta[page_va] = _zlib_one(take(comp_len), PAGE, f"{path.name} delta {page_va:#x}")
        # heap records: {u32 va, u32 comp_len, zlib(raw)} - comp_len framing, as delta (v1 writes none).
        heap = []
        (count,) = struct.unpack("<I", take(4))
        for _ in range(count):
            va, comp_len = struct.unpack("<II", take(8))
            if strict:
                data = _zlib_stream_paged(f, comp_len, f"{path.name} heap {va:#x}")
                o += comp_len
                if version < 2:
                    data = data.contiguous()
            else:
                blob = take(comp_len)
                d = zlib.decompressobj()
                try:
                    data = d.decompress(blob) + d.flush()
                except zlib.error as e:
                    raise CaptureError(f"{path.name}: heap {va:#x}: zlib error ({e})")
            heap.append((va, data))
        heap_base, regions = 0, []
        if version >= 2:
            heap_base, n_reg = struct.unpack("<II", take(8))
            regions = [struct.unpack("<II", take(8)) for _ in range(n_reg)]
            if materialize and (regions or heap):
                heap = lazy_heap(path, heap, heap_base, regions, strict=strict)
    if strict and o != size:
        raise CaptureError(f"{path.name}: {size - o} trailing bytes after the last record")
    return Capture(func=func, seq=seq, regs=regs, fnsave=fnsave, mxcsr=mxcsr, stack=stack,
                   delta=delta, heap=heap, tid=tid, step=step, qpc=qpc, version=version,
                   heap_base=heap_base, heap_regions=regions)


def write_base(path: Path, pages: dict[int, bytes]) -> None:
    """``base.bin``: every page of the writable range, in order, zlib level 1."""
    out = bytearray()
    for va in _pages():
        raw = pages.get(va, bytes(PAGE))
        if len(raw) != PAGE:
            raise ValueError(f"base page {va:#x} must be {PAGE} bytes")
        comp = zlib.compress(raw, BASE_ZLIB_LEVEL)
        out += struct.pack("<III", va, len(raw), len(comp)) + comp
    path.write_bytes(bytes(out))


def read_base(path: Path, *, strict: bool = True) -> dict[int, bytes]:
    raw = path.read_bytes()
    o, pages = 0, {}
    expected = list(_pages())
    idx = 0
    while o < len(raw):
        if o + 12 > len(raw):
            raise CaptureError(f"{path.name}: truncated record header at {o}")
        va, raw_len, comp_len = struct.unpack_from("<III", raw, o)
        o += 12
        if strict:
            if idx >= len(expected):
                raise CaptureError(f"{path.name}: extra record {va:#x} past the {N_BASE_PAGES}-page range")
            if va != expected[idx]:
                raise CaptureError(f"{path.name}: page {va:#x} out of order (expected {expected[idx]:#x})")
            if raw_len != PAGE:
                raise CaptureError(f"{path.name}: page {va:#x} raw_len {raw_len} != {PAGE}")
        page = _zlib_one(raw[o:o + comp_len], raw_len, f"{path.name} page {va:#x}")
        pages[va] = page
        o += comp_len
        idx += 1
    if strict and idx != len(expected):
        raise CaptureError(f"{path.name}: {idx} pages, expected {N_BASE_PAGES}")
    return pages


# ---------------------------------------------------------------- session on disk
@dataclass
class Session:
    path: Path
    meta: dict

    @property
    def functions(self) -> list[int]:
        return [int(x, 16) if isinstance(x, str) else int(x) for x in self.meta.get("functions", [])]

    def base_pages(self) -> dict[int, bytes]:
        return read_base(self.path / self.meta.get("base", "base.bin"))

    def caps_for(self, addr: int) -> list[Path]:
        return sorted((self.path).glob(f"{addr:08x}_*.cap"))

    def all_caps(self) -> list[Path]:
        return sorted(p for p in self.path.glob("*.cap"))


def open_session(path: Path) -> Session:
    meta = json.loads((path / "session.json").read_text())
    return Session(path=path, meta=meta)


def captures_root(repo: Path) -> Path:
    d = repo / "build" / "captures"
    d.mkdir(parents=True, exist_ok=True)
    return d


def resolve_sessions(names: str, repo: Path) -> list[Session]:
    """``s1+s2`` -> the sessions build/captures/s1, build/captures/s2 (in order)."""
    root = captures_root(repo)
    out, seen = [], set()
    for name in names.split("+"):
        name = name.strip()
        if not name:
            continue
        if not SESSION_NAME_RE.fullmatch(name):
            raise CaptureError(f"illegal session name {name!r} (allowed: letters, digits, _.-)")
        p = root / name
        if not (p / "session.json").exists():
            raise FileNotFoundError(f"no capture session {name!r} under {root}")
        if p.resolve() in seen:                    # the same session named twice counts once
            continue
        seen.add(p.resolve())
        out.append(open_session(p))
    return out


# ---------------------------------------------------------------- x87 image
def _regs10(image: bytes) -> list[bytes]:
    return [image[28 + 10 * k: 38 + 10 * k] for k in range(8)]


def ext80_to_double(raw: bytes) -> float:
    """Decode an 80-bit x87 extended value to the nearest double (for the recon Regs st[] slots)."""
    mant = struct.unpack_from("<Q", raw, 0)[0]
    se = struct.unpack_from("<H", raw, 8)[0]
    sign = -1.0 if se & 0x8000 else 1.0
    exp = se & 0x7FFF
    if exp == 0 and mant == 0:
        return sign * 0.0
    if exp == 0x7FFF:
        if mant & ((1 << 63) - 1):
            return float("nan")
        return sign * float("inf")
    try:
        return sign * mant * 2.0 ** (exp - 16383 - 63)
    except OverflowError:
        return sign * float("inf")


def st_inputs(fnsave: bytes, count: int) -> tuple[list[float], list[bytes]]:
    """The top ``count`` x87 values as (doubles, raw-80-bit), st(0) first. A hardware/WOW64 FNSAVE
    and Unicorn both store st(i) at offset ``28 + 10*i`` in stack order, so no TOP rotation."""
    raws = [fnsave[28 + 10 * i: 38 + 10 * i] for i in range(count)]
    return [ext80_to_double(r) for r in raws], raws


def fnsave_for(st_in: list[float], cw: int, mxcsr: int = 0x1F80) -> tuple[bytes, int]:
    """Build an FNSAVE image for an x87 stack that holds ``st_in`` (st(0) first), set up exactly as
    :meth:`gp4.emu.Machine.call` does (fninit, fldcw, fld each input). Unicorn's FNSAVE output is
    already the hardware stack-order layout, so it is stored verbatim."""
    from unicorn import UC_ARCH_X86, UC_MODE_32, Uc
    from unicorn import x86_const as X
    uc = Uc(UC_ARCH_X86, UC_MODE_32)
    uc.mem_map(0x1000, 0x4000)
    uc.reg_write(X.UC_X86_REG_ESP, 0x3000)
    code = bytearray(b"\xDB\xE3")                          # fninit
    uc.mem_write(0x2000, struct.pack("<H", cw & 0xFFFF))
    code += b"\xD9\x2D" + struct.pack("<I", 0x2000)        # fldcw [0x2000]
    for k, v in enumerate(st_in):                          # st_in[k] at slot k
        uc.mem_write(0x2100 + 8 * k, struct.pack("<d", v))
    for k in reversed(range(len(st_in))):                  # fld slot n-1 .. slot 0, so st0 = st_in[0]
        code += b"\xDD\x05" + struct.pack("<I", 0x2100 + 8 * k)   # fld qword
    code += b"\xDD\x35" + struct.pack("<I", 0x2800)        # fnsave [0x2800]
    code += b"\xF4"                                        # hlt
    uc.mem_write(0x1000, bytes(code))
    try:
        uc.reg_write(X.UC_X86_REG_MXCSR, mxcsr)
    except Exception:
        pass
    uc.emu_start(0x1000, 0x1000 + len(code) - 1)
    img = bytes(uc.mem_read(0x2800, 108))
    try:
        mx = uc.reg_read(X.UC_X86_REG_MXCSR)
    except Exception:
        mx = mxcsr
    return img, mx


# ---------------------------------------------------------------- synthetic generator (tests)
def _generate_case(spec, g, gp4: Binary, globals_info):
    """One generated case, mirroring gp4re.emu.differential's input construction, returned as a
    plain dict so the synthetic generator can snapshot the entry state."""
    import struct as _s
    from .emu import _apply_correlations, _input_value, _push
    from .spec import Arg, ArgType, FLAG_BITS
    from . import input_layouts

    regs, st_in, stack_vals, flags = {}, [], [], 0x202
    input_roots = {}
    if spec.conv == "regs":
        for a in spec.args:
            if a.t.kind == "rel":
                kind, v = "int", (regs[a.t.ref] + g.rng.randint(int(a.t.lo), int(a.t.hi)) * a.t.stride) & 0xFFFFFFFF
            else:
                kind, v = _input_value(g, a, input_roots)
            if a.reg.startswith("st"):
                continue
            input_roots[a.reg] = (v & 0xFFFFFFFF) if kind == "int" else _s.unpack("<I", _s.pack("<f", v))[0]
            if a.reg.startswith("arg"):
                stack_vals.append((kind, v))
            elif a.reg in FLAG_BITS:
                flags = (flags & ~(1 << FLAG_BITS[a.reg])) | ((v & 1) << FLAG_BITS[a.reg])
            else:
                regs[a.reg] = input_roots[a.reg]
        for a in spec.st_inputs:
            _, v = g.value(a)
            st_in.append(float(v))
        stack = _push(stack_vals)
    else:
        vals = []
        for k, a in enumerate(spec.args):
            kind, v = _input_value(g, a, input_roots)
            vals.append((kind, v))
            input_roots[f"arg{k}"] = (v & 0xFFFFFFFF) if kind == "int" else _s.unpack("<I", _s.pack("<f", v))[0]
        stack_vals = list(vals)
        if spec.conv == "thiscall":
            regs["ecx"] = stack_vals.pop(0)[1]
        elif spec.conv == "fastcall":
            for r in ("ecx", "edx"):
                if stack_vals and stack_vals[0][0] == "int":
                    regs[r] = stack_vals.pop(0)[1]
        input_roots.update(regs)
        stack = _push(stack_vals)

    # globals: fuzz + layout + gfields, exactly as differential appends them
    if spec.globals.startswith("fuzz"):
        fuzz_part, _, layout_part = spec.globals.partition("+layout=")
    else:
        fuzz_part, layout_part = "", spec.globals[len("layout="):] if spec.globals.startswith("layout=") else ""
    if spec.globals.startswith("fuzz") and globals_info:
        from .emu import _is_constant
        kind = fuzz_part.split(":", 1)[1] if ":" in fuzz_part else "f32"
        for gaddr in globals_info:
            if _is_constant(gaddr):
                continue
            v = g.scalar(ArgType(kind))
            data = _s.pack("<I", v & 0xFFFFFFFF) if kind == "i32" else _s.pack({"f32": "<f", "f64": "<d"}[kind], v)
            g.buffers.append((gaddr, data))
    if layout_part:
        for layout_name in layout_part.split("+"):
            g.buffers.extend(input_layouts.global_buffers(g, layout_name, gp4, regs=regs))
    if spec.gfields:
        from .spec import _width
        for addr, count, stride, t in spec.gfields:
            for k in range(count):
                a = addr + k * stride
                kind, v = g.value(Arg(t))
                if kind == "f32":
                    data = _s.pack("<f", v)
                elif kind == "f64":
                    data = _s.pack("<d", v)
                else:
                    data = (v & 0xFFFFFFFF).to_bytes(4, "little")[:_width(t)]
                g.buffers.append((a, data))
    _apply_correlations(g, spec, input_roots)
    return {"regs": regs, "flags": flags, "st_in": st_in, "stack": stack, "buffers": list(g.buffers)}


def synth_session(session_dir: Path, addr: int, spec, gp4: Binary, dll: Binary | None, *,
                  count: int = 8, seed: int = 1, fpucw: int = 0x037F, function_starts=None,
                  globals_info=None, notes: str = "synthetic") -> Session:
    """Run ``addr``'s ORIGINAL setup in the emulator on generated inputs and record each entry state
    in the capture format, so the replay path can be exercised without the game. No game bytes are
    emitted for a real build - this is for tests only."""
    from .emu import CaseGen, Machine, STACK_LO, STACK_SIZE, _align
    from .config import oracle

    session_dir.mkdir(parents=True, exist_ok=True)
    cw = spec.fpucw if getattr(spec, "fpucw", None) is not None else fpucw
    m = Machine(gp4, dll, fpucw=cw, function_starts=function_starts)
    m.run_init(list(oracle("init_calls")))
    base_pages = {va: bytes(m.uc.mem_read(va, PAGE)) for va in _pages()}
    write_base(session_dir / "base.bin", base_pages)

    stack_top = STACK_LO + STACK_SIZE
    for i in range(count):
        case_seed = (spec.seed * 1_000_003 + addr * 7919 + i) & 0xFFFFFFFF
        g = CaseGen(spec, case_seed, heap_base=m.stubs.floor)
        case = _generate_case(spec, g, gp4, globals_info or [])
        m.reset()
        heap = []
        delta_pages = {}
        for a, data in case["buffers"]:
            m.uc.mem_write(a, data)
            if WRITABLE_LO <= a < WRITABLE_HI and a + len(data) <= WRITABLE_HI:
                for p in _pages(a & ~(PAGE - 1), _align(a + len(data))):
                    delta_pages[p] = bytes(m.uc.mem_read(p, PAGE))
            else:                                   # out-of-image pointer buffer -> heap record
                heap.append((a, data))
        delta = {p: raw for p, raw in delta_pages.items() if raw != base_pages.get(p, bytes(PAGE))}

        stack_o = case["stack"]
        window = b"\x00\x00\x00\x00" + stack_o       # [ret slot][args...]
        esp = stack_top - 0x1000 - _align(len(window), 16)
        n = min(4096, stack_top - esp)
        window = window[:n].ljust(min(n, len(window)), b"\x00")

        fnsave, mxcsr = fnsave_for(case["st_in"], cw)
        regs = {r: 0 for r in REG_ORDER}
        regs.update(case["regs"])
        regs["esp"] = esp
        regs["eflags"] = case["flags"]

        cap = Capture(func=addr, seq=i, regs=regs, fnsave=fnsave, mxcsr=mxcsr, stack=window,
                      delta=delta, heap=heap, step=i)
        write_capture(session_dir / f"{addr:08x}_{i:06d}.cap", cap)

    meta = {"exe_sha256": hashlib.sha256(gp4.data).hexdigest(),
            "created": time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime()),
            "functions": [addr], "base": "base.bin", "notes": notes}
    (session_dir / "session.json").write_text(json.dumps(meta, indent=1))
    return open_session(session_dir)


# ---------------------------------------------------------------- replay driver
_REGION_SORT_CACHE = {}


def _in_any(regions, va, n) -> bool:
    import bisect
    key = (id(regions), len(regions))
    indexed = _REGION_SORT_CACHE.get(key)
    if indexed is None:
        ordered = sorted(regions)
        starts = [a for a, _sz in ordered]
        max_end = []
        end = 0
        for a, sz in ordered:
            end = max(end, a + sz)
            max_end.append(end)
        indexed = (starts, ordered, max_end, regions)
        _REGION_SORT_CACHE.clear()
        _REGION_SORT_CACHE[key] = indexed
    starts, ordered, max_end = indexed[:3]
    i = bisect.bisect_right(starts, va) - 1
    while i >= 0 and max_end[i] > va:
        a, sz = ordered[i]
        if a <= va and va + n <= a + sz:
            return True
        i -= 1
    return False


ARENA_LO, ARENA_HI = 0x10000, 0x400000    # free address space below the image, for real thread stacks

# Output-only bridges of the sim tick into the renderer and sound (build/research/tick_bridges.json):
# in a replay they return at once, in the original and the reconstruction run alike, because their
# COM objects (Direct3D, DirectSound) live in DLL memory a capture does not contain. Each is a
# pushal..popal glue routine ending in a plain ret. The surface query 0x51fb25, the one bridge
# whose result the physics reads, is NOT stubbed.
REPLAY_STUBS = {
    0x51f391: 0,   # 512x512 sky/cloud grid update (424 functions, Direct3D textures)
    0x51f849: 0,   # pit crew / mechanics animation update (226 functions)
    0x51f1f7: 0,   # per-frame sound (64 functions, DirectSound)
    0x51f299: 0,   # 0x50c980 renderer chain (20 functions)
}


def replay_stubs(target: int) -> dict[int, int]:
    """The bridges a replay of ``target`` skips. A bridge under test is not one of them: the original is entered at
    the stubbed address, so it would return at once while the reconstruction runs its body."""
    return {a: pop for a, pop in REPLAY_STUBS.items() if a != target}


def _ensure_stack(m, esp: int, n: int, stack_regions: list) -> tuple[int, str | None]:
    """Replay the captured window ``[esp, esp+n)`` at its REAL address, because ebp, arguments and
    locals hold real stack pointers that cannot be relocated. A synthetic capture's esp sits inside
    the oracle's own stack region; a real game esp is a low address below the image, so a single
    broad arena ``[0x10000, 0x400000)`` is mapped once and shared by every capture (the callee frame
    grows below esp into it). Returns ``(stack_top, problem)``; ``stack_top`` is the per-capture
    window top (what gp4.emu.Machine.call reads up to), NOT the whole region."""
    from .emu import PAGE as _P
    window_top = (esp + max(n, _P) + _P - 1) & ~(_P - 1)
    for base, size in m.regions:                   # already mapped: oracle stack (synthetic) or the arena
        if base <= esp and window_top <= base + size:
            return window_top, None
    if not (ARENA_LO <= esp and window_top <= ARENA_HI):
        return 0, (f"captured esp {esp:#010x} is outside the low-stack arena "
                   f"[{ARENA_LO:#x},{ARENA_HI:#x}) and is not in any mapped region")
    try:
        from unicorn import UC_PROT_ALL
        m.uc.mem_map(ARENA_LO, ARENA_HI - ARENA_LO, UC_PROT_ALL)
    except Exception as e:
        return 0, f"cannot map the low-stack arena [{ARENA_LO:#x},{ARENA_HI:#x}): {e}"
    m.regions.append((ARENA_LO, ARENA_HI - ARENA_LO))
    stack_regions.append((ARENA_LO, ARENA_HI - ARENA_LO))
    return window_top, None


def _protected_ranges(m) -> list[tuple[int, int]]:
    """The emulator's own machinery a captured heap region must never overwrite: the GP4 image,
    the reconstruction DLL, the Regs block, the trap/stub/COM pages and the GDT/TIB."""
    from .emu import GDT_ADDR, REGS_ADDR, TIB_ADDR, TRAP, TRAP_SIZE, PAGE as _P
    out = [(m.gp4.base, m.gp4.base + len(m.gp4.image)), (REGS_ADDR & ~0xFFFF, (REGS_ADDR & ~0xFFFF) + 0x10000),
           (TRAP, TRAP + TRAP_SIZE), (GDT_ADDR, GDT_ADDR + _P), (TIB_ADDR, TIB_ADDR + _P)]
    if m.dll is not None:
        out.append((m.dll.base, m.dll.base + len(m.dll.image)))
    return out


def _ensure_heap(m, cap: Capture) -> list[str]:
    """Map the pages of a capture's heap regions that the machine does not have yet (zero pristine,
    so the per-case reset clears them). Regions overlapping the emulator's own machinery are
    refused and reported; the cases that read them then fault as unmapped and are invalid."""
    from unicorn import UC_PROT_ALL
    from .emu import PAGE as _P
    problems, guard = [], _protected_ranges(m)
    for va, raw in cap.heap:
        lo, hi = va & ~(_P - 1), (va + len(raw) + _P - 1) & ~(_P - 1)
        if any(a < hi and lo < b for a, b in guard):
            problems.append(f"heap region {va:#010x}+{len(raw):#x} overlaps the emulator's own memory")
            continue
        page = lo
        while page < hi:
            if _in_any(m.regions, page, _P):
                page += _P
                continue
            run = page
            while run < hi and not _in_any(m.regions, run, _P):
                run += _P
            m.uc.mem_map(page, run - page, UC_PROT_ALL)
            m.regions.append((page, run - page))
            page = run
    return problems


DERIVE_PER_PARENT = 22       # entry states taken from one parent run (one per car for per-car routines)
DERIVE_MAX = 400             # derived cases per function and session


class _DirtyPageCache:
    """Incremental snapshot of a Machine's dirty pages during one parent run.

    A sim parent can dirty thousands of heap/data pages before reaching a per-car target dozens of
    times. Reading every dirty page at every entry multiplied the capture derivation by the hit count
    (and was the item-40 hour-long profile). Machine.write_marks revisions let each page be reread
    only after a write; equal page contents share one bytes object through ``versions``.
    """

    def __init__(self, uc, machine):
        self.uc, self.machine = uc, machine
        self.pages: dict[int, bytes] = {}
        self.marks: dict[int, int] = {}
        self.versions: dict[bytes, bytes] = {}

    def snapshot(self) -> dict[int, bytes]:
        out = {}
        marks = getattr(self.machine, "write_marks", {})
        for pg in self.machine.dirty:
            mark = marks.get(pg, 0)
            if pg not in self.pages or self.marks.get(pg) != mark:
                raw = bytes(self.uc.mem_read(pg, PAGE))
                self.pages[pg] = self.versions.setdefault(raw, raw)
                self.marks[pg] = mark
            out[pg] = self.pages[pg]
        return out


def _fnsave_of(m, ctx) -> bytes:
    """The exact 108-byte FNSAVE image of a saved CPU context: restore it and run fnsave/frstor in
    the emulator (Unicorn's register API drops the 80-bit exponents)."""
    from .emu import STUB, TRAP
    buf = TRAP + 0xD00
    m.uc.context_restore(ctx)
    code = b"\xDD\x35" + struct.pack("<I", buf) + b"\xDD\x25" + struct.pack("<I", buf)
    m.uc.mem_write(STUB, code)
    m.uc.ctl_remove_cache(STUB, STUB + len(code))
    m.uc.emu_start(STUB, STUB + len(code), count=2)
    return bytes(m.uc.mem_read(buf, 108))


def _pristine_page(m, pg: int) -> bytes:
    from .emu import PAGE as _P
    for a, n in m.regions:
        if a <= pg < a + n:
            data = m.pristine.get(a)
            return data[pg - a: pg - a + _P] if data is not None else _ZERO_PAGE
    return bytes(_P)


def _uc_write(uc, addr: int, data) -> None:
    uc.mem_write(addr, data.tobytes() if isinstance(data, memoryview) else data)


def _drop_applied(m) -> None:
    """Undo a previously applied capture state (pages it wrote that are no longer in m.dirty)."""
    applied = getattr(m, "applied_pages", None) or {}
    for pg in set(applied) | set(getattr(m, "cur_overlay", None) or {}):
        _uc_write(m.uc, pg, _pristine_page(m, pg))
    m.applied_pages, m.applied_key, m.parent_pages, m.cur_overlay = {}, None, {}, {}


def _apply_once(m, base_pages, cap) -> list[str]:
    """Apply a capture's state from scratch and make it the baseline: the pages it wrote are kept in
    m.applied_pages and taken out of m.dirty, so later runs only track (and restore) their own
    writes. Returns the heap problems."""
    from collections import ChainMap
    from .emu import PAGE as _P
    key = getattr(cap, "parent_key", None)
    if key is not None and getattr(m, "applied_key", None) == key:
        # the parent's state is in place: undo the last run and the last overlay, lay this one on
        parent = m.parent_pages
        for pg in set(m.dirty) | set(m.cur_overlay):
            if _in_any(m.regions, pg, _P):
                _uc_write(m.uc, pg, parent.get(pg) or _pristine_page(m, pg))
        m.dirty.clear()
        m.fault, m.external = None, []
        for pg, raw in cap.overlay.items():
            _uc_write(m.uc, pg, raw)
        m.cur_overlay = cap.overlay
        m.applied_pages = ChainMap(cap.overlay, parent)
        return list(m.parent_problems)
    m.reset()
    _drop_applied(m)
    build = getattr(cap, "materialize", None)
    if build is not None:                       # a derived capture applied from scratch: full images first
        build()
        cap.materialize = None
    desired: dict[int, bytes] = {}
    problems = _apply_state(m, base_pages, cap, desired)
    applied = {}
    for pg in m.dirty:
        raw = desired.get(pg)
        if raw is None or len(raw) != _P:
            raw = bytes(m.uc.mem_read(pg, _P))
        applied[pg] = raw
    m.applied_pages = applied
    m.dirty.clear()
    m.applied_key, m.parent_pages, m.cur_overlay, m.parent_problems = None, m.applied_pages, {}, problems
    return problems


def _restore_run(m) -> None:
    """Back to the applied capture state: rewrite only the pages the last run wrote."""
    from .emu import PAGE as _P
    applied = getattr(m, "applied_pages", None) or {}
    for pg in m.dirty:
        if _in_any(m.regions, pg, _P):
            _uc_write(m.uc, pg, applied.get(pg) or _pristine_page(m, pg))
    m.dirty.clear()
    m.fault = None
    m.external = []


def derive_captures(m, parent_caps, base_pages, target: int, *, maxinsn: int, per_parent: int = DERIVE_PER_PARENT,
                    limit: int = DERIVE_MAX, stack_regions=None, note=None, ticks: int = 1, every: int = 1):
    """Entry states of ``target`` reached by the ORIGINAL parent (e.g. the sim step 0x4362cd) run
    from each captured parent state: registers, the full x87 image, the stack window and every
    image/heap page the parent changed before the call. Output-only bridges stay stubbed
    (REPLAY_STUBS). Returns in-memory Capture objects in the parent's format.

    ticks > 1 (spec forward=<ticks>:<every>): the parent - a tick such as Sim_Tick 0x40f943 - is
    run that many times in a row from the captured state, each call entered like the captured one
    (registers, caller's frame, x87 image), the game state carried over; entries are taken on
    every `every`-th tick, at most per_parent per tick. These are states the original computed
    from a real one with the controls held as captured (the main loop's input polling, menus and
    rendering do not run between the ticks): marked ``forward`` = the tick, reported apart."""
    from unicorn import UC_HOOK_CODE
    from unicorn import x86_const as X
    from .emu import PAGE as _P, GPR_ID
    produced = 0
    stack_regions = stack_regions if stack_regions is not None else []
    for cap_path in parent_caps:
        if produced >= limit:
            break
        try:
            pcap = read_capture(cap_path)
        except CaptureError as e:
            if note:
                note(f"malformed parent capture {cap_path.name}: {e}")
            continue
        esp = pcap.regs["esp"]
        stack_top, sp = _ensure_stack(m, esp, len(pcap.stack), stack_regions)
        if sp:
            if note:
                note(sp)
            continue
        problems = _apply_once(m, base_pages, pcap)
        if problems:
            if note:
                note(f"parent {cap_path.name}: {problems[0]}")
            continue
        m.applied_key = str(cap_path)              # derived cases below reuse this applied state
        hits = []
        tick, in_tick, full = [0], [0], [False]
        dirty_pages = _DirtyPageCache(m.uc, m)
        bridged = [False]                          # a stubbed bridge ran earlier in this parent run

        def on_entry(uc, address, size, user):
            if tick[0] % every or in_tick[0] >= per_parent:
                return
            regs = {r: uc.reg_read(GPR_ID[r]) for r in GPR_ID}
            regs["esp"] = uc.reg_read(X.UC_X86_REG_ESP)
            regs["eflags"] = uc.reg_read(X.UC_X86_REG_EFLAGS)
            hits.append((regs, uc.context_save(), dirty_pages.snapshot(), tick[0], bridged[0] or m.stubbed_calls > 0))
            in_tick[0] += 1
            if produced + len(hits) >= limit:
                full[0] = True
                uc.emu_stop()
            elif ticks == 1 and in_tick[0] >= per_parent:
                uc.emu_stop()                      # one tick: nothing more to take from this run

        h = m.uc.hook_add(UC_HOOK_CODE, on_entry, begin=target, end=target)
        # normal mode: fast mode is not equivalent (rep-string flag repair, see Machine.set_fast)
        try:
            for t in range(ticks):
                tick[0], in_tick[0] = t, 0
                m.frame_floor = None               # the parent runs on the captured bytes
                r = m.call(pcap.func, regs={r: pcap.regs[r] for r in GPR_ID if r in pcap.regs}, stack=pcap.stack[4:],
                           st_in=[], n_st_out=0, capture_flags=False, maxinsn=maxinsn, input_flags=pcap.regs["eflags"],
                           esp_at=esp + 4, frstor=pcap.fnsave, stack_top=stack_top)
                bridged[0] = bridged[0] or m.stubbed_calls > 0
                if full[0]:
                    break
                if r.status != "ok" and note and not (ticks == 1 and in_tick[0] >= per_parent):
                    note(f"parent run of {cap_path.name} ended {r.status} at tick {t}")
                if ticks == 1 or r.status != "ok":
                    break
        except Exception as e:
            if note:
                note(f"parent {cap_path.name} raised {type(e).__name__}: {e}")
        finally:
            m.uc.hook_del(h)
        parent_pages = m.applied_pages              # the parent's applied state (memory now holds a later one)
        run_lo = _stack_run_lo(pcap.heap, esp)
        for k, (regs, ctx, pages, at_tick, after_bridge) in enumerate(hits):
            fnsave = _fnsave_of(m, ctx)
            resp = regs["esp"]
            n = max(0, min(4096, stack_top - resp))
            stack = b"".join(pages.get(pg) or parent_pages.get(pg) or _pristine_page(m, pg)
                             for pg in range(resp & ~(_P - 1), (resp + n + _P - 1) & ~(_P - 1), _P))
            stack = stack[resp & (_P - 1): (resp & (_P - 1)) + n]
            dc = Capture(func=target, seq=produced, regs=regs, fnsave=fnsave, mxcsr=pcap.mxcsr,
                         stack=stack, delta={}, heap=[], tid=pcap.tid, step=pcap.step, qpc=pcap.qpc)
            dc.parent_key, dc.overlay, dc.forward = str(cap_path), pages, at_tick
            dc.after_bridge, dc.stack_lo = after_bridge, run_lo
            dc.materialize = _materializer(dc, cap_path, pages, base_pages)
            produced += 1
            yield dc


def _spread(caps: list) -> list:
    """The parent captures in spread order - first, last, middle, then the quarter points and so
    on - so the derive limit samples the whole session, not only its start; none is dropped."""
    n = len(caps)
    if n <= 2:
        return list(caps)
    order, seen, spans = [0, n - 1], {0, n - 1}, [(0, n - 1)]
    while spans:
        nxt = []
        for lo, hi in spans:
            mid = (lo + hi) // 2
            if mid not in seen:
                seen.add(mid)
                order.append(mid)
            if mid - lo > 1:
                nxt.append((lo, mid))
            if hi - mid > 1:
                nxt.append((mid, hi))
        spans = nxt
    order += [k for k in range(n) if k not in seen]
    return [caps[k] for k in order]


_CALL_GRAPH: dict[int, list[int]] | None = None


def _reaches(parent: int, target: int, avoid: frozenset = frozenset()) -> bool:
    """A direct call/tail-call path from ``parent`` to ``target`` in the analysis call graph that
    enters no function in ``avoid``. A session snapshots several functions (sim step, tick, session
    start, track build); only the parents that can reach the target are worth running."""
    global _CALL_GRAPH
    if _CALL_GRAPH is None:
        import sqlite3
        db = Path(__file__).resolve().parent.parent / "state" / "gp4re.sqlite"
        _CALL_GRAPH = {}
        if db.exists():
            con = sqlite3.connect(f"file:{db}?mode=ro", uri=True)
            for src, dst in con.execute("SELECT src, dst FROM edges"):
                _CALL_GRAPH.setdefault(src, []).append(dst)
            con.close()
    seen, todo = {parent}, [parent]
    while todo:
        for nxt in _CALL_GRAPH.get(todo.pop(), ()):
            if nxt == target:
                return True
            if nxt not in seen and nxt not in avoid:
                seen.add(nxt)
                todo.append(nxt)
    return False


def _stack_run_lo(heap, esp: int) -> int | None:
    """Lowest address of the run of captured memory that holds esp (the thread stack's committed
    part, guard page excluded by the hook): below it lies other memory, which is compared."""
    runs = sorted((va, va + len(raw)) for va, raw in heap)
    lo = None
    for a, b in runs:
        if a <= esp < b:
            lo = a
            break
    if lo is None:
        return None
    changed = True
    while changed:
        changed = False
        for a, b in runs:
            if a < lo <= b:
                lo, changed = a, True
    return lo


def _heap_state_token(va: int, raw):
    if isinstance(raw, LazyHeapRegion):
        return raw.state_key()
    return (va, len(raw), hash(raw))


def _state_key(cap) -> int:
    """Identity of a replay state: entry registers, x87 image, stack window and (derived) the pages
    laid over the parent, or (captured) its own delta and heap - two equal keys are one state."""
    pages = getattr(cap, "overlay", None)
    if pages is not None:
        memory_key = frozenset((pg, hash(raw)) for pg, raw in pages.items())
    else:
        memory_key = (frozenset((pg, hash(raw)) for pg, raw in cap.delta.items()),
                      frozenset(_heap_state_token(va, raw) for va, raw in cap.heap))
    return hash((tuple(sorted(cap.regs.items())), cap.fnsave, cap.stack, getattr(cap, "parent_key", None) is None,
                 memory_key))


def _materializer(dc, parent, pages, base_pages):
    """A derived capture's full delta and heap images, built only when it must be applied from
    scratch (the replay normally lays its page overlay on the parent's applied state). ``parent``
    is the parent Capture in tests, or its path in production: the rare scratch application rereads
    it instead of every derived case keeping tens of megabytes of parent heap alive."""
    from .emu import PAGE as _P

    def build():
        pcap = read_capture(parent) if isinstance(parent, Path) else parent
        delta = dict(pcap.delta)
        for pg, raw in pages.items():
            if WRITABLE_LO <= pg < WRITABLE_HI:
                if raw != base_pages.get(pg):
                    delta[pg] = raw
                else:
                    delta.pop(pg, None)
        heap = []
        for va, raw in pcap.heap:              # chunks the parent wrote before the call: current bytes
            lo, hi = va & ~(_P - 1), va + len(raw)
            touched = [pg for pg in range(lo, hi, _P) if pg in pages]
            if touched and isinstance(raw, LazyHeapRegion):
                overlay = dict(raw.overlays)
                for pg in touched:
                    a, b = max(pg, va), min(pg + _P, hi)
                    if a == pg and b == pg + _P:
                        overlay[pg] = pages[pg]
                    else:
                        page = bytearray(raw._page(pg))
                        page[a - pg: b - pg] = pages[pg][a - pg: b - pg]
                        overlay[pg] = bytes(page)
                raw = LazyHeapRegion(va, len(raw), raw.base, overlay, raw.base_key)
            elif touched:
                buf = bytearray(raw)
                for pg in touched:
                    a, b = max(pg, va), min(pg + _P, hi)
                    buf[a - va: b - va] = pages[pg][a - pg: b - pg]
                raw = bytes(buf)
            heap.append((va, raw))
        dc.delta, dc.heap = delta, heap
    return build


def _heap_slice(raw, offset: int, size: int) -> bytes:
    if isinstance(raw, LazyHeapRegion):
        return raw.read(offset, size, share=True)
    return raw[offset:offset + size]


def _apply_state(m, base_pages: dict[int, bytes], cap: Capture,
                 desired_pages: dict[int, bytes] | None = None) -> list[str]:
    """Overlay base+delta onto the writable image and restore heap regions. Returns a list of
    out-of-image heap regions that are not mapped (reported, not applied). When desired_pages is
    given it receives the already-existing immutable bytes of every whole page written here."""
    from .emu import PAGE as _P
    problems = _ensure_heap(m, cap)
    partial = set()

    def remember(pg: int, pos: int, data: bytes) -> None:
        if desired_pages is None:
            return
        if pos == pg and len(data) == _P and pg not in partial:
            desired_pages[pg] = data
        else:
            partial.add(pg)
            desired_pages.pop(pg, None)

    for va in _pages():
        desired = cap.delta.get(va) or base_pages.get(va)
        if desired is None:
            continue
        if bytes(m.uc.mem_read(va, _P)) != desired:
            _uc_write(m.uc, va, desired)
            m.dirty.add(va)
            if desired_pages is not None:
                desired_pages[va] = desired
    for va, raw in cap.heap:
        # page by page: a chunk may straddle two mapped regions (adjacent heap allocations, or
        # game memory next to the oracle's own stack area, which a real-stack replay never uses)
        if all(_in_any(m.regions, pg, _P) for pg in range(va & ~(_P - 1), va + len(raw), _P)):
            pos, end = va, va + len(raw)
            while pos < end:
                pg = pos & ~(_P - 1)
                nxt = min(pg + _P, end)
                off = pos - pg
                data = _heap_slice(raw, pos - va, nxt - pos)
                cur = bytes(m.uc.mem_read(pg, _P))
                if cur[off:off + len(data)] != data:
                    _uc_write(m.uc, pos, data)
                    m.dirty.add(pg)
                    remember(pg, pos, data)
                pos = nxt
        elif not any(p.startswith(f"heap region {va:#010x}") for p in problems):
            problems.append(f"heap region {va:#010x}+{len(raw):#x} not mapped")
    # Captured heap regions are pre-existing process-heap allocations. A replayed target may
    # legitimately resize or free one; v2 regions (and generated v1 buffers) carry their sizes.
    m.stubs.input_blocks = {va: len(raw) for va, raw in cap.heap}
    return problems


def _coverage(gp4, addr, function_starts):
    """Target coverage with lead exemptions applied, mirroring gp4re.emu.differential. Returns
    (cov, seeded_branches) or (None, reason)."""
    from .emu import (target_coverage, Coverage, _coverage_exemptions, _dead_directions)
    try:
        cov = target_coverage(gp4, addr, function_starts)
    except (ValueError, SystemExit) as e:
        return None, f"coverage unavailable: {e}"
    exempt = (_coverage_exemptions(addr) | cov.traps) & cov.blocks
    seeded = {d for d in _dead_directions(addr) if d[0] in cov.branches or d[0] in cov.conds}
    if exempt:
        starts = sorted(cov.blocks)

        def _block_of(va):
            prior = [b for b in starts if b <= va]
            return prior[-1] if prior else None
        dead_branches = {va for va in list(cov.branches) + list(cov.conds) if _block_of(va) in exempt}
        for va, (taken, fall) in cov.branches.items():
            for direction, tgt in ((True, taken), (False, fall)):
                if va in dead_branches or tgt in exempt:
                    seeded.add((va, direction))
        for va in cov.conds:
            if va in dead_branches:
                seeded |= {(va, True), (va, False)}
        cov = Coverage(cov.insns, cov.blocks - exempt, cov.branches, cov.constants, cov.conds)
    return cov, seeded


def replay_differential(gp4: Binary, dll: Binary, rec, spec, sessions, *, fpucw: int,
                        function_starts=None, hidden_inputs: bool = True, probe: bool = False) -> dict:
    """Run every capture of ``rec.addr`` in ``sessions`` through the original and the reconstruction
    from the captured state and compare with the same rules as gp4re.emu.differential. ``probe``
    runs only the original (validity + coverage of the captured states). Returns a dict with
    ``replay_cases/replay_passed/replay_invalid/replay_reasons``, a coverage summary and ``status``."""
    import struct as _s
    from .emu import (Machine, REGS_ADDR, REGS_SIZE, STACK_LO, STACK_SIZE, TRAP, TRAP_SIZE,
                      GPRS, CANARY)
    from .config import oracle

    m = Machine(gp4, dll, fpucw=spec.fpucw if spec.fpucw is not None else fpucw,
                function_starts=function_starts)
    m.drop_data_input_tracking()
    m.stub_returns = replay_stubs(rec.addr)      # output-only bridges return at once (both runs)
    spec_stubcalls = getattr(spec, "stubcalls", ())
    if spec_stubcalls:
        m.stub_returns.update((a, 0) for a in spec_stubcalls)
        m.modelled_stubcalls.update(spec_stubcalls)
    if getattr(spec, "models", ()):
        from . import calleemodel
        m.callee_models.update(calleemodel.load(rec.addr, spec.models))
        m.stop_calls = spec.stop
    m.stubs.com.failures = spec.comfail
    init_problems = m.run_init(list(oracle("init_calls")))
    if init_problems:
        return {"replay_cases": 0, "replay_passed": 0, "replay_invalid": 0, "status": "inconclusive",
                "replay_reasons": {"init failed": 1}, "coverage": None}
    m.stubs.alloc_fail = spec.allocfail
    m.stubs.alloc_fail_pin = spec.allocfail_at
    m.stack_fill = spec.stackfill
    m.stubs.file_rules = FileRules(spec.files) if spec.files else None

    cov, cov_extra = _coverage(gp4, rec.addr, function_starts)
    if cov is None:
        return {"replay_cases": 0, "replay_passed": 0, "replay_invalid": 0, "status": "inconclusive",
                "replay_reasons": {cov_extra: 1}, "coverage": None, "reason": cov_extra}
    m.coverage = cov
    seen_blocks: set = set()
    seen_branches: set = set(cov_extra)
    n_points = len(cov.branches) + len(cov.conds)

    stack_regions: list = []
    harness_exclude = [(REGS_ADDR & ~0xFFFF, (REGS_ADDR & ~0xFFFF) + 0x10000), (TRAP, TRAP + TRAP_SIZE)]

    ret_float = spec.ret in ("f32", "f64")
    n_st_out = 1 if ret_float else len(spec.st_outputs)
    from . import liveness as _live          # caller liveness (C6): the same set as differential
    cmp_set = _live.gate_set(gp4, rec.addr, spec)
    capture_flags = spec.conv == "regs" or bool(cmp_set.flags)
    from .emu import flags_not_compared, path_flags_ignored       # flag_exempt.json + the epilogue rule, as differential
    ignored_flags, epi_warning = flags_not_compared(gp4, rec.addr, cmp_set.flags, function_starts)
    exe_sha = hashlib.sha256(gp4.data).hexdigest()

    replay_passed = replay_invalid = 0
    reasons: dict[str, int] = {}
    fail = None
    base_cache: dict[int, dict[int, bytes]] = {}
    cases = 0

    cat_cases = {"real": 0, "extra": 0}
    cat_passed = {"real": 0, "extra": 0}
    cat_gaps = {"real": 0, "extra": 0}
    cat = ["real"]                                 # the current case's category (see _case_category)

    def note_invalid(why: str):
        nonlocal replay_invalid
        replay_invalid += 1
        reasons[why] = reasons.get(why, 0) + 1
        if why.startswith(GAP_PREFIX):
            cat_gaps[cat[0]] += 1

    derived_cases = forward_cases = forward_passed = ni_checked = duplicates = 0
    seen_states: set = set()
    for sess in sessions:
        caps = sess.caps_for(rec.addr)
        listed = [int(f, 16) if isinstance(f, str) else int(f) for f in sess.meta.get("functions", [])]
        # derive from parents when the function's own captures are fewer than T1r needs
        parents = [] if len(caps) >= T1R_MIN else [f for f in listed if f != rec.addr and sess.caps_for(f)]
        indexed = [f for f in derived_parents(sess, rec.addr) if f in parents]
        reaching = [f for f in parents if _reaches(f, rec.addr)]
        if indexed:
            # `gp4re capture derive` saw these parents' original runs enter the function: exactly the
            # ones to derive from (indirect calls included, which the static check cannot follow)
            parents = indexed
        elif reaching:
            # a parent whose every static path to the target runs through another listed parent or a
            # stubbed bridge adds nothing of its own (the states come through that parent, or never)
            cut = frozenset(REPLAY_STUBS)
            parents = [p for p in reaching if _reaches(p, rec.addr, avoid=(frozenset(reaching) - {p}) | cut)]
        elif read_derived(sess):
            # no static path, and the index (which ran up to DERIVE_INDEX_PARENTS snapshots of every captured
            # function) saw no run enter it: its own captures are all there is. Trying every snapshot of the
            # session again, 2,000 for a function of the menus, found nothing and took hours.
            parents = []
        # no static path at all (an indirect call) in a session without an index: every listed parent is tried
        if not caps and not parents:
            continue
        sess_sha = str(sess.meta.get("exe_sha256", "") or "")
        unusable = None
        if sess_sha and sess_sha != exe_sha:
            unusable = f"session {sess.path.name}: exe_sha256 mismatch (captured {sess_sha[:12]}..)"
        elif id(sess) not in base_cache:
            try:
                base_cache[id(sess)] = sess.base_pages()
            except CaptureError as e:
                unusable = f"session {sess.path.name}: base.bin invalid: {e}"
        if unusable:                               # counted invalid whether its states are captured or derived
            n_bad = max(len(caps), 1)
            cases += n_bad
            cat_cases["real"] += n_bad
            cat[0] = "real"
            for _ in range(n_bad):
                note_invalid(unusable)
            continue
        base_pages = base_cache[id(sess)]
        if parents:                                # derive the entry states from the parent snapshots
            import itertools
            own = list(caps)
            entries = read_entries(sess) if spec.forward[0] == 1 else {}      # one run per snapshot only
            caps = itertools.chain(own, itertools.chain.from_iterable(
                derive_captures(m, entering_caps(_spread(sess.caps_for(parent)), entries, rec.addr), base_pages, rec.addr, limit=spec.derive or DERIVE_MAX,
                                ticks=spec.forward[0], every=spec.forward[1],
                                maxinsn=_replay_budget(spec) * 4, stack_regions=stack_regions,
                                note=lambda why: reasons.__setitem__(f"derive: {why}", reasons.get(f"derive: {why}", 0) + 1))
                for parent in parents))

        for cap_path in caps:
            forward = isinstance(cap_path, Capture) and getattr(cap_path, "forward", 0) > 0
            if isinstance(cap_path, Capture):
                cap = cap_path
                label = f"{sess.path.name}/derived-{cap.seq}@step{cap.step}" + (f"+t{cap.forward}" if forward else "")
            else:
                label = f"{sess.path.name}/{cap_path.name}"
                try:
                    cap = read_capture(cap_path, expect_func=rec.addr)
                except CaptureError as e:
                    cases += 1
                    cat[0] = "real"
                    cat_cases["real"] += 1
                    note_invalid(f"malformed capture {cap_path.name}: {e}")
                    continue
            key = _state_key(cap)
            if key in seen_states:                 # the same state from another session or parent: once
                duplicates += 1
                continue
            seen_states.add(key)
            cases += 1
            cat[0] = _case_category(cap)
            cat_cases[cat[0]] += 1
            if isinstance(cap_path, Capture):
                derived_cases += 1
                forward_cases += forward

            esp = cap.regs["esp"]
            n = len(cap.stack)
            stack_top, sp = _ensure_stack(m, esp, n, stack_regions)
            if sp:
                note_invalid(sp)
                continue
            # Left out of the memory comparison: the harness (regs block, traps) and the stack the case
            # runs on from the bottom of its captured run (or region) up to the window top - the callee's
            # frames, different in the two runs; the window itself is compared as caller_stack. Every
            # other page - captured heap inside the arena or the oracle's stack range too - is compared.
            run_lo = getattr(cap, "stack_lo", None) if isinstance(cap_path, Capture) else _stack_run_lo(cap.heap, esp)
            region_lo = next((b for b, s in m.regions if b <= esp < b + s), esp & ~(PAGE - 1))
            exclude = harness_exclude + [(max(region_lo, run_lo or region_lo), stack_top)]
            m.digest_excl = exclude
            m.stubs.stack_lo, m.stubs.stack_hi = exclude[-1]
            m.frame_floor = exclude[-1][0]         # both runs' unwritten locals hold one byte (item 54)
            regs_in = {r: cap.regs[r] for r in GPRS if r in cap.regs}
            flags = cap.regs["eflags"]
            cap_cw = _s.unpack_from("<H", cap.fnsave, 0)[0]
            window_args = cap.stack[4:]       # [esp] is the in-game return address; the stub replaces it
            esp_at = esp + 4

            first_setup = [True]
            heap_problems_once = []

            def setup():
                if first_setup[0]:
                    first_setup[0] = False
                    heap_problems_once[:] = _apply_once(m, base_pages, cap)
                else:
                    _restore_run(m)
                return list(heap_problems_once)

            # ---- original
            heap_problems = setup()
            baseline_pages = m.snapshot_dirty(exclude)

            def pristine_of(p, _bl=baseline_pages):
                if p in _bl:
                    return _bl[p]
                if p in m.applied_pages:           # the captured state is the baseline
                    return m.applied_pages[p]
                for a, sz in m.regions:
                    if a <= p < a + sz:
                        data = m.pristine.get(a)
                        return data[p - a: p - a + PAGE] if data is not None else bytes(PAGE)
                return bytes(PAGE)

            m.trace_original = True
            try:
                orig = m.call(rec.addr, regs=regs_in, stack=window_args, st_in=[], n_st_out=n_st_out,
                              capture_flags=capture_flags, maxinsn=_replay_budget(spec), input_flags=flags,
                              esp_at=esp_at, frstor=cap.fnsave, stack_top=stack_top)
            except Exception as e:
                m.trace_original = False
                note_invalid(f"{label}: original raised {type(e).__name__}: {e}")
                continue
            m.trace_original = False
            if orig.status != "ok" or heap_problems:
                note_invalid(_invalid_reason(orig, heap_problems, label))
                continue
            orig.dirty = m.snapshot_dirty(exclude)
            # No absolute st_depth==n_st_out contract here, unlike differential: a REAL captured x87
            # stack may be deeper than the declared inputs (the caller left values below them). The
            # output-depth contract is enforced in _compare instead - for compiled conventions by
            # comparing orig.st_depth to recon.st_depth (both restored from the same captured image),
            # and for regs by comparing each declared st output value.
            seen_blocks.update(orig.blocks)
            seen_branches.update(orig.branches)

            # ---- hidden inputs (vary undeclared GPRs / flags / below-esp stack on the real state):
            # on every case (a dependence may show on any state, not only on new code)
            if hidden_inputs:
                ni_checked += 1
                hp = _replay_hidden(m, rec, spec, cap, regs_in, flags, window_args, esp_at, stack_top,
                                    n_st_out, capture_flags, orig, exclude, pristine_of, setup, cmp_set)
                if hp:
                    fail = {"case": label, "mismatch": f"hidden input: {hp}"}
                    break

            case_set = cmp_set
            if getattr(spec, "models", ()):
                from .emu import CONTRACT, contract_check

                def again():
                    setup()
                    return m.call(rec.addr, regs=regs_in, stack=window_args, st_in=[], n_st_out=n_st_out,
                                  capture_flags=capture_flags, maxinsn=_replay_budget(spec), input_flags=flags,
                                  esp_at=esp_at, frstor=cap.fnsave, stack_top=stack_top)
                missed, case_set = contract_check(m, orig, again, exclude, pristine_of, cmp_set)
                if missed:
                    fail = {"case": label, "mismatch": CONTRACT + missed}
                    break

            if probe:
                replay_passed += 1
                forward_passed += forward
                cat_passed[cat[0]] += 1
                continue

            # ---- reconstruction
            setup()
            if spec.conv == "regs":
                st_vals, st_raw = st_inputs(cap.fnsave, len(spec.st_inputs))
                block = bytearray(REGS_SIZE)
                for k, r in enumerate(GPRS):
                    _s.pack_into("<I", block, 4 * k, cap.regs.get(r, CANARY[r]))
                _s.pack_into("<I", block, 0x1C, flags)
                for k in range(len(spec.st_inputs)):
                    _s.pack_into("<d", block, 0x20 + 8 * k, st_vals[k])
                    block[0x68 + 10 * k: 0x72 + 10 * k] = st_raw[k]
                _s.pack_into("<ii", block, 0x60, len(spec.st_inputs), len(spec.st_outputs))
                _s.pack_into("<II", block, 0x108, (1 << len(spec.st_inputs)) - 1, 0)
                m.uc.mem_write(REGS_ADDR, bytes(block))
                m.dirty.add(REGS_ADDR & ~(PAGE - 1))
                # Regs* sits one dword below the original's argument block, so the args land at the
                # same absolute addresses; the recon runs under the captured control word.
                recon = m.call(rec.impl, regs={}, stack=_s.pack("<I", REGS_ADDR) + window_args,
                               st_in=[], n_st_out=0, capture_flags=False, maxinsn=_replay_budget(spec) * 16,
                               input_flags=flags, esp_at=esp_at - 4, stack_top=stack_top,
                               fpucw_override=cap_cw)
                out_block = bytes(block) if recon.stopped else bytes(m.uc.mem_read(REGS_ADDR, REGS_SIZE))
            else:
                recon = m.call(rec.impl, regs=regs_in, stack=window_args, st_in=[], n_st_out=n_st_out,
                               capture_flags=bool(cmp_set.flags), maxinsn=_replay_budget(spec) * 16,
                               input_flags=flags, esp_at=esp_at, frstor=cap.fnsave, stack_top=stack_top)
                for r in cmp_set.restore:     # the hook puts back the scratch registers the original keeps
                    recon.regs[r] = regs_in.get(r, CANARY[r])
            if recon.status != "ok":
                fail = {"case": label, "mismatch": f"reconstruction {recon.status}: {recon.detail}"}
                break
            recon.dirty = m.snapshot_dirty(exclude)

            problems = _compare(spec, orig, recon, out_block if spec.conv == "regs" else None,
                                m, path_flags_ignored(gp4, rec.addr, orig, case_set.flags, ignored_flags, function_starts),
                                ret_float, n_st_out, pristine_of, window_args, case_set)
            if problems:
                fail = {"case": label, "mismatch": "; ".join(problems[:10])}
                break
            replay_passed += 1
            forward_passed += forward
            cat_passed[cat[0]] += 1

    coverage = {"blocks_hit": len(seen_blocks & cov.blocks), "blocks_total": len(cov.blocks),
                "block_fraction": len(seen_blocks & cov.blocks) / len(cov.blocks) if cov.blocks else 1.0,
                "branch_directions_hit": len(seen_branches), "branch_directions_total": 2 * n_points,
                "branch_fraction": len(seen_branches) / (2 * n_points) if n_points else 1.0}
    cov_ok = (coverage["block_fraction"] >= float(oracle("min_block_coverage")) and
              coverage["branch_fraction"] >= float(oracle("min_branch_coverage")))

    if fail is not None:
        status = "fail"
    elif replay_passed and replay_invalid == 0:      # the replay alone; T1r has its own rule (t1r_evidence)
        status = "pass" if cov_ok else "inconclusive"
    else:
        status = "inconclusive"
    out = {"replay_cases": cases, "replay_passed": replay_passed, "replay_invalid": replay_invalid,
           "replay_reasons": reasons, "status": status, "coverage": coverage, "coverage_ok": cov_ok,
           "replay_derived": derived_cases, "replay_forward": forward_cases, "replay_forward_passed": forward_passed,
           "replay_ni_checked": ni_checked, "replay_duplicates": duplicates,
           "replay_real": {"cases": cat_cases["real"], "passed": cat_passed["real"], "gaps": cat_gaps["real"]},
           "replay_extra": {"cases": cat_cases["extra"], "passed": cat_passed["extra"], "gaps": cat_gaps["extra"]},
           "_seen": {"blocks": sorted(seen_blocks & cov.blocks), "branches": sorted(seen_branches),
                     "n_blocks": len(cov.blocks), "n_points": n_points}}
    if epi_warning and not probe:
        out["warnings"] = [epi_warning]
    if fail is not None:
        out["replay_fail"] = fail
    elif status == "inconclusive" and replay_passed and not cov_ok:
        out["reason"] = ("insufficient target-body coverage from the captured states "
                         f"(blocks {coverage['block_fraction']:.0%}, branches {coverage['branch_fraction']:.0%}): "
                         "capture more frames or add a coverage exemption")
    return out


def fold_into_gate(gate: dict, gp4, dll, rec, spec, sessions, *, fpucw, function_starts) -> dict:
    """Merge a replay run into an existing emu gate dict (generated cases already ran). A replay
    mismatch fails the whole gate; replay does not UPGRADE an inconclusive generated gate - that is
    the lead's acceptance policy (use the replay-only gate, ``--cases 0``, for stuck functions)."""
    rep = replay_differential(gp4, dll, rec, spec, sessions, fpucw=fpucw, function_starts=function_starts)
    gate = dict(gate)
    for k in ("replay_cases", "replay_passed", "replay_invalid", "replay_reasons"):
        gate[k] = rep[k]
    for k in ("replay_forward", "replay_forward_passed", "replay_real", "replay_extra", "replay_duplicates"):
        if rep.get(k):
            gate[k] = rep[k]
    gate["replay_coverage"] = rep.get("coverage")
    gate["_replay_seen"] = rep.get("_seen")
    warnings = set(gate.get("warnings") or []) | set(rep.get("warnings") or [])
    if rep["replay_cases"] == 0:
        warnings.add("--replay named a session with no captures for this function: no replay evidence was added")
    if rep.get("replay_fail"):
        gate["status"] = "fail"
        gate["replay_fail"] = rep["replay_fail"]
        prev = gate.get("reason")
        gate["reason"] = (f"replay case {rep['replay_fail']['case']}: {rep['replay_fail']['mismatch']}"
                          + (f" (also: {prev})" if prev else ""))
    else:
        _t1r_upgrade(gate, rep)
    if warnings:
        gate["warnings"] = sorted(warnings)
    return gate


T1R_MIN = 8      # replay cases needed (all valid and bit-exact) before T1r can count


def _t1r_upgrade(gate: dict, rep: dict) -> None:
    """Upgrade a generated gate that is inconclusive ONLY because the original could not run every
    generated case (invalid inputs) or because coverage fell short, when the replay of real states
    is complete and clean and the union of both reaches the coverage thresholds."""
    from .config import oracle
    if gate.get("status") not in ("inconclusive", "pass") or "case" in gate or "mismatch" in gate:
        return
    reason = gate.get("reason") or ""
    if reason and "coverage" not in reason:                 # wall clock, x87 contract, layout errors: no
        return
    ok, _why = t1r_evidence(rep)
    if not ok:
        return
    real, extra = rep["replay_real"], rep["replay_extra"]
    a, b = gate.get("_seen") or {}, rep.get("_seen") or {}
    if not a or not b:
        return
    blocks = set(map(int, a["blocks"])) | set(map(int, b["blocks"]))
    dirs = {tuple(x) for x in a["branches"]} | {tuple(x) for x in b["branches"]}
    nb, npts = max(a["n_blocks"], 1), a["n_points"]
    bf, df = len(blocks) / nb, (len(dirs) / (2 * npts) if npts else 1.0)
    gate["union_coverage"] = {"blocks": f"{len(blocks)}/{nb}", "branch_directions": f"{len(dirs)}/{2 * npts}"}
    if bf >= float(oracle("min_block_coverage")) and df >= float(oracle("min_branch_coverage")):
        gaps = real["gaps"] + extra["gaps"]
        note = (f"T1r: {real['passed']} distinct real states bit-exact"
                + (f", {extra['passed']} more derived after a stubbed bridge or forward-simulated by the original"
                   if extra["passed"] else "")
                + f"; {gate.get('passed', 0)} valid generated cases bit-exact, "
                f"{gate.get('invalid', 0)} generated cases invalid for the original; union coverage "
                f"{gate['union_coverage']['blocks']} blocks, {gate['union_coverage']['branch_directions']} directions"
                + (f"; {gaps} state(s) left out: incomplete capture (unmapped memory)" if gaps else "")
                + (f"; {rep['replay_duplicates']} duplicate state(s) counted once" if rep.get("replay_duplicates") else ""))
        external = {k: v for k, v in (gate.get("invalid_reasons") or {}).items() if k.startswith("external")}
        gate["tier"] = "T1r"
        gate.pop("reason", None)
        if external:
            # generated cases that call an unmodelled import were never compared on that path, and no
            # real state reached it (a replay import stop is not a gap): the in-game check stays due
            gate["invalid_reasons"] = external
            gate["note"] = note + "; import paths not compared: pending the in-game check (T2)"
        else:
            gate["status"] = "pass"
            gate["note"] = note


T1R_MAX_GAP = 0.10   # at most this share of the real (and, apart, of the extra) cases may be capture gaps
GAP_PREFIX = "unmapped read at 0x"


def _case_category(cap) -> str:
    """'real': a captured state, or one derived from it by the original before any stubbed bridge ran;
    'extra': derived after a stubbed bridge (memory the real bridge writes is missing) or forward-
    simulated - evidence for coverage, not toward T1R_MIN."""
    if getattr(cap, "parent_key", None) is not None and (getattr(cap, "forward", 0) > 0
                                                          or getattr(cap, "after_bridge", False)):
        return "extra"
    return "real"


def capture_gaps(rep: dict) -> int:
    """Replay cases invalid only because the CAPTURE is incomplete: the original touched memory the
    snapshot does not hold (a heap region released while it was copied, or one the hook leaves out).
    The game ran that state without a fault, so such a case is missing evidence, not evidence
    against the function. Every other invalid reason (imports, timeouts, heap placement) counts.
    Since every run starts clean (Machine.call clears the fault), the reason is the case's own."""
    return sum(n for why, n in (rep.get("replay_reasons") or {}).items() if why.startswith(GAP_PREFIX))


def t1r_evidence(rep: dict) -> tuple[bool, str]:
    """The replay half of T1r: no mismatch, no invalid case other than capture gaps, gaps within
    T1R_MAX_GAP of the real cases and (apart) of the extra ones, and at least T1R_MIN distinct real
    states bit-exact. Coverage is judged by the caller (union with generated cases, or alone)."""
    if rep.get("replay_fail"):
        return False, "a replay case mismatched"
    real = rep.get("replay_real") or {"cases": 0, "passed": 0, "gaps": 0}
    extra = rep.get("replay_extra") or {"cases": 0, "passed": 0, "gaps": 0}
    gaps = real["gaps"] + extra["gaps"]
    if rep.get("replay_invalid", 0) - gaps:
        return False, f"replay cases invalid for the original ({rep.get('replay_reasons')})"
    if real["gaps"] > real["cases"] * T1R_MAX_GAP or extra["gaps"] > extra["cases"] * T1R_MAX_GAP:
        return False, f"too many incomplete captures ({real['gaps']} of {real['cases']} real, {extra['gaps']} of {extra['cases']} other)"
    if real["passed"] < T1R_MIN:
        return False, f"{real['passed']} distinct real states bit-exact, {T1R_MIN} needed"
    return True, ""


def replay_only_gate(gp4, dll, rec, spec, sessions, *, fpucw, function_starts) -> dict:
    """An emu gate built from replay alone (cases=0): no generated inputs were run. Used to judge a
    stuck sim function - whose original faults on generated inputs - on real captured frames. A pass
    still requires valid passing cases AND the same target-body coverage differential demands."""
    rep = replay_differential(gp4, dll, rec, spec, sessions, fpucw=fpucw, function_starts=function_starts)
    gate = {"gate": "emu", "status": rep["status"], "cases": 0, "passed": 0, "invalid": 0,
            "replay_only": True, "replay_cases": rep["replay_cases"], "replay_passed": rep["replay_passed"],
            "replay_invalid": rep["replay_invalid"], "replay_reasons": rep["replay_reasons"],
            "coverage": rep.get("coverage"), "_replay_seen": rep.get("_seen")}
    for k in ("replay_real", "replay_extra", "replay_duplicates", "warnings"):
        if rep.get(k):
            gate[k] = rep[k]
    ok, why = t1r_evidence(rep)
    if rep["status"] == "pass" and ok:
        gate["tier"] = "T1r"
        gate["note"] = (f"T1r (replay only, no generated cases): {rep['replay_real']['passed']} distinct real states "
                        f"bit-exact, {rep['replay_extra']['passed']} more derived after a bridge or forward-simulated")
    elif rep["status"] == "pass" or (rep["status"] == "inconclusive" and not rep.get("reason") and not ok):
        gate["status"] = "inconclusive"
        gate["reason"] = why
    if rep.get("replay_fail"):
        gate["replay_fail"] = rep["replay_fail"]
        gate["reason"] = f"replay case {rep['replay_fail']['case']}: {rep['replay_fail']['mismatch']}"
    elif rep["status"] != "pass":
        if rep["replay_cases"] == 0:
            gate["reason"] = "no replay captures for this function in the named session(s)"
        elif rep.get("reason"):
            gate["reason"] = rep["reason"]
        elif rep["replay_invalid"]:
            gate["reason"] = f"every replay case was invalid for the original ({rep['replay_reasons']})"
        else:
            gate["reason"] = "no valid replay cases"
    return gate


def _invalid_reason(orig, heap_problems, label) -> str:
    if heap_problems:
        return f"{label}: {heap_problems[0]}"
    if orig.status == "fault":
        msg = orig.detail
        g = re.search(r"unmapped access at (0x[0-9a-fA-F]+)", msg)
        if g:
            return f"unmapped read at {g.group(1)} (eip {orig.site:#010x})"
        return f"{label}: fault at {orig.site:#010x}"
    if orig.status == "external":
        return f"external: {orig.detail}"
    return f"{label}: {orig.status}"


def _compare(spec, orig, recon, out_block, m, ignored_flags, ret_float, n_st_out, pristine_of, window_args,
             cmp_set=None):
    import struct as _s
    from .emu import (REGS_ADDR, GPRS, STOP_DIFFERS, _double_extended, _float_equal, compare_pages,
                      first_difference, NARROW_RET, caller_stack_difference, dead_frame_pair)
    from .spec import FLAG_BITS
    if cmp_set is None:
        from . import liveness as _live
        cmp_set = _live.compared(spec.conv, spec.ret, _live.Outputs(False, _live.ALL, True, 0))
    problems = [STOP_DIFFERS] if orig.stopped != recon.stopped else []
    if spec.conv == "regs":
        for k, r in enumerate(GPRS):
            rv = _s.unpack_from("<I", out_block, 4 * k)[0]
            bits = cmp_set.regs.get(r, 0)            # live bits only (C6)
            if (rv ^ orig.regs[r]) & bits and not dead_frame_pair(r, orig, orig.regs[r], recon, rv, m.frame_floor):
                problems.append(f"{r}: original {orig.regs[r]:#010x} vs reconstruction {rv:#010x}")
        xout_mask = _s.unpack_from("<I", out_block, 0x10C)[0]
        for k, o in enumerate(spec.st_outputs):
            if (xout_mask >> k) & 1:
                ext = out_block[0xB8 + 10 * k: 0xC2 + 10 * k]
                if ext != orig.st_extended[k]:
                    problems.append(f"{o}: original 80-bit {orig.st_extended[k][::-1].hex()} vs "
                                    f"reconstruction {ext[::-1].hex()}")
                continue
            raw = out_block[0x20 + 8 * k: 0x28 + 8 * k]
            if not _float_equal(orig.st_bits[k], raw, spec.tol):
                problems.append(f"{o}: original {orig.st[k]!r} vs reconstruction "
                                f"{_s.unpack('<d', raw)[0]!r}")
        rflags = _s.unpack_from("<I", out_block, 0x1C)[0]
        for o, bit in FLAG_BITS.items():
            if o in ignored_flags or o not in cmp_set.flags:
                continue
            if ((orig.flags >> bit) & 1) != ((rflags >> bit) & 1):
                problems.append(f"{o}: original {(orig.flags >> bit) & 1} vs reconstruction {(rflags >> bit) & 1}")
    elif spec.ret in ("i32", "u32"):
        if orig.regs["eax"] != recon.regs["eax"]:
            problems.append(f"return eax: original {orig.regs['eax']:#010x} vs reconstruction {recon.regs['eax']:#010x}")
    elif spec.ret in NARROW_RET:
        mask, reg = NARROW_RET[spec.ret]
        if orig.regs["eax"] & mask != recon.regs["eax"] & mask:
            problems.append(f"return {reg}: {orig.regs['eax'] & mask:#x} vs {recon.regs['eax'] & mask:#x}")
    elif spec.ret == "i64":
        if (orig.regs["eax"], orig.regs["edx"]) != (recon.regs["eax"], recon.regs["edx"]):
            problems.append("return edx:eax differs")
    elif ret_float:
        equal = (orig.st_extended[0] == recon.st_extended[0] if spec.tol == 0 else
                 _float_equal(orig.st_bits[0], recon.st_bits[0], spec.tol, 4 if spec.ret == "f32" else 8))
        if not equal:
            problems.append(f"return st0: original {orig.st[0]!r} vs reconstruction {recon.st[0]!r}")
    if spec.conv != "regs":
        if orig.st_depth != recon.st_depth:
            problems.append(f"x87 stack depth: {orig.st_depth} vs {recon.st_depth}")
        if orig.fpucw != recon.fpucw:
            problems.append(f"x87 control word: original {orig.fpucw:#x} vs reconstruction {recon.fpucw:#x}")
        for r in ("ebx", "esi", "edi", "ebp"):
            if orig.regs[r] != recon.regs[r]:
                problems.append(f"callee-saved {r}: {orig.regs[r]:#010x} vs {recon.regs[r]:#010x}")
        for r in ("eax", "ecx", "edx"):              # scratch bits some caller reads (C6)
            bits = cmp_set.regs.get(r, 0)
            if (orig.regs[r] ^ recon.regs[r]) & bits and not dead_frame_pair(
                    r, orig, orig.regs[r], recon, recon.regs[r], m.frame_floor):
                problems.append(f"{r} (read by a caller, live bits {bits:#010x}): {orig.regs[r]:#010x} vs "
                                f"{recon.regs[r]:#010x}")
        for o, bit in FLAG_BITS.items():
            if o in cmp_set.flags and o not in ignored_flags and ((orig.flags ^ recon.flags) >> bit) & 1:
                problems.append(f"{o} (read by a caller): {(orig.flags >> bit) & 1} vs {(recon.flags >> bit) & 1}")
    # stack balance / pop contract, mirroring differential
    if spec.conv == "regs" and (window_args or spec.pop):
        if orig.stack_delta != spec.pop:
            problems.append(f"stack balance: the original pops {orig.stack_delta} bytes but the spec "
                            f"declares pop={spec.pop}")
        if recon.stack_delta != 0:
            problems.append(f"stack balance: the reconstruction must be __cdecl (ESP delta {recon.stack_delta})")
    elif spec.conv != "regs" and orig.stack_delta != recon.stack_delta:
        problems.append(f"stack balance: original ESP delta {orig.stack_delta} vs reconstruction {recon.stack_delta}")
    if spec.conv == "regs":
        live_recon = bytes(m.uc.mem_read(orig.esp, len(orig.caller_stack)))
    else:
        live_recon = recon.caller_stack
    dead = cmp_set.dead(spec)                        # its own incoming arguments, which no caller reads again
    if orig.caller_stack[dead:] != live_recon[dead:]:
        problems.append(caller_stack_difference(orig.esp + dead, orig.caller_stack[dead:], live_recon[dead:]))
    problems += compare_pages(orig.dirty, recon.dirty, pristine_of, spec.tol, frame_neutral=True)
    calls_differ = first_difference(orig.stub_log, recon.stub_log)
    if calls_differ:
        problems.insert(0, calls_differ)
    return problems


def _replay_hidden(m, rec, spec, cap, regs_in, flags, window_args, esp_at, stack_top,
                   n_st_out, capture_flags, orig, exclude, pristine_of, setup, cmp_set=None):
    """A bounded hidden-input check on the captured state: vary each UNDECLARED GPR and flag, and
    the uninitialised stack just below esp, and confirm the original's outputs do not move. A
    variation that itself faults is a dependence (differential fails it too)."""
    import random
    from .emu import PAGE as _P, GPRS, CANARY, compare_pages, first_difference, _ni_problems
    from .spec import FLAG_BITS
    if spec.conv == "regs":
        declared_regs = {a.reg for a in spec.args if a.reg in GPRS}
        declared_flags = {a.reg for a in spec.args if a.reg in FLAG_BITS}
    elif spec.conv == "thiscall":
        declared_regs, declared_flags = {"ecx"}, set()
    elif spec.conv == "fastcall":
        declared_regs, declared_flags = {"ecx", "edx"}, set()
    else:
        declared_regs, declared_flags = set(), set()
    rng = random.Random((cap.func * 2654435761 ^ cap.seq) & 0xFFFFFFFF)
    entry = {r: regs_in.get(r, CANARY[r]) for r in GPRS}

    free_regs = [r for r in GPRS if r not in declared_regs and r != "esp"]
    free_flags = [bit for o, bit in FLAG_BITS.items() if o not in declared_flags]
    singles = [(r, {**regs_in, r: rng.getrandbits(32)}, flags, None) for r in free_regs]
    singles += [(o, regs_in, flags ^ (1 << bit), None) for o, bit in FLAG_BITS.items() if o not in declared_flags]
    singles.append(("undeclared stack", regs_in, flags, rng.randbytes(_P)))  # only [esp-PAGE, esp)

    def run(label, vregs, vflags, noise):
        setup()
        variant = m.call(rec.addr, regs=vregs, stack=window_args, st_in=[], n_st_out=n_st_out,
                         capture_flags=capture_flags, maxinsn=_replay_budget(spec), input_flags=vflags,
                         esp_at=esp_at, frstor=cap.fnsave, stack_top=stack_top, stack_noise=noise)
        if variant.status != "ok":
            return f"{label}: varying it makes the original {variant.status} ({variant.detail})"
        variant.dirty = m.snapshot_dirty(exclude)
        ventry = {r: vregs.get(r, CANARY[r]) for r in GPRS}
        deps = _ni_problems(orig, variant, spec, entry, ventry, flags, vflags, cmp_set)
        deps += compare_pages(orig.dirty, variant.dirty, pristine_of, 0)
        cd = first_difference(_bridge_core(orig.stub_log), _bridge_core(variant.stub_log))
        if cd:
            deps.append(cd)
        return f"{label}: " + "; ".join(deps[:4]) if deps else None

    # Every undeclared input varied at once, in two independent draws (every flag flips in the first,
    # a random half in the second): an output that depends on any of them moves in a draw unless the
    # random values happen to cancel. Only when a draw moves an output are the inputs tried one by one,
    # to name the one; heavy real states (a track build) then cost 2 runs instead of 14.
    draws = []
    for k in range(2):
        vregs = {**regs_in, **{r: rng.getrandbits(32) for r in free_regs}}
        mask = 0
        for bit in free_flags:
            if k == 0 or rng.random() < 0.5:
                mask |= 1 << bit
        draws.append((f"undeclared inputs together (draw {k + 1})", vregs, flags ^ mask, rng.randbytes(_P)))
    found = None
    for d in draws:
        found = run(*d)
        if found:
            break
    if not found:
        return None
    for single in singles:
        named = run(*single)
        if named:
            return named
    return found


def _replay_budget(spec) -> int:
    """Instruction budget of a replay run: spec replay_maxinsn= (real states can need far more than the
    generated cases, e.g. a whole track build), else maxinsn."""
    return getattr(spec, "replay_maxinsn", 0) or spec.maxinsn


def _bridge_core(log: list) -> list:
    """A stub log with the register inputs of stubbed bridge calls left out (see _replay_hidden)."""
    return [(e[0], e[1], e[-1]) if e and e[0] == "bridge" else e for e in log]


# ---------------------------------------------------------------- CLI (wired by emu_patch.py)
def _validate_session_dir(srcp: Path, skipped: list | None = None) -> dict:
    """Parse and strictly validate every file of a capture directory, raising CaptureError on the
    first malformation. Returns the session meta. With `skipped` (a list), a .cap file cut short
    (the game crashed while the writer was finishing it, c1d 2026-12-10) is left out and recorded
    there instead; any other malformation still refuses the session."""
    meta = json.loads((srcp / "session.json").read_text())
    base_name = meta.get("base", "base.bin")
    read_base(srcp / base_name)                 # strict: 1361 ordered pages, each a complete stream
    for p in sorted(srcp.glob("*.cap")):
        m = re.fullmatch(r"([0-9a-fA-F]{8})_(\d{6})\.cap", p.name)
        if not m:
            raise CaptureError(f"{p.name}: name must be <addr8hex>_<seq6>.cap")
        try:
            cap = read_capture(p, expect_func=int(m.group(1), 16), materialize=False)
        except CaptureError as e:
            if skipped is not None and "truncated" in str(e):
                skipped.append(p.name)
                continue
            raise
        if cap.heap_base and not (srcp / f"heap_base_{cap.heap_base}.bin").exists():
            raise CaptureError(f"{p.name}: heap_base_{cap.heap_base}.bin missing")
    for hb in sorted(srcp.glob("heap_base_*.bin")):
        read_heap_base(hb)
    return meta


def cmd_import(src: str, name: str | None, repo: Path, move: bool = False) -> dict:
    """Validate a hook session directory and bring it under build/captures/<name>. move=True
    renames the files instead of copying them (same drive: no second copy on disk)."""
    srcp = Path(src)
    name = name or srcp.name
    if not SESSION_NAME_RE.fullmatch(name):
        raise CaptureError(f"illegal session name {name!r} (allowed: letters, digits, _.-)")
    skipped: list[str] = []
    meta = _validate_session_dir(srcp, skipped)  # refuse anything malformed except cut-short files
    dest = captures_root(repo) / name
    if dest.exists() and any(dest.iterdir()):     # its .cap files belong to another base.bin
        raise CaptureError(f"session {name!r} already exists under {captures_root(repo)}: import it under a new name")
    dest.mkdir(parents=True, exist_ok=True)
    import shutil
    copied = 0
    for p in srcp.iterdir():
        if p.name in skipped:
            continue                                 # left in the hook's folder, not imported
        if p.suffix in (".cap", ".bin", ".json"):
            if move:
                shutil.move(str(p), str(dest / p.name))
            else:
                shutil.copyfile(p, dest / p.name)
            copied += 1
    return {"session": name, "dest": str(dest), "files": copied, "functions": meta.get("functions", []),
            "skipped_truncated": skipped}


def cmd_stats(repo: Path) -> dict:
    root = captures_root(repo)
    out = {"root": str(root), "sessions": []}
    for d in sorted(root.iterdir()):
        if not (d / "session.json").exists():
            continue
        sess = open_session(d)
        caps = sess.all_caps()
        per: dict[str, int] = {}
        for p in caps:
            per[p.name.split("_")[0]] = per.get(p.name.split("_")[0], 0) + 1
        out["sessions"].append({"name": d.name, "captures": len(caps),
                                "functions": [f"0x{int(a):08x}" for a in sess.functions],
                                "per_function": per, "notes": sess.meta.get("notes", "")})
    return out


def cmd_list(addr: int, repo: Path) -> list[dict]:
    root = captures_root(repo)
    rows = []
    for d in sorted(root.iterdir()):
        if not (d / "session.json").exists():
            continue
        sess = open_session(d)
        for p in sess.caps_for(addr):
            try:
                cap = read_capture(p, expect_func=addr, materialize=False)
                rows.append({"session": d.name, "file": p.name, "seq": cap.seq, "step": cap.step,
                             "esp": f"0x{cap.regs['esp']:08x}", "delta_pages": len(cap.delta),
                             "heap": len(cap.heap), "stack_bytes": len(cap.stack)})
            except CaptureError as e:
                rows.append({"session": d.name, "file": p.name, "error": str(e)})
    return rows


# ---------------------------------------------------------------- derived entry states (C1, phase 2)
DERIVED_FILE = "derived.json"
DERIVE_INDEX_PARENTS = 24        # parent captures run per captured function and session (spread order)


def derive_index(sess: Session, gp4: Binary, *, fpucw: int, function_starts: set[int],
                 parents_per_func: int = DERIVE_INDEX_PARENTS, maxinsn: int = 40_000_000,
                 only: set[int] | None = None, log=None, skip: frozenset = frozenset(), record=None) -> dict:
    """Run captured parents through the ORIGINAL from their real state (the replay set-up: init
    calls, REPLAY_STUBS bridges stubbed) and count, for every game function entered on the way,
    how many entry states each parent capture gives it (at most DERIVE_PER_PARENT per parent run,
    DERIVE_MAX per function: the limits replay_differential's derivation uses). These are the
    states replay derives on demand. Returns the derived.json document.
    skip: snapshot names not to run. record(name, functions entered): called for every run that ended by itself. A run that faults (most
    snapshots hold no heap) does so at the same instruction when replay derives from it."""
    from unicorn import UC_HOOK_BLOCK
    from .emu import Machine
    from .config import oracle
    m = Machine(gp4, None, fpucw=fpucw, function_starts=function_starts)
    m.drop_data_input_tracking()
    m.stub_returns = dict(REPLAY_STUBS)
    if m.run_init(list(oracle("init_calls"))):
        raise CaptureError("emulator init calls failed")
    base_pages = sess.base_pages()
    stack_regions: list = []
    callees: dict[int, dict] = {}
    parents_run: dict[str, list[str]] = {}
    starts = frozenset(function_starts)
    for parent in sess.functions:
        if only is not None and parent not in only:
            continue
        caps = _spread(sess.caps_for(parent))[:parents_per_func]
        for cap_path in caps:
            if cap_path.name in skip:
                continue
            try:
                pcap = read_capture(cap_path)
            except CaptureError as e:
                if log:
                    log(f"  {cap_path.name}: malformed ({e})")
                continue
            esp = pcap.regs["esp"]
            stack_top, sp = _ensure_stack(m, esp, len(pcap.stack), stack_regions)
            if sp or _apply_once(m, base_pages, pcap):
                continue
            seen: dict[int, int] = {}

            def on_block(uc, address, size, user, seen=seen):
                if address in starts:
                    seen[address] = seen.get(address, 0) + 1

            h = m.uc.hook_add(UC_HOOK_BLOCK, on_block)
            try:
                from .emu import GPR_ID
                m.frame_floor = None
                r = m.call(pcap.func, regs={k: pcap.regs[k] for k in GPR_ID if k in pcap.regs}, stack=pcap.stack[4:],
                           st_in=[], n_st_out=0, capture_flags=False, maxinsn=maxinsn,
                           input_flags=pcap.regs["eflags"], esp_at=esp + 4, frstor=pcap.fnsave, stack_top=stack_top)
                status = r.status
            except Exception as e:                  # one bad parent never stops the index
                status = f"raised {type(e).__name__}"
            finally:
                m.uc.hook_del(h)
                m.applied_key = None
            parents_run.setdefault(f"0x{parent:08x}", []).append(cap_path.name)
            if record and status in ("ok", "fault", "external"):
                record(cap_path.name, sorted(seen))
            seen.pop(parent, None)                  # the parent's own entry is its capture
            for f, n in seen.items():
                c = callees.setdefault(f, {"states": 0, "parents": set()})
                c["states"] = min(DERIVE_MAX, c["states"] + min(n, DERIVE_PER_PARENT))
                c["parents"].add(parent)
            if log:
                log(f"  {cap_path.name}: {status}, {len(seen)} functions entered")
    return {"version": 1, "session": sess.path.name, "parents_run": parents_run,
            "callees": {f"0x{f:08x}": {"states": c["states"], "parents": sorted(f"0x{p:08x}" for p in c["parents"])}
                        for f, c in sorted(callees.items())}}


def read_derived(sess: Session) -> dict:
    p = sess.path / DERIVED_FILE
    if not p.exists():
        return {}
    try:
        return json.loads(p.read_text()).get("callees", {})
    except (ValueError, OSError):
        return {}


def derived_parents(sess: Session, addr: int) -> list[int]:
    """The captured functions whose original runs entered `addr` (derived.json), or []."""
    row = read_derived(sess).get(f"0x{addr:08x}")
    return [int(p, 16) for p in row["parents"]] if row else []


def states_by_function(repo: Path) -> dict[int, dict]:
    """Every function with real entry states across build/captures: {addr: {"captured": n,
    "derived": n, "sessions": [names]}}. Captured = .cap files of the function itself; derived =
    derived.json counts (the same limits replay uses)."""
    root = captures_root(repo)
    out: dict[int, dict] = {}
    if not root.exists():
        return out
    for d in sorted(root.iterdir()):
        if not (d / "session.json").exists():
            continue
        for p in d.glob("*.cap"):
            m = re.fullmatch(r"([0-9a-fA-F]{8})_\d{6}\.cap", p.name)
            if m:
                row = out.setdefault(int(m.group(1), 16), {"captured": 0, "derived": 0, "sessions": []})
                row["captured"] += 1
                if d.name not in row["sessions"]:
                    row["sessions"].append(d.name)
        for f, c in read_derived(open_session(d)).items():
            row = out.setdefault(int(f, 16), {"captured": 0, "derived": 0, "sessions": []})
            row["derived"] += int(c.get("states", 0))
            if d.name not in row["sessions"]:
                row["sessions"].append(d.name)
    return out


def auto_replay(addr: int, repo: Path) -> str:
    """The sessions holding real entry states of `addr` (its own captures or derived ones), joined
    with '+', for work try/probe to fold into the gate (T1r union coverage) without a --replay."""
    row = states_by_function(repo).get(addr)
    return "+".join(row["sessions"]) if row else ""


ENTRIES_FILE = "entries.json"
ENTRIES_VERSION = 1


def read_entries(sess: Session) -> dict:
    """entries.json as {"caps": [snapshot names whose original run was indexed], "entered": {function:
    [positions in caps]}}, or {} when the session has none (or one of another version)."""
    p = sess.path / ENTRIES_FILE
    try:
        doc = json.loads(p.read_text())
    except (ValueError, OSError):
        return {}
    return doc if doc.get("version") == ENTRIES_VERSION else {}


def entering_caps(caps: list, entries: dict, addr: int) -> list:
    """The parent snapshots to run for the entry states of `addr`: all but those whose indexed run is known
    not to enter it. A snapshot the index does not hold (its run hit the instruction limit, or it is newer than
    the index) is kept, so the states found are the same as without the index. Raise ENTRIES_VERSION when a
    change makes the original run further from a snapshot."""
    if not entries:
        return caps
    known = {name: i for i, name in enumerate(entries["caps"])}
    entered = set(entries["entered"].get(f"0x{addr:08x}", ()))
    return [c for c in caps if known.get(c.name) is None or known[c.name] in entered]


def cmd_entries(names: str, repo: Path, only: str | None = None) -> dict:
    """gp4re capture entries [SESSIONS]: run every parent snapshot once through the original and write
    which functions it entered (entries.json). Resumes: snapshots already in the file are not run again."""
    from . import db as dbm
    from .config import oracle
    from .verify import gp4_binary
    root = captures_root(repo)
    sessions = resolve_sessions(names, repo) if names else [open_session(d) for d in sorted(root.iterdir())
                                                              if (d / "session.json").exists()]
    con = dbm.connect(readonly=True)
    fpucw = dbm.meta_get(con, "fpucw") or oracle("fpu_cw")
    starts = {r[0] for r in con.execute("SELECT addr FROM functions WHERE kind='game'")}
    con.close()
    gp4 = gp4_binary()
    out = []
    for sess in sessions:
        t0 = time.time()
        doc = read_entries(sess) or {"version": ENTRIES_VERSION, "session": sess.path.name, "caps": [], "entered": {}}
        before = len(doc["caps"])

        def save(doc=doc, sess=sess):
            tmp = sess.path / (ENTRIES_FILE + ".tmp")
            tmp.write_text(json.dumps(doc, separators=(",", ":")))
            tmp.replace(sess.path / ENTRIES_FILE)

        def record(cap_name: str, entered, doc=doc, save=save):
            i = len(doc["caps"])
            doc["caps"].append(cap_name)
            for f in entered:
                doc["entered"].setdefault(f"0x{f:08x}", []).append(i)
            if (i + 1) % 10 == 0:
                save()
                print(f"  {sess.path.name}: {i + 1} snapshots, {time.time() - t0:.0f}s", flush=True)

        derive_index(sess, gp4, fpucw=fpucw, function_starts=starts, parents_per_func=1 << 30,
                     only={int(x, 16) for x in only.split(",")} if only else None,
                     skip=frozenset(doc["caps"]), record=record)
        save()
        out.append({"session": sess.path.name, "snapshots": len(doc["caps"]), "new": len(doc["caps"]) - before,
                    "functions": len(doc["entered"]), "seconds": round(time.time() - t0)})
    return {"sessions": out}


def cmd_derive(names: str, repo: Path, only: str | None = None) -> dict:
    """gp4re capture derive [SESSIONS]: write derived.json for each session (all when omitted)."""
    import sqlite3
    from . import db as dbm
    from .config import oracle
    from .verify import gp4_binary
    root = captures_root(repo)
    sessions = resolve_sessions(names, repo) if names else [open_session(d) for d in sorted(root.iterdir())
                                                              if (d / "session.json").exists()]
    con = dbm.connect(readonly=True)
    fpucw = dbm.meta_get(con, "fpucw") or oracle("fpu_cw")
    starts = {r[0] for r in con.execute("SELECT addr FROM functions WHERE kind='game'")}
    con.close()
    gp4 = gp4_binary()
    only_set = {int(x, 16) for x in only.split(",")} if only else None
    out = []
    for sess in sessions:
        t0 = time.time()
        print(f"deriving {sess.path.name} ...", flush=True)
        doc = derive_index(sess, gp4, fpucw=fpucw, function_starts=starts, only=only_set,
                           log=lambda s: print(s, flush=True))
        (sess.path / DERIVED_FILE).write_text(json.dumps(doc, indent=1) + "\n")
        out.append({"session": sess.path.name, "callees": len(doc["callees"]),
                    "parents_run": sum(len(v) for v in doc["parents_run"].values()), "seconds": round(time.time() - t0)})
    return {"sessions": out}


def cmd_states(repo: Path, minimum: int = 8) -> dict:
    """gp4re capture states: how many todo and deferred functions have at least `minimum` real
    entry states (own captures + derived), the count T1r needs (T1R_MIN)."""
    from . import db as dbm
    con = dbm.connect(readonly=True)
    rows = {r[0]: r[1] for r in con.execute("SELECT addr, state FROM ledger WHERE state IN ('todo','deferred')")}
    con.close()
    states = states_by_function(repo)
    out = {"minimum": minimum, "todo": 0, "deferred": 0, "todo_any": 0, "deferred_any": 0, "functions": []}
    for a, st in sorted(rows.items()):
        row = states.get(a)
        if not row:
            continue
        n = row["captured"] + row["derived"]
        out[f"{st}_any"] += 1
        if n >= minimum:
            out[st] += 1
            out["functions"].append({"addr": f"0x{a:08x}", "state": st, "captured": row["captured"],
                                     "derived": row["derived"], "sessions": "+".join(row["sessions"])})
    return out
