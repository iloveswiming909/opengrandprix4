"""Deterministic models of a few Win32 imports for the differential oracle.

Without them every import call ends an emulated run as "external" (an invalid case), so
any function that allocates, frees, logs or reads a clock cannot be checked at T1. The
modelled APIs have no effect outside memory the oracle already compares:

  kernel32  GetProcessHeap, HeapAlloc, HeapFree, HeapReAlloc, HeapSize, HeapValidate,
            OutputDebugStringA, GetTickCount, QueryPerformanceCounter,
            QueryPerformanceFrequency, Sleep, GetSystemTimeAsFileTime (the wall clock behind the CRT's
            clock(): frozen at FT_BASE during the oracle's init calls, so __inittime 0x005dec91 stores
            FT_BASE as the start time and clock() returns the per-case wall_ms; docs/laptop/models/wall-clock.md),
            GlobalAlloc (fixed memory), GlobalFree, GlobalHandle, GlobalMemoryStatus,
            GetLocalTime, GetSystemTime, GetSystemInfo, GetVersion/GetVersionExA (fixed Windows XP SP3),
            FileTimeToLocalFileTime (UTC-local identity) / FileTimeToSystemTime (pure conversion),
            GetTimeZoneInformation (fixed UTC, coherent with the identity conversion),
            CreateFileA, ReadFile, WriteFile, SetFilePointer, GetFileSize, CloseHandle,
            CreateFileMappingA, MapViewOfFile, UnmapViewOfFile (whole file, read-only: D3DX file loads),
            FindFirstFileA, FindNextFileA, FindClose, DeleteFileA, MoveFileA, GetFileAttributesA,
            CreateDirectoryA, SetCurrentDirectoryA, GetCurrentDirectoryA, GetLogicalDrives,
            GetDriveTypeA, GetFullPathNameA (path arithmetic on the run's current directory),
            GetPrivateProfileStringA (seeded per file, section and key; a quarter of the keys are missing)
  user32    GetKeyNameTextA, LoadCursorA, SetCursor, ShowCursor, MapVirtualKeyA, MessageBoxA, MessageBoxExA,
            PostMessageA (queued, no effect here), PeekMessageA (always an empty queue)
  gdi32     SelectObject, SetTextColor, SetBkColor, GetTextExtentPoint32A; fonts and off-screen bitmaps:
            CreateScalableFontResourceA, AddFontResourceA, RemoveFontResourceA, CreateFontA (each fails now and
            then), CreateCompatibleDC, CreateDIBSection (zeroed bits in the stub heap; does not fail), SetTextAlign,
            SetMapMode, GetTextExtentPoint32W, ExtTextOutW (seeded pixels in the selected bitmap), DeleteObject,
            DeleteDC
  winspool  EnumPrintersA (seeded local level-4 printers), OpenPrinterA,
            DocumentPropertiesA (a private DEVMODEA of seeded size), ClosePrinter
  winmm     timeGetTime
  CRT support (single-threaded run): Initialize/Enter/Leave/DeleteCriticalSection (XP field
            semantics), InterlockedIncrement/Decrement/Exchange, GetCurrentThreadId/ProcessId,
            TlsAlloc/GetValue/SetValue/Free (per-run slots), GetLastError/SetLastError,
            VirtualAlloc/VirtualFree (bump allocator in a mapped region; the CRT small-block
            heap), MultiByteToWideChar/WideCharToMultiByte (code page 1252), GetStdHandle,
            GetStartupInfoA (no inherited handles), SetHandleCount, GetModuleFileNameA, GetModuleHandleA (GP4.exe's own image base for NULL or the
            exe's name, 0 for any other module), CreateMutexA
  user32    GetClientRect, ClientToScreen, SetCursorPos
  ole32     CoCreateInstance (CLSID_DirectPlay and CLSID_DirectPlayLobby: gp4re/com_dp.py)
  d3d8      Direct3DCreate8 (the IDirect3D8 it returns and every object made from it: gp4re/com.py)
  dinput8   DirectInput8Create (IDirectInput8A and its devices/effects: gp4re/com_dx.py)
  dsound    #2 DirectSoundEnumerateA, #11 DirectSoundCreate8 (IDirectSound8 and its buffers: gp4re/com_dx.py)
  binkw32   BinkOpen/Close/Wait/DoFrame/NextFrame/Goto/CopyToBuffer/Service/SetVolume
            (seeded video handles with the public width/height/frame header layout)

Enumeration APIs (DirectSoundEnumerateA, the EnumDevices/EnumObjects COM methods) redirect
execution into the caller's callback: the model pushes a frame on _cb_stack, writes a callback
stack frame whose return address is CALLBACK_TRAP, and returns CALLBACK_PENDING so the dispatch
leaves ESP/EIP alone. The guest callback then runs as ordinary code; every return to
CALLBACK_TRAP (gp4re/emu.py _on_import) calls continue_callback, which either dispatches the
next item or completes the API call with the modelled result. Nested enumerations (a callback
that enumerates itself) are handled by the frame stack.

Files are a seeded fake file system private to the run: CreateFileA opens a new file of
seeded size and contents (or fails, sometimes), reads act on it and sometimes fail as an
I/O device error, seeks/sizes act on it, writes are logged by content. A handle in
0x3000..0x3ffc that the run did not open is a file a caller
opened earlier (layouts store such values in handle globals): it gets seeded size and
contents on first use. Any other handle the run did not open is an invalid handle (the
call fails the way Windows fails it). GDI, keyboard and message-box results are seeded values.

Each run starts from the same stub state (a per-case seed shared by the original and the
reconstruction runs of a case), so equal call sequences see equal results: the heap is a
bump allocator in its own mapped region (blocks without HEAP_ZERO_MEMORY are filled with
seeded bytes), clocks advance by seeded steps (the wall clock from a seeded stream of its own, so
adding it changed no other draw). Every call is logged with its arguments
(stack addresses normalised to "stack", strings by content); the oracle requires the
original's and the reconstruction's logs to be identical, so a reconstruction that frees,
allocates or logs differently fails even when the stub's results would hide it.
Anything a model cannot represent faithfully (re-allocating a block this run did not
allocate, writing a result through an unmapped pointer) ends the run as "external".
"""
from __future__ import annotations

import hashlib
import random
import struct

from unicorn import UcError
from unicorn import x86_const as X

HEAP_BASE, HEAP_SIZE = 0x30000000, 0x01000000
VALLOC_BASE, VALLOC_SIZE = 0x31000000, 0x01000000      # VirtualAlloc'd pages (CRT small-block heap)
THREAD_ID, PROCESS_ID = 0x00000F00, 0x00000E00
MODULE_PATH = "C:\\GP4\\GP4.exe"
MODULE_BASE = 0x00400000
HEAP_HANDLE = 0x00150000
MAX_BLOCK = 0x00500000        # 0x004525b0 asks for 4,800,000 bytes
QPC_FREQUENCY = 3579545
HEAP_ZERO_MEMORY = 0x8
GMEM_MOVEABLE, GMEM_ZEROINIT = 0x2, 0x40
INVALID_HANDLE = 0xFFFFFFFF
ERROR_IO_DEVICE = 1117
FILE_HANDLE_BASE, FIND_HANDLE_BASE = 0x00001000, 0x00002000
PREOPEN_LO, PREOPEN_HI = 0x00003000, 0x00004000   # handles a caller opened before this run
REG_BASE = 0x00005000                              # handles of keys RegCreateKeyExA opens
REG_SZ, REG_BINARY = 1, 3
REG_ROOTS = {0x80000000: "HKEY_CLASSES_ROOT", 0x80000001: "HKEY_CURRENT_USER",
             0x80000002: "HKEY_LOCAL_MACHINE", 0x80000003: "HKEY_USERS"}
PRINT_HANDLE_BASE = 0x00006000
DEVMODEA_SIZE = 0x9C                               # the public Windows-2000 DEVMODEA, without driver data
MAX_IO = 0x00400000
CREATE_NEW, CREATE_ALWAYS, OPEN_EXISTING, OPEN_ALWAYS, TRUNCATE_EXISTING = 1, 2, 3, 4, 5
FT_BASE = 0x01C208FF45C4C000   # 2002-06-01 00:00 UTC as a FILETIME: the wall clock's zero and the CRT start time
FILETIME_EPOCH_UNIX_DAYS = 134_774   # days from 1601-01-01 (the FILETIME epoch) to 1970-01-01


def _systemtime_fields(filetime: int) -> tuple[int, int, int, int, int, int, int, int]:
    """SYSTEMTIME fields for an unsigned FILETIME, proleptic Gregorian UTC.

    Implemented with the civil-from-days recurrence rather than datetime so the whole
    64-bit FILETIME domain (years 1601..60056) converts, not only datetime's year range.
    """
    seconds, subsecond = divmod(filetime, 10_000_000)
    milliseconds = subsecond // 10_000
    days, second_of_day = divmod(seconds, 86_400)
    z = days - FILETIME_EPOCH_UNIX_DAYS + 719_468     # Howard Hinnant's civil_from_days
    era = z // 146_097
    doe = z - era * 146_097
    yoe = (doe - doe // 1_460 + doe // 36_524 - doe // 146_096) // 365
    year = yoe + era * 400
    doy = doe - (365 * yoe + yoe // 4 - yoe // 100)
    mp = (5 * doy + 2) // 153
    day = doy - (153 * mp + 2) // 5 + 1
    month = mp + (3 if mp < 10 else -9)
    year += month <= 2
    day_of_week = (days + 1) % 7                       # 1601-01-01 was a Monday; Sunday is 0
    return (year, month, day_of_week, day, second_of_day // 3_600,
            (second_of_day // 60) % 60, second_of_day % 60, milliseconds)


WALL_BANDS = ((40, 0, 2_000), (40, 2_000, 100_000), (15, 100_000, 3_600_000),   # (weight %, ms lo, ms hi)
              (5, (1 << 31) - 5_000, (1 << 31) + 5_000))   # clock()'s int32 turns negative at 2^31 ms
MUTEX_BASE = 0x00004000
DSERR_NODRIVER = 0x88780078

# Return address planted in every dispatched enumeration-callback frame (emu.TRAP + 0x3800,
# between IMPORT_TRAPS and COM_TRAPS): reaching it resumes the enumeration (emu.py _on_import).
CALLBACK_TRAP = 0x7FF03800


class _File:
    def __init__(self, data: bytes, sure: bool = False):
        self.data, self.pos = bytearray(data), 0
        self.sure = sure                             # files={<glob>!:...}: reads never fail


class _FileMap(_File):
    """A CreateFileMappingA handle."""


class _FileView(_File):
    """A MapViewOfFile address, in the handle table under that address."""


from .spec import SizeFail   # noqa: E402
from .com import ComModel, Unsupported, CALLBACK_PENDING   # noqa: E402  (Unsupported: the run is external)


def _full_path(name: str, cwd: str) -> "str | None":
    """The absolute path Win32 gives `name` when the current directory is `cwd` ("C:\\" or "C:\\dir")."""
    s = name.replace("/", "\\")
    if not s.strip(" "):
        return None
    if s.startswith("\\\\"):                          # UNC and device paths: GP4 has none
        raise Unsupported(f"GetFullPathNameA of {name!r}")
    if len(s) >= 2 and s[1] == ":":
        drive, rest = s[0] + ":", s[2:]
        if not rest.startswith("\\") and drive.upper() == cwd[:2].upper():
            rest = cwd[2:].rstrip("\\") + "\\" + rest
    else:
        drive, rest = cwd[:2], s
        if not rest.startswith("\\"):
            rest = cwd[2:].rstrip("\\") + "\\" + rest
    out: list[str] = []
    for part in rest.split("\\"):
        if part in ("", "."):
            continue
        if part == "..":
            if out:
                out.pop()
            continue
        part = part.rstrip(". ")
        if part.split(".")[0].upper() in _DOS_DEVICES:
            raise Unsupported(f"GetFullPathNameA of the device name {part!r}")
        if part:
            out.append(part)
    tail = "\\" if out and rest.endswith("\\") else ""
    return drive + "\\" + "\\".join(out) + tail


_DOS_DEVICES = frozenset(["CON", "PRN", "AUX", "NUL"] + [f"{d}{i}" for d in ("COM", "LPT") for i in range(1, 10)])


class ImportStubs:
    def __init__(self, uc, mark_dirty, stack_range: tuple[int, int]):
        self.uc = uc
        self.mark_dirty = mark_dirty          # (addr, size) -> None: pages the stub wrote
        self.stack_lo, self.stack_hi = stack_range
        self.seed = 0
        # memory the oracle's init calls allocated (CRT onexit table, ...) survives every reset
        self.floor, self.floor_blocks, self.floor_valloc = HEAP_BASE, {}, VALLOC_BASE
        self.com = ComModel(self)
        self.alloc_fail = 0      # spec allocfail=<n>; set after the oracle's init calls
        self.file_rules = None   # spec files={...}: a filedata.FileRules
        self.alloc_fail_pin = 0  # spec allocfail=@<k>: exactly the k-th HeapAlloc fails (a tuple: one of them)
        self.env_pin = ""        # spec env=<machine-state pins>, +-separated
        self.wall_live = False   # set by Machine.run_init once the oracle's init calls ran (wall clock)
        self.input_blocks: dict[int, int] = {}   # CaseGen @heap inputs, present before the target starts
        self.reset()

    # ---------------------------------------------------------------- state
    def reset(self, seed: int | None = None) -> None:
        if seed is not None:
            self.seed = seed
        self.rng = random.Random((self.seed * 0x9E3779B1 ^ 0x5354554253) & 0xFFFFFFFFFFFF)
        self.read_rng = random.Random((self.seed * 0x9E3779B1 ^ 0xFE11FA11) & 0xFFFFFFFFFFFF)
        # allocfail=<n>: a stream of its own (every other random draw unchanged) picks, in about half
        # the cases, the one HeapAlloc call of the case (1..n) that returns 0
        alloc_rng = random.Random((self.seed * 0x9E3779B1 ^ 0xA110CFA11) & 0xFFFFFFFFFFFF)
        self.alloc_calls = 0
        self.alloc_fail_at = (alloc_rng.randint(1, self.alloc_fail)
                              if self.alloc_fail and alloc_rng.random() < 0.5 else 0)
        pin = getattr(self, "alloc_fail_pin", 0)
        self.alloc_size_calls, self.alloc_fail_size = 0, 0
        if isinstance(pin, SizeFail):                 # allocfail=<size>#<n>: same stream, counted by size
            self.alloc_fail_size = pin.size
            self.alloc_fail_at = alloc_rng.randint(1, pin.n) if alloc_rng.random() < 0.5 else 0
        elif isinstance(pin, tuple):                  # allocfail=@<k>,@<k>...: same stream, one listed call
            self.alloc_fail_at = alloc_rng.choice(pin) if alloc_rng.random() < 0.5 else 0
        elif pin:                                     # allocfail=@<k>: same stream, fixed call
            self.alloc_fail_at = pin if alloc_rng.random() < 0.5 else 0
        # GetAsyncKeyState and the process current directory: streams of their own (every other
        # random draw unchanged). Roots occur often enough to cover the CRT _getcwd's
        # ends-in-backslash special case; ordinary directories never end in one.
        self.key_rng = random.Random((self.seed * 0x9E3779B1 ^ 0xA57C4B59) & 0xFFFFFFFFFFFF)
        self.gdi_rng = random.Random((self.seed * 0x9E3779B1 ^ 0x6D1F047) & 0xFFFFFFFFFFFF)
        self.gdi_next = 0
        self.fonts: dict[int, int] = {}              # font handle -> pixel height
        self.dibs: dict[int, tuple[int, int, int, int]] = {}   # bitmap handle -> (bits, width, height, bits per pixel)
        self.dc_font: dict[int, int] = {}            # device context -> the font selected into it
        self.dc_dib: dict[int, int] = {}
        cwd_rng = random.Random((self.seed * 0x9E3779B1 ^ 0xC07D1A) & 0xFFFFFFFFFFFF)
        pick = cwd_rng.randrange(100)
        if pick < 12:
            self.cwd = "C:\\"
        elif pick < 20:
            self.cwd = "D:\\"
        elif pick < 35:
            self.cwd = "C:\\GP4"
        elif pick < 50:
            self.cwd = "C:\\Games"
        else:
            self.cwd = "C:\\Games\\GP4"
        self.crt_rand_state = cwd_rng.getrandbits(32) if cwd_rng.randrange(4) else 1
        self.crt_ptd = 0
        self.bink_rng = random.Random((self.seed * 0x9E3779B1 ^ 0xB11C) & 0xFFFFFFFFFFFF)
        self._wall_reset()
        self.heap_next = self.floor
        self.blocks: dict[int, int] = dict(self.floor_blocks)
        for p, size in self.input_blocks.items():   # spec/capture-owned heap inputs exist before the target runs
            self.blocks[p] = size
            if HEAP_BASE <= p < HEAP_BASE + HEAP_SIZE:
                self.heap_next = max(self.heap_next, self._next_block(p, size))
        self.log: list[tuple] = []
        self.trace_log: list[tuple] = []   # (name, args, eax): diagnostics, not comparison input
        self.clock = 0x01000000 + self.rng.randrange(1 << 24)
        self.qpc = (1 << 32) + self.rng.randrange(1 << 40)
        self.files: dict[int, _File] = {}
        self.finds: dict[int, list[str]] = {}
        self.next_file, self.next_find = FILE_HANDLE_BASE, FIND_HANDLE_BASE
        self.closed: set[int] = set()
        self.next_reg = REG_BASE
        self.reg_keys: set[int] = set()
        self.dsound_usable = None   # unknown until DirectSoundEnumerateA runs in this machine state
        self._registry_reset()
        self.com.reset()
        self.last_error = 0
        self.tls: dict[int, int] = {}
        self.tls_next = 1
        self.valloc_next = self.floor_valloc
        self._cb_stack: list[dict] = []              # pending enumeration frames (see start_callback_enum)
        self._cur_ret = self._cur_esp = 0            # the in-flight stub call's return address/esp-after
        self.next_mutex = MUTEX_BASE
        self.mutex_names: set[str] = set()
        self._cpu_reset()
        self._printer_reset()

    def _cpu_reset(self) -> None:
        """The case's processor: sixteen valid CPUID/flag configurations cycling with the seed.

        Types 0 and 1 cannot toggle AC / ID (the original's 386/486 detection paths); type 2 has
        no CPUID leafs; the rest cycle the vendors, families and models 0x0054bf98 distinguishes.
        Seed 0 starts at type 10, a modern Intel CPU, so the oracle's one-off initialisers do not
        run on the oldest type before the per-case seeds begin."""
        kind = (self.seed + 10) & 15
        self.cpu_kind = kind
        self.cpu_ac = kind != 0
        self.cpu_id = kind not in (0, 1)
        vendors = {
            "intel": (0x756E6547, 0x49656E69, 0x6C65746E),
            "amd": (0x68747541, 0x69746E65, 0x444D4163),
            "cyrix": (0x69727943, 0x736E4978, 0x64616574),
            "other": (0x6E6B6E55, 0x206E776F, 0x20555043),
        }
        table = (
            ("intel", 6, 9), ("intel", 6, 9), ("intel", 6, 9),
            ("intel", 3, 1), ("intel", 4, 2), ("intel", 5, 1),
            ("intel", 6, 1), ("intel", 6, 3), ("intel", 6, 5), ("intel", 6, 7),
            ("intel", 6, 9), ("intel", 15, 2),
            ("amd", 5, 2), ("cyrix", 5, 2), ("other", 5, 2), ("intel", 6, 3),
        )
        vendor, family, model = table[kind]
        self.cpu_leaf0_max = 0 if kind == 2 else 1
        self.cpu_vendor = vendors[vendor]
        stepping = 1
        self.cpu_version = ((family & 0xF) << 8) | ((model & 0xF) << 4) | stepping
        self.cpu_features = 0x00800000 if kind & 1 else 0   # MMX on alternating configurations

    def cpuid(self, leaf: int) -> tuple[int, int, int, int]:
        """eax, ebx, ecx, edx for the modelled processor."""
        if leaf == 0:
            ebx, edx, ecx = self.cpu_vendor
            return self.cpu_leaf0_max, ebx, ecx, edx
        if leaf == 1 and self.cpu_leaf0_max:
            return self.cpu_version, 0, 0, self.cpu_features
        return 0, 0, 0, 0

    def _registry_reset(self) -> None:
        """The machine registry behind the otherwise empty key model. A stream of its own
        chooses which of GP4's audio settings and the DirectX SDK path exist, so adding the
        model moves no other random draw of the case. String values include their terminating
        NUL in the registry size, as REG_SZ does on Windows."""
        r = random.Random((self.seed * 0x9E3779B1 ^ 0xE61E57A7) & 0xFFFFFFFFFFFF)
        self.reg_paths: dict[int, str] = {}
        self.reg_written: dict[tuple[str, str], tuple[int, bytes]] = {}
        self.reg_machine: dict[tuple[str, str], tuple[int, bytes]] = {}
        audio = "hkey_local_machine\\software\\infogrames\\grand prix 4\\audio"
        if r.randrange(4):
            self.reg_machine[(audio, "guid")] = (REG_BINARY, r.randbytes(16))
        if r.randrange(4):
            desc = r.choice((b"Primary Sound Driver", b"Creative SB Live!", b"Realtek AC97 Audio",
                             b"SoundMAX Digital Audio"))
            self.reg_machine[(audio, "desc")] = (REG_SZ, desc + b"\0")
        if r.randrange(4):
            module = r.choice((b"dsound.dll", b"ctsound.dll", b"a3d.dll", b"essm2e.dll"))
            self.reg_machine[(audio, "module")] = (REG_SZ, module + b"\0")
        if r.randrange(4):
            self.reg_machine[(audio, "eax")] = (REG_BINARY, bytes((r.randrange(3),)))
        directx = "hkey_local_machine\\software\\microsoft\\directx"
        if r.randrange(2):
            path = r.choice((b"C:\\DXSDK8\\Samples", b"C:\\Program Files\\Microsoft DirectX 8.1 SDK\\Samples",
                             b"D:\\DX8SDK\\Samples"))
            self.reg_machine[(directx, "dx8sdk samples path")] = (REG_SZ, path + b"\0")

    def _printer_reset(self) -> None:
        """The fake print spooler. A stream of its own chooses the machine's printers, so
        modelling winspool shifts no other draw of the case. Empty machines, one-machine
        machines and machines with more printers than GP4's eight-entry table all occur."""
        r = random.Random((self.seed * 0x9E3779B1 ^ 0x9B1A7E5) & 0xFFFFFFFFFFFF)
        pick = r.randrange(100)
        if pick < 20:
            count = 0
        elif pick < 45:
            count = 1
        elif pick < 70:
            count = 2
        elif pick < 88:
            count = 3 + r.randrange(2)
        else:
            count = 9 + r.randrange(3)
        self.printer_names = [f"GP4 Printer {i}" for i in range(count)]
        self.printer_open_fail = {name: r.randrange(5) == 0 for name in self.printer_names}
        extra = r.choice((0, 0, 0x10, 0x20, 0x40))
        self.devmode_size = DEVMODEA_SIZE + extra
        data = bytearray(self.devmode_size)
        struct.pack_into("<HHHHI", data, 0x20, 0x0401, 0, DEVMODEA_SIZE, extra, 0)
        struct.pack_into("<8h", data, 0x2C, 1, 9, 2970, 2100, 100, 1, 7, 1)
        data[DEVMODEA_SIZE:] = r.randbytes(extra)
        self.devmode_bytes = bytes(data)
        self.next_printer = PRINT_HANDLE_BASE
        self.open_printers: set[int] = set()

    def _wall_reset(self) -> None:
        """The wall clock (GetSystemTimeAsFileTime; docs/laptop/models/wall-clock.md). During the
        oracle's init calls it is frozen at FT_BASE, so __inittime stores exactly FT_BASE as the CRT's
        start time and clock() returns wall_ms. Per case, a stream of its own (every other random
        draw unchanged) picks wall_ms from WALL_BANDS; each call then advances it by 0..20 ms."""
        self.wall_ms, self.wall_rng = 0, None
        if not self.wall_live:
            return
        r = random.Random((self.seed * 0x9E3779B1 ^ 0x57A11C10C) & 0xFFFFFFFFFFFF)
        pick = r.randrange(100)
        for weight, lo, hi in WALL_BANDS:
            if pick < weight:
                self.wall_ms = r.randrange(lo, hi)
                break
            pick -= weight
        self.wall_rng = r

    def handles(self, name: str) -> bool:
        return name in STUBS

    # ---------------------------------------------------------------- helpers
    def _norm(self, v: int):
        return "stack" if self.stack_lo <= v < self.stack_hi else v

    def _write(self, addr: int, data: bytes) -> None:
        try:
            self.uc.mem_write(addr, data)
        except UcError:
            raise Unsupported(f"result pointer {addr:#010x} is not mapped")
        self.mark_dirty(addr, len(data))

    def _cstring(self, addr: int, limit: int = 4096) -> str:
        out = bytearray()
        try:
            while len(out) < limit:
                chunk = bytes(self.uc.mem_read(addr + len(out), 64))
                end = chunk.find(0)
                if end >= 0:
                    out += chunk[:end]
                    return out.decode("latin1")
                out += chunk
        except UcError:
            raise Unsupported(f"string at {addr:#010x} is not mapped")
        raise Unsupported(f"string at {addr:#010x} is not NUL-terminated within {limit} bytes")

    @staticmethod
    def _next_block(p: int, size: int) -> int:
        return (p + max(size, 1) + 0x17) & ~0xF     # 8-byte gap, 16-byte aligned blocks

    def _alloc(self, size: int, zero: bool) -> int:
        if size > MAX_BLOCK or self.heap_next + size > HEAP_BASE + HEAP_SIZE:
            return 0
        p = self.heap_next
        self.heap_next = self._next_block(p, size)
        self.blocks[p] = size
        if size:
            self._write(p, bytes(size) if zero else self.rng.randbytes(size))
        return p

    def _alloc_bytes(self, data: bytes) -> int:
        """A stub-heap block holding the given bytes: it stays valid for the whole run."""
        p = self._alloc(len(data), True)
        if p:
            self._write(p, data)
        return p

    def _alloc_cstr(self, s: str) -> int:
        return self._alloc_bytes(s.encode("latin1") + b"\0")

    # ------------------------------------------------ enumeration callbacks
    # An enumeration API (DirectSoundEnumerateA, IDirectInput8A::EnumDevices, ...) redirects
    # execution into the caller's callback instead of returning at once: the guest code then
    # runs as ordinary code until it returns to CALLBACK_TRAP, where _on_import resumes us.
    # Frames stack, so a callback that enumerates itself just suspends the outer frame.
    def start_callback_enum(self, caller_ret: int, caller_esp_after: int, cb_addr: int,
                            items: list[tuple[int, ...]], final_eax: int, tag: str):
        """Begin a modelled enumeration. With no callback or no items the API returns
        immediately with final_eax; otherwise the first callback frame is dispatched.
        Either way the caller's dispatch must not write EAX/ESP/EIP, hence CALLBACK_PENDING."""
        if cb_addr == 0 or not items:
            self.uc.reg_write(X.UC_X86_REG_EAX, final_eax)
            self.uc.reg_write(X.UC_X86_REG_ESP, caller_esp_after)
            self.uc.reg_write(X.UC_X86_REG_EIP, caller_ret)
            return CALLBACK_PENDING
        frame_base = min(self.uc.reg_read(X.UC_X86_REG_ESP), caller_esp_after)
        self._cb_stack.append({"caller_ret": caller_ret, "caller_esp": caller_esp_after,
                               "frame_base": frame_base, "cb_addr": cb_addr, "items": list(items),
                               "idx": 0, "final_eax": final_eax, "tag": tag})
        self._dispatch_next_callback()
        return CALLBACK_PENDING

    def _dispatch_next_callback(self) -> None:
        """Push the next item's callback frame just below the caller's own frame: a stdcall
        frame whose return address is CALLBACK_TRAP, then the item's arguments."""
        frame = self._cb_stack[-1]
        args = frame["items"][frame["idx"]]
        frame["idx"] += 1
        new_esp = frame["frame_base"] - 4 * (1 + len(args))
        self._write(new_esp, struct.pack(f"<{1 + len(args)}I", CALLBACK_TRAP, *args))
        self.uc.reg_write(X.UC_X86_REG_ESP, new_esp)
        self.uc.reg_write(X.UC_X86_REG_EIP, frame["cb_addr"])

    def continue_callback(self) -> None:
        """The guest callback just returned to CALLBACK_TRAP. A FALSE return stops the
        enumeration, as does exhausting the items: pop the frame and complete the API call."""
        if not self._cb_stack:
            raise Unsupported("return to CALLBACK_TRAP with no enumeration pending")
        cb_ret = self.uc.reg_read(X.UC_X86_REG_EAX)
        frame = self._cb_stack[-1]
        self.log.append((f"{frame['tag']}:cb_ret", cb_ret))
        if cb_ret == 0 or frame["idx"] >= len(frame["items"]):
            frame = self._cb_stack.pop()
            self.uc.reg_write(X.UC_X86_REG_EAX, frame["final_eax"])
            self.uc.reg_write(X.UC_X86_REG_ESP, frame["caller_esp"])
            self.uc.reg_write(X.UC_X86_REG_EIP, frame["caller_ret"])
        else:
            self._dispatch_next_callback()

    # ---------------------------------------------------------------- models
    def get_process_heap(self):
        return HEAP_HANDLE, ()

    def heap_alloc(self, heap, flags, size):
        self.alloc_calls += 1
        if self.alloc_fail_size:                      # allocfail=<size>#<n>: count only this size
            self.alloc_size_calls += size == self.alloc_fail_size
            fails = size == self.alloc_fail_size and self.alloc_size_calls == self.alloc_fail_at
        else:
            fails = self.alloc_calls == self.alloc_fail_at
        if fails:
            return 0, (heap, flags, size)
        return self._alloc(size, bool(flags & HEAP_ZERO_MEMORY)), (heap, flags, size)

    def heap_free(self, heap, flags, p):
        self.blocks.pop(p, None)
        return 1, (heap, flags, self._norm(p))

    def heap_realloc(self, heap, flags, p, size):
        if p not in self.blocks:
            raise Unsupported(f"HeapReAlloc of {p:#010x}, a block this run did not allocate")
        old = self.blocks.pop(p)
        q = self._alloc(size, bool(flags & HEAP_ZERO_MEMORY))
        if q:
            keep = min(old, size)
            self._write(q, bytes(self.uc.mem_read(p, keep)))
        return q, (heap, flags, p, size)

    def heap_size(self, heap, flags, p):
        return self.blocks.get(p, 0xFFFFFFFF), (heap, flags, self._norm(p))

    def heap_validate(self, heap, flags, p):
        """The whole heap (p = 0, as D3DX's mesh code asks before each allocation) or a block of this run
        is valid; an address the model does not know has no answer here."""
        if p and p not in self.blocks:
            raise Unsupported(f"HeapValidate of {p:#010x}, a block this run did not allocate")
        return 1, (heap, flags, self._norm(p))

    def lstrcpy(self, dst, src):
        if not dst or not src:
            return 0, (self._norm(dst), self._norm(src))
        text = self._cstring(src).encode("latin1")
        self._write(dst, text + b"\0")
        return dst, (self._norm(dst), self._norm(src), text.decode("latin1"))

    def lstrcat(self, dst, src):
        if not dst or not src:
            return 0, (self._norm(dst), self._norm(src))
        head, text = self._cstring(dst).encode("latin1"), self._cstring(src).encode("latin1")
        self._write(dst + len(head), text + b"\0")
        return dst, (self._norm(dst), self._norm(src), text.decode("latin1"))

    def output_debug_string(self, s):
        return 0, (self._cstring(s),)

    def tick(self):
        if "tick:wide" in self.env_pin.split("+"):
            lo, hi = ((4000, 8191), (0, 20), (20, 400), (400, 3200))[self.seed & 3]
            step = self.rng.randint(lo, hi)
        else:
            step = self.rng.randint(1, 16)
        self.clock = (self.clock + step) & 0xFFFFFFFF
        return self.clock, ()

    def qpc_counter(self, p):
        self.qpc += self.rng.randint(1, 50000)
        self._write(p, struct.pack("<Q", self.qpc & 0xFFFFFFFFFFFFFFFF))
        return 1, (self._norm(p),)

    def qpc_frequency(self, p):
        self._write(p, struct.pack("<Q", QPC_FREQUENCY))
        return 1, (self._norm(p),)

    def sleep(self, ms):
        return 0, (ms,)

    def system_time_as_file_time(self, p):
        frac = 0
        if self.wall_rng is not None:             # per-case calls advance; init calls read FT_BASE
            self.wall_ms += self.wall_rng.randint(0, 20)
            frac = self.wall_rng.randrange(10_000)
        self._write(p, struct.pack("<Q", (FT_BASE + self.wall_ms * 10_000 + frac) & 0xFFFFFFFFFFFFFFFF))
        return 0, (self._norm(p),)

    # global memory (GP4 imports no GlobalLock: blocks are fixed, handle == pointer)
    def global_alloc(self, flags, size):
        if flags & GMEM_MOVEABLE:
            raise Unsupported("GlobalAlloc(GMEM_MOVEABLE) handles are not modelled")
        return self._alloc(size, bool(flags & GMEM_ZEROINIT)), (flags, size)

    def global_free(self, h):
        self.blocks.pop(h, None)
        return 0, (self._norm(h),)

    def global_handle(self, p):
        return p, (self._norm(p),)

    def global_memory_status(self, p):
        total = self.rng.choice([0x01000000, 0x02000000, 0x03000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000])
        page = total * 2
        self._write(p, struct.pack("<8I", 32, self.rng.randrange(101), total, self.rng.randrange(total + 1),
                                   page, self.rng.randrange(page + 1), 0x7FFE0000, self.rng.randrange(0x7FFE0001)))
        return 0, (self._norm(p),)

    def local_time(self, p):
        r = self.rng
        self._write(p, struct.pack("<8H", r.randrange(1980, 2040), r.randrange(1, 13), r.randrange(7), r.randrange(1, 29),
                                   r.randrange(24), r.randrange(60), r.randrange(60), r.randrange(1000)))
        return 0, (self._norm(p),)

    def _filetime_input(self, p) -> bytes:
        try:
            return bytes(self.uc.mem_read(p, 8))
        except UcError:
            raise Unsupported(f"FILETIME at {p:#010x} is not mapped")

    def file_time_to_local_file_time(self, src, dst):
        """The oracle's fixed timezone is UTC: a pure identity conversion. This keeps the
        conversion deterministic and timezone-independent while exercising the CRT's success path."""
        raw = self._filetime_input(src)
        self._write(dst, raw)
        return 1, (self._norm(src), self._norm(dst))

    def file_time_to_system_time(self, src, dst):
        """UTC FILETIME -> SYSTEMTIME over the whole unsigned 64-bit input domain."""
        raw = self._filetime_input(src)
        value = struct.unpack("<Q", raw)[0]
        self._write(dst, struct.pack("<8H", *_systemtime_fields(value)))
        return 1, (self._norm(src), self._norm(dst))

    def timezone_information(self, p):
        """TIME_ZONE_INFORMATION for the oracle's fixed UTC zone (172 bytes).

        TIME_ZONE_ID_UNKNOWN means UTC with no daylight-saving transitions. That is coherent
        with FileTimeToLocalFileTime's identity conversion above and gives the CRT's time()
        the bias fields it reads on its first call."""
        self._write(p, struct.pack("<i", 0) + bytes(168))
        return 0, (self._norm(p),)

    # fake file system
    def _file(self, h) -> "_File | None":
        f = self.files.get(h)
        if f is None and PREOPEN_LO <= h < PREOPEN_HI and h % 4 == 0 and h not in self.closed:
            f = self.files[h] = _File(self._new_file_data(3))
        return f
    def _new_file_data(self, creation) -> bytes:
        if creation in (CREATE_NEW, CREATE_ALWAYS, TRUNCATE_EXISTING):
            return b""
        r = self.rng
        size = r.choice([0, r.randrange(1, 0x40), r.randrange(0x40, 0x1000), r.randrange(0x1000, 0x10000)])
        return r.randbytes(size)

    def _file_rule(self, name: str) -> "tuple[bytes, bool] | None":
        """(image, never fails) of the spec's files= rule for `name`."""
        hit = self.file_rules.match(name) if self.file_rules else None
        return None if hit is None else (self.file_rules.render(hit[0], name.replace("/", "\\").rsplit("\\", 1)[-1],
                                                                self.seed, self._cstring), hit[1])

    def create_file(self, name, access, share, sec, creation, flags, template):
        logged = (self._cstring(name), access, share, self._norm(sec), creation, flags, template)
        rule = self._file_rule(logged[0]) if creation in (OPEN_EXISTING, OPEN_ALWAYS) else None
        if rule and (rule[1] or self.rng.randrange(5)):
            h, self.next_file = self.next_file, self.next_file + 4
            self.files[h] = _File(rule[0], sure=rule[1])
            return h, logged
        if rule:
            self.last_error = 2                      # ERROR_FILE_NOT_FOUND
            return INVALID_HANDLE, logged
        if self.rng.randrange(5) == 0:
            self.last_error = 2                      # ERROR_FILE_NOT_FOUND
            return INVALID_HANDLE, logged
        h, self.next_file = self.next_file, self.next_file + 4
        self.files[h] = _File(self._new_file_data(creation))
        return h, logged

    def read_file(self, h, buf, n, p_read, ovl):
        logged = (h, self._norm(buf), n, self._norm(p_read), ovl)
        f = self._file(h)
        if ovl:
            raise Unsupported("overlapped ReadFile is not modelled")
        if f is None:
            if p_read:
                self._write(p_read, bytes(4))
            return 0, logged
        if n > MAX_IO:
            raise Unsupported(f"ReadFile of {n:#x} bytes")
        if n and not f.sure and self.read_rng.randrange(8) == 0:
            self.last_error = ERROR_IO_DEVICE
            if p_read:
                self._write(p_read, bytes(4))
            return 0, logged
        chunk = bytes(f.data[f.pos:f.pos + n])
        f.pos += len(chunk)
        if chunk:
            self._write(buf, chunk)
        if p_read:
            self._write(p_read, struct.pack("<I", len(chunk)))
        return 1, logged

    def write_file(self, h, buf, n, p_written, ovl):
        if ovl:
            raise Unsupported("overlapped WriteFile is not modelled")
        if n > MAX_IO:
            raise Unsupported(f"WriteFile of {n:#x} bytes")
        try:
            data = bytes(self.uc.mem_read(buf, n)) if n else b""
        except UcError:
            raise Unsupported(f"WriteFile source {buf:#010x} is not mapped")
        logged = (h, n, hashlib.sha1(data).hexdigest(), self._norm(p_written))
        f = self._file(h)
        if f is None:
            if p_written:
                self._write(p_written, bytes(4))
            return 0, logged
        end = f.pos + n
        if end > len(f.data):
            f.data.extend(bytes(end - len(f.data)))
        f.data[f.pos:end] = data
        f.pos = end
        if p_written:
            self._write(p_written, struct.pack("<I", n))
        return 1, logged

    def set_file_pointer(self, h, dist, p_high, method):
        logged = (h, dist, self._norm(p_high), method)
        f = self._file(h)
        if f is None:
            return INVALID_HANDLE, logged
        high = 0xFFFFFFFF if dist & 0x80000000 else 0
        if p_high:
            try:
                high = struct.unpack("<I", bytes(self.uc.mem_read(p_high, 4)))[0]
            except UcError:
                raise Unsupported(f"SetFilePointer high dword {p_high:#010x} is not mapped")
            logged += (high,)
        if method not in (0, 1, 2):
            raise Unsupported(f"SetFilePointer move method {method}")
        move = (high << 32 | dist) - ((1 << 64) if high & 0x80000000 else 0)
        new = (0, f.pos, len(f.data))[method] + move
        if new < 0 or new >> 32:
            return INVALID_HANDLE, logged
        f.pos = new
        if p_high:
            self._write(p_high, bytes(4))
        return new, logged

    def get_file_size(self, h, p_high):
        f = self._file(h)
        if f is None:
            return INVALID_HANDLE, (h, self._norm(p_high))
        if p_high:
            self._write(p_high, bytes(4))
        return len(f.data), (h, self._norm(p_high))

    def create_file_mapping(self, h, sec, protect, size_hi, size_lo, name):
        """A read-only mapping of a whole file, as D3DX makes for its ...FromFile functions."""
        logged = (h, self._norm(sec), protect, size_hi, size_lo, self._norm(name))
        if protect != 2 or size_hi or size_lo or name:             # PAGE_READONLY, the file's size, unnamed
            raise Unsupported(f"CreateFileMappingA protect {protect:#x} size {size_lo:#x} is not modelled")
        f = self._file(h)
        if f is None:
            self.last_error = 6                      # ERROR_INVALID_HANDLE
            return 0, logged
        if not f.data:
            self.last_error = 1006                   # ERROR_FILE_INVALID: an empty file cannot be mapped
            return 0, logged
        if not f.sure and self.read_rng.randrange(8) == 0:
            self.last_error = 8                      # ERROR_NOT_ENOUGH_MEMORY
            return 0, logged
        m, self.next_file = self.next_file, self.next_file + 4
        self.files[m] = _FileMap(f.data, f.sure)      # kept in the handle table, so CloseHandle takes it too
        return m, logged

    def map_view_of_file(self, m, access, offset_hi, offset_lo, size):
        logged = (m, access, offset_hi, offset_lo, size)
        if access != 4 or offset_hi or offset_lo or size:          # FILE_MAP_READ of all of it
            raise Unsupported(f"MapViewOfFile access {access:#x} offset {offset_lo:#x} size {size:#x} is not modelled")
        f = self.files.get(m)
        if not isinstance(f, _FileMap):
            self.last_error = 6
            return 0, logged
        p = 0 if not f.sure and self.read_rng.randrange(8) == 0 else self._alloc_bytes(bytes(f.data))
        if not p:
            self.last_error = 8
            return 0, logged
        del self.blocks[p]                           # not a heap block: HeapFree must not take it
        self.files[p] = _FileView(f.data)            # valid until unmapped, whatever handles are closed
        return p, logged

    def unmap_view_of_file(self, p):
        view = self.files.get(p)
        if not isinstance(view, _FileView):
            self.last_error = 487                    # ERROR_INVALID_ADDRESS
            return 0, (self._norm(p),)
        del self.files[p]
        self._write(p, b"\xdd" * len(view.data))     # gone: whoever still reads it gets no file data
        return 1, (self._norm(p),)

    def close_handle(self, h):
        if self._file(h) is not None:
            del self.files[h]
            self.closed.add(h)
            return 1, (h,)
        return 0, (h,)

    # print spooler (the printer-selection path of Printer_ReadDevMode 0x00507a20)
    def _printer_info4_need(self) -> int:
        return 12 * len(self.printer_names) + sum(len(name) + 1 for name in self.printer_names)

    def enum_printers(self, flags, machine, level, buf, size, p_needed, p_returned):
        logged = (flags, self._cstring(machine) if machine else 0, level,
                  self._norm(buf), size, self._norm(p_needed), self._norm(p_returned))
        if level != 4:
            raise Unsupported(f"EnumPrintersA level {level} is not modelled")
        needed = self._printer_info4_need()
        if p_needed:
            self._write(p_needed, struct.pack("<I", needed))
        if needed > size or (needed and not buf):
            self.last_error = 122                     # ERROR_INSUFFICIENT_BUFFER
            return 0, logged
        if p_returned:
            self._write(p_returned, struct.pack("<I", len(self.printer_names)))
        out = bytearray(needed)
        pos = 12 * len(self.printer_names)
        for i, name in enumerate(self.printer_names):
            raw = name.encode("latin1") + b"\0"
            struct.pack_into("<III", out, 12 * i, buf + pos, 0, 2)   # name, no server, local printer
            out[pos:pos + len(raw)] = raw
            pos += len(raw)
        if out:
            self._write(buf, bytes(out))
        return 1, logged

    def open_printer(self, p_name, p_handle, p_default):
        name = self._cstring(p_name) if p_name else ""
        logged = (name if p_name else 0, self._norm(p_handle), self._norm(p_default))
        if not p_handle:
            self.last_error = 87                      # ERROR_INVALID_PARAMETER
            return 0, logged
        if name not in self.printer_names or self.printer_open_fail.get(name, True):
            self._write(p_handle, bytes(4))
            self.last_error = 1801                    # ERROR_INVALID_PRINTER_NAME
            return 0, logged
        h, self.next_printer = self.next_printer, self.next_printer + 4
        self.open_printers.add(h)
        self._write(p_handle, struct.pack("<I", h))
        return 1, logged

    def close_printer(self, h):
        if h not in self.open_printers:
            self.last_error = 6                       # ERROR_INVALID_HANDLE
            return 0, (h,)
        self.open_printers.remove(h)
        return 1, (h,)

    def _devmode_for(self, name: str) -> bytes:
        data = bytearray(self.devmode_bytes)
        raw = name.encode("latin1")[:31]
        data[:32] = bytes(32)
        data[:len(raw)] = raw
        return bytes(data)

    def document_properties(self, hwnd, hprinter, p_name, p_output, p_input, mode):
        name = self._cstring(p_name) if p_name else ""
        logged = (hwnd, hprinter, name if p_name else 0,
                  self._norm(p_output), self._norm(p_input), mode)
        if hprinter not in self.open_printers:
            self.last_error = 6                       # ERROR_INVALID_HANDLE
            return 0xFFFFFFFF, logged
        if not (mode & 3):                            # neither DM_OUT_DEFAULT nor DM_OUT_BUFFER: size query
            return self.devmode_size, logged
        if mode & 2:                                  # DM_OUT_BUFFER
            if not p_output:
                self.last_error = 87                  # ERROR_INVALID_PARAMETER
                return 0xFFFFFFFF, logged
            self._write(p_output, self._devmode_for(name))
        return 1, logged

    def _find_data(self, p, name: str, size: "int | None" = None) -> None:
        r = self.rng
        attrs = r.choice([0x20, 0x20, 0x10, 0x01, 0x80])
        times = r.randbytes(24)
        raw = name.encode("latin1")[:259]
        self._write(p, struct.pack("<I", attrs) + times + struct.pack("<IIII", 0, r.randrange(0x20000) if size is None else size, 0, 0)
                    + raw + bytes(260 - len(raw)) + bytes(14) + bytes(2))

    def find_first_file(self, pattern, p):
        pat = self._cstring(pattern)
        if "*" not in pat and "?" not in pat and (rule := self._file_rule(pat)) and rule[1]:
            h, self.next_find = self.next_find, self.next_find + 4     # one existing file, with its real size
            self._find_data(p, pat.replace("/", "\\").rsplit("\\", 1)[-1], len(rule[0]))
            self.finds[h] = []
            return h, (pat, self._norm(p))
        if self.rng.randrange(5) < 2:
            return INVALID_HANDLE, (pat, self._norm(p))
        base = pat.replace("/", "\\").rsplit("\\", 1)[-1]
        names = [base.replace("*", f"G{self.rng.randrange(1000):03d}", 1).replace("*", "").replace("?", "X")
                 for _ in range(self.rng.randrange(1, 5))]
        h, self.next_find = self.next_find, self.next_find + 4
        self._find_data(p, names.pop(0))
        self.finds[h] = names
        return h, (pat, self._norm(p))

    def find_next_file(self, h, p):
        names = self.finds.get(h)
        if not names:
            return 0, (h, self._norm(p))
        self._find_data(p, names.pop(0))
        return 1, (h, self._norm(p))

    def find_close(self, h):
        return (1 if self.finds.pop(h, None) is not None else 0), (h,)

    def path_op(self, path):
        return (0 if self.rng.randrange(7) == 0 else 1), (self._cstring(path),)

    def create_directory(self, path, sec):
        return (0 if self.rng.randrange(3) == 0 else 1), (self._cstring(path), self._norm(sec))

    def file_attributes(self, path):
        name = self._cstring(path)
        hit = self.file_rules.match(name) if self.file_rules else None
        if hit and hit[1]:
            return 0x20, (name,)                     # FILE_ATTRIBUTE_ARCHIVE
        return self.rng.choice([INVALID_HANDLE, 0x10, 0x20, 0x20, 0x80, 0x01]), (name,)

    def move_file(self, src, dst):
        # the fake file system does not track names (create_file gives every open its own seeded
        # data), so a rename has no later effect to model; both paths are logged for the comparison
        return (0 if self.rng.randrange(7) == 0 else 1), (self._cstring(src), self._cstring(dst))

    def set_current_directory(self, path):
        text = self._cstring(path)
        ok = self.rng.randrange(7) != 0
        if ok and len(text) >= 3 and text[1:3] in (":\\", ":/"):
            norm = text.replace("/", "\\")
            self.cwd = norm if len(norm) == 3 else norm.rstrip("\\")
        return (1 if ok else 0), (text,)

    def current_directory(self, n, buf):
        s = self.cwd.encode("latin1")
        if n > len(s):
            self._write(buf, s + b"\0")
            return len(s), (n, self._norm(buf))
        return len(s) + 1, (n, self._norm(buf))

    def full_path_name(self, name, n, buf, p_part):
        """GetFullPathNameA: pure path arithmetic against the run's current directory, no file access.

        It resolves relative, drive-relative (D:x) and rooted (\\x) names, '.', '..', repeated and forward
        slashes, and drops the trailing dots and spaces of a component, as Win32 does. The result is the
        length without the terminator when it fits, else the size needed with it and an untouched buffer.
        The file part points at the last component, or is NULL when the path ends in a backslash."""
        text = self._cstring(name)
        logged = (text, n, self._norm(buf), self._norm(p_part))
        full = _full_path(text, self.cwd)
        if full is None:
            self.last_error = 123                     # ERROR_INVALID_NAME
            return 0, logged
        raw = full.encode("latin1")
        if len(raw) + 1 > n:
            return len(raw) + 1, logged
        self._write(buf, raw + b"\0")
        if p_part:
            at = raw.rfind(b"\\") + 1
            self._write(p_part, struct.pack("<I", buf + at if at < len(raw) else 0))
        return len(raw), logged

    def _ini_value(self, file: str, section: str, key: str) -> "str | None":
        """The value an .ini file holds for a key, None when it has none. A function of the case seed and
        the three names (Win32 compares them without case), so a key read twice gives the same value and
        no other random draw of the case moves."""
        text = "|".join((str(self.seed), file.replace("/", "\\").lower(), section.strip().lower(), key.strip().lower()))
        r = random.Random(int.from_bytes(hashlib.sha1(text.encode("latin1", "replace")).digest()[:8], "little"))
        if r.randrange(4) == 0:
            return None
        return r.choice(("0", "1", "2", "3", "-1", "on", "off", "yes", "no", "true", "false", "", "none",
                         str(r.randrange(1, 100)), str(r.randrange(100, 70_000))))

    def private_profile_string(self, section, key, default, buf, n, file):
        """GetPrivateProfileStringA for a named section and key. The default loses its trailing blanks, a
        value that does not fit is cut at n-1 characters, and the result is the length copied."""
        if not section or not key:
            raise Unsupported("GetPrivateProfileStringA section or key enumeration is not modelled")
        names = (self._cstring(section), self._cstring(key))
        dflt = self._cstring(default) if default else ""
        path = self._cstring(file)
        logged = names + (dflt if default else 0, self._norm(buf), n, path)
        value = self._ini_value(path, *names)
        if value is None:
            value = dflt.rstrip(" ")
        if n == 0:
            return 0, logged
        raw = value.encode("latin1")[:n - 1]
        self._write(buf, raw + b"\0")
        return len(raw), logged

    # user32 / gdi32
    def map_virtual_key(self, code, kind):
        v = ((code * 2654435761 + kind * 40503) >> 9) & 0xFF      # a fixed function of the arguments
        return (0 if v < 0x20 else v & 0x7F), (code, kind)

    def message_box(self, hwnd, text, caption, kind, lang=None):
        choices = {0: [1], 1: [1, 2], 2: [3, 4, 5], 3: [6, 7, 2], 4: [6, 7], 5: [4, 2]}.get(kind & 0xF, [1, 2])
        logged = (hwnd, self._cstring(text) if text else 0, self._cstring(caption) if caption else 0, kind)
        return self.rng.choice(choices), logged + (() if lang is None else (lang,))

    def message_box_ex(self, hwnd, text, caption, kind, lang):
        return self.message_box(hwnd, text, caption, kind, lang)

    def logical_drives(self):
        return 0x4 | (self.rng.randrange(1 << 26) & ~0x3), ()          # C: always present

    def drive_type(self, root):
        return self.rng.choice([1, 2, 3, 3, 4, 5, 6]), (self._cstring(root) if root else 0,)

    def get_async_key_state(self, vkey):
        """Seeded keyboard state: the key is usually up; when down it reports the high bit,
        sometimes with the pressed-since-last-call low bit. Draws come from key_rng, a stream
        of its own, so modelling the call shifts no other draw of the case."""
        pick = self.key_rng.randrange(100)
        if pick < 75:
            v = 0
        elif pick < 90:
            v = 0x8000
        elif pick < 96:
            v = 0x8001
        else:
            v = 1
        return v, (vkey,)

    def key_name(self, lparam, buf, n):
        name = f"KEY{(lparam >> 16) & 0x1ff:03X}".encode()                 # a fixed function of the scan code
        if n <= 0:
            return 0, (lparam, self._norm(buf), n)
        out = name[:n - 1]
        self._write(buf, out + bytes(1))
        return len(out), (lparam, self._norm(buf), n)

    def load_cursor(self, hinst, name):
        return 0x00010000 | (name & 0xFFFF), (hinst, name)

    def set_cursor(self, h):
        return 0x00010000 | self.rng.randrange(1, 1 << 12), (h,)

    def show_cursor(self, show):
        return self.rng.randrange(-2, 3) & 0xFFFFFFFF, (show,)

    def post_message(self, hwnd, msg, wparam, lparam):
        return 1, (hwnd, msg, wparam, lparam)

    def peek_message_no_message(self, msg, hwnd, filter_min, filter_max, remove):
        """PeekMessageA with an empty queue: return FALSE without touching lpMsg (the honest
        trivial model for a pump whose next state is 'no message')."""
        return 0, (self._norm(msg), hwnd, filter_min, filter_max, remove)

    def get_window_rect(self, hwnd, lp_rect):
        """The window with its frame: near the corner, a little larger than a common resolution."""
        if not lp_rect:
            return 0, (hwnd, 0)
        x, y = self.gdi_rng.randrange(0, 200), self.gdi_rng.randrange(0, 200)
        w, h = self.gdi_rng.choice(((640, 480), (800, 600), (1024, 768)))
        self._write(lp_rect, struct.pack("<4i", x, y, x + w + 8, y + h + 27))
        return 1, (hwnd, self._norm(lp_rect))

    def move_window(self, hwnd, x, y, w, h, repaint):
        return 1, (hwnd, x, y, w, h, repaint)

    def set_rect(self, p, left, top, right, bottom):
        self._write(p, struct.pack("<4I", left, top, right, bottom))
        return 1, (self._norm(p), left, top, right, bottom)

    def get_class_long(self, hwnd, index):
        """GCL_HCURSOR and the like: a handle, 0 for a class without one."""
        return self.gdi_rng.choice((0, 0x00010003, 0x00010005, 0x0001002B)), (hwnd, index)

    def get_client_rect(self, hwnd, lp_rect):
        """A plausible windowed client area (the game's menu/frontend code sizes UI from it):
        top-left 0,0 and one of a few common resolutions."""
        if not lp_rect:
            return 0, (hwnd, self._norm(lp_rect))
        w = self.rng.choice((640, 800, 1024, 1280))
        h = self.rng.choice((480, 600, 768, 1024))
        self._write(lp_rect, struct.pack("<4i", 0, 0, w, h))
        return 1, (hwnd, self._norm(lp_rect))

    def client_to_screen(self, hwnd, lp_point):
        """A window at a seeded screen offset: client (x, y) becomes (x+ox, y+oy)."""
        if not lp_point:
            return 0, (hwnd, 0, 0)
        x, y = self._ints(lp_point, 2)
        ox, oy = self.rng.randrange(0, 200), self.rng.randrange(0, 150)
        self._write(lp_point, struct.pack("<2i", x + ox, y + oy))
        return 1, (hwnd, x, y)

    def set_cursor_pos(self, x, y):
        return 1, (x, y)

    def text_extent(self, hdc, text, n, p_size):
        if n > 0x1000:
            raise Unsupported(f"GetTextExtentPoint32A of {n:#x} characters")
        try:
            raw = bytes(self.uc.mem_read(text, n)) if n else b""
        except UcError:
            raise Unsupported(f"string at {text:#010x} is not mapped")
        h = self.rng.randrange(8, 33)
        self._write(p_size, struct.pack("<ii", sum((c % 7) + 4 for c in raw), h))   # a fixed function of the text
        return 1, (hdc, raw.decode("latin1"), n, self._norm(p_size))

    def select_object(self, hdc, obj):
        if obj in self.fonts:
            self.dc_font[hdc] = obj
        elif obj in self.dibs:
            self.dc_dib[hdc] = obj
        return 0x01000000 | self.rng.randrange(1, 1 << 16), (hdc, obj)

    def set_color(self, hdc, color):
        return self.rng.randrange(1 << 24), (hdc, color)

    # Fonts and off-screen bitmaps. A stream of their own (gdi_rng): modelling them shifts no other draw.
    def _gdi_handle(self, kind: int) -> int:
        self.gdi_next += 1
        return kind | self.gdi_next << 4 | self.gdi_rng.randrange(16)

    def create_font_resource(self, hidden, res, file, path):
        return int(self.gdi_rng.randrange(8) != 0), (hidden, self._cstring(res), self._cstring(file),
                                                     self._cstring(path) if path else 0)

    def add_font_resource(self, name):
        return int(self.gdi_rng.randrange(8) != 0), (self._cstring(name),)

    def remove_font_resource(self, name):
        return int(self.gdi_rng.randrange(8) != 0), (self._cstring(name),)

    def create_font(self, height, *rest):
        logged = (height,) + rest[:12] + (self._cstring(rest[12]) if rest[12] else 0,)
        if self.gdi_rng.randrange(8) == 0:
            return 0, logged
        px = height - (1 << 32) if height >> 31 else height
        h = self._gdi_handle(0x0A000000)
        self.fonts[h] = min(abs(px), 0x400) or 16
        return h, logged

    def create_dc(self, hdc):
        return self._gdi_handle(0x0B000000), (hdc,)

    def create_dib(self, hdc, info, usage, pp_bits, section, offset):
        """CreateDIBSection of an uncompressed bitmap: zeroed bits, as Windows gives them."""
        size, w, h = self._ints(info, 3)
        _planes, bpp = struct.unpack("<HH", bytes(self.uc.mem_read(info + 12, 4)))
        comp = self._dword(info + 16)
        if size != 40 or section or not pp_bits or w <= 0 or not h or bpp not in (16, 24, 32) or comp not in (0, 3):
            raise Unsupported(f"CreateDIBSection of a {w}x{h} bitmap, {bpp} bits, compression {comp}")
        bits = self._alloc((w * bpp + 31) // 32 * 4 * abs(h), True)
        if not bits:
            raise Unsupported(f"CreateDIBSection of a {w}x{h} bitmap: too large for the stub heap")
        self._write(pp_bits, struct.pack("<I", bits))
        b = self._gdi_handle(0x0C000000)
        self.dibs[b] = (bits, w, h, bpp)
        return b, (hdc, w, h, bpp, comp, usage, self._norm(pp_bits), offset)

    def dc_setting(self, hdc, v):
        return self.gdi_rng.randrange(1, 9), (hdc, v)

    def create_printer_dc(self, driver, device, port, devmode):
        logged = tuple(self._cstring(p) if p else 0 for p in (driver, device, port)) + (self._norm(devmode),)
        return (0 if self.gdi_rng.randrange(8) == 0 else self._gdi_handle(0x0B000000)), logged

    def start_doc(self, hdc, info):
        """DOCINFOA {cbSize, name, output, datatype, type}: a job number, or SP_ERROR."""
        size, name, output = self._ints(info, 3)
        ok = self.gdi_rng.randrange(8) != 0
        return (self.gdi_rng.randrange(1, 500) if ok else 0xFFFFFFFF), (
            hdc, size, self._cstring(name & 0xFFFFFFFF) if name else 0, self._cstring(output & 0xFFFFFFFF) if output else 0)

    def print_step(self, hdc):
        """StartPage, EndPage, EndDoc: positive, or SP_ERROR."""
        return (1 if self.gdi_rng.randrange(8) else 0xFFFFFFFF), (hdc,)

    def text_out(self, hdc, x, y, text, n):
        return 1, (hdc, x, y, n, bytes(self.uc.mem_read(text, n)).decode("latin1") if 0 < n < 0x2000 else 0)

    def move_to(self, hdc, x, y, old):
        if old:
            raise Unsupported("MoveToEx that asks for the old position")
        return 1, (hdc, x, y)

    def line_to(self, hdc, x, y):
        return 1, (hdc, x, y)

    def create_pen(self, style, width, colour):
        return self._gdi_handle(0x0D000000), (style, width, colour)

    def create_font_indirect(self, p):
        """LOGFONTA: 28 bytes and the face name."""
        head = bytes(self.uc.mem_read(p, 28))
        px = abs(struct.unpack_from("<i", head)[0])
        h = self._gdi_handle(0x0A000000)
        self.fonts[h] = min(px, 0x400) or 16
        return h, (head.hex(), self._cstring(p + 28, 64))

    def get_device_caps(self, hdc, index):
        """A page or a screen: the same answer for the same question within a run."""
        rng = random.Random(f"{self.seed}/{hdc}/{index}")
        values = {8: (640, 1024, 2400, 4960), 10: (480, 768, 3300, 7016), 12: (1, 8, 16, 32), 24: (0xFFFFFFFF, 256, 20),
                  88: (96, 300, 600), 90: (96, 300, 600)}.get(index)
        if values is None:
            raise Unsupported(f"GetDeviceCaps {index}")
        return rng.choice(values), (hdc, index)

    def get_text_metrics(self, hdc, p):
        """TEXTMETRICA of the selected font: height, ascent, descent, average and widest character."""
        px = self.fonts.get(self.dc_font.get(hdc), 16)
        avg = max(1, px * self.gdi_rng.randrange(4, 8) // 10)
        self._write(p, struct.pack("<11i", px, px * 4 // 5, px - px * 4 // 5, px // 8, 0, avg, 2 * avg, 400, 0, 96, 96)
                    + bytes((0x20, 0xFF, 0x20, 0x20, 0, 0, 0, 0x26, 0)) + bytes(3))
        return 1, (hdc, self._norm(p))

    def create_rect_rgn(self, x0, y0, x1, y1):
        return self._gdi_handle(0x0E000000), (x0, y0, x1, y1)

    def select_clip_rgn(self, hdc, rgn):
        return self.gdi_rng.randrange(1, 4), (hdc, rgn)

    def get_dc(self, hwnd):
        return self._gdi_handle(0x0B000000), (hwnd,)

    def get_icon_info(self, icon, p):
        """ICONINFO of a square cursor: a colour icon has a 1-bit mask and a 32-bit colour bitmap; a
        black and white one has no colour bitmap and a mask of twice the height."""
        if not icon or not p or self.gdi_rng.randrange(8) == 0:
            return 0, (icon, self._norm(p))
        n, colour = self.gdi_rng.choice((16, 32)), self.gdi_rng.randrange(2)
        mask, picture = self._gdi_handle(0x0C000000), 0
        self.dibs[mask] = (0, n, n if colour else 2 * n, 1)
        if colour:
            picture = self._gdi_handle(0x0C000000)
            self.dibs[picture] = (0, n, n, 32)
        self._write(p, struct.pack("<5I", 0, self.gdi_rng.randrange(n), self.gdi_rng.randrange(n), mask, picture))
        return 1, (icon, self._norm(p))

    def get_object(self, obj, size, p):
        """BITMAP of a bitmap handle this run made."""
        if obj not in self.dibs or size != 24 or not p:
            raise Unsupported(f"GetObjectA of {obj:#010x}, {size} bytes: only bitmaps are modelled")
        if self.gdi_rng.randrange(8) == 0:
            return 0, (obj, size, self._norm(p))
        bits, w, h, bpp = self.dibs[obj]
        self._write(p, struct.pack("<4iHHI", 0, w, abs(h), (w * bpp + 15) // 16 * 2, 1, bpp, bits))
        return 24, (obj, size, self._norm(p))

    def get_di_bits(self, hdc, bitmap, start, lines, bits, info, usage):
        """32-bit rows of an icon's bitmap (GetIconInfo): black or white for a mask, any colour otherwise."""
        _size, w, h = self._ints(info, 3)
        _planes, bpp = struct.unpack("<HH", bytes(self.uc.mem_read(info + 12, 4)))
        have = self.dibs.get(bitmap)
        if have is None or have[0] or not bits or bpp != 32 or self._dword(info + 16) or w != have[1] or h <= 0:
            raise Unsupported(f"GetDIBits of {bitmap:#010x} as {w}x{h}, {bpp} bits")
        rows = max(0, min(lines, have[2] - start))
        if have[3] == 1:
            px = self.gdi_rng.choices((bytes(4), b"\xff\xff\xff\0"), k=rows * w)
            self._write(bits, b"".join(px))
        else:
            self._write(bits, b"".join(self.gdi_rng.randrange(1 << 24).to_bytes(4, "little") for _ in range(rows * w)))
        return rows, (hdc, bitmap, start, lines, self._norm(bits), self._norm(info), usage)

    def delete_gdi(self, h):
        for d in (self.fonts, self.dibs, self.dc_font, self.dc_dib):
            d.pop(h, None)
        return 1, (h,)

    def _wide(self, text, n):
        if n > 0x1000:
            raise Unsupported(f"a text call with {n:#x} characters")
        try:
            return struct.unpack(f"<{n}H", bytes(self.uc.mem_read(text, 2 * n))) if n else ()
        except UcError:
            raise Unsupported(f"string at {text:#010x} is not mapped")

    def _extent(self, hdc, chars) -> tuple[int, int]:
        """Width and height of the text in the selected font: a fixed function of both."""
        px = self.fonts.get(self.dc_font.get(hdc, 0), 16)
        return sum(max(1, px * ((c * 40503 >> 4) % 9 + 3) // 12) for c in chars), px

    def text_extent_w(self, hdc, text, n, p_size):
        chars = self._wide(text, n)
        self._write(p_size, struct.pack("<ii", *self._extent(hdc, chars)))
        return 1, (hdc, chars, n, self._norm(p_size))

    def ext_text_out_w(self, hdc, x, y, options, rect, text, n, dx):
        """Seeded black, white and grey pixels in the text's cell, clipped to the selected bitmap."""
        chars = self._wide(text, n)
        logged = (hdc, x, y, options, self._ints(rect, 4) if rect else 0, chars, n, self._norm(dx))
        dib = self.dibs.get(self.dc_dib.get(hdc, 0))
        if dib is None:
            return 1, logged
        bits, w, h, bpp = dib
        if bpp != 32:
            raise Unsupported(f"ExtTextOutW into a {bpp}-bit bitmap")
        x, y = (v - (1 << 32) if v >> 31 else v for v in (x, y))
        tw, th = self._extent(hdc, chars)
        x0, x1 = max(0, x), min(w, x + tw)
        for row in range(max(0, y), min(abs(h), y + th)):
            if x0 < x1:
                at = row if h < 0 else h - 1 - row             # a positive height is stored bottom-up
                line = b"".join(self.gdi_rng.choices((bytes(4), b"\xff\xff\xff\0", b"\x80\x80\x80\0"), (5, 4, 1), k=x1 - x0))
                self._write(bits + 4 * (at * w + x0), line)
        return 1, logged

    # CRT support: the runs are single-threaded, so locks never block and interlocked ops are plain
    def _dword(self, p):
        try:
            return struct.unpack("<I", bytes(self.uc.mem_read(p, 4)))[0]
        except UcError:
            raise Unsupported(f"pointer {p:#010x} is not mapped")

    def _ints(self, p, n):
        try:
            return struct.unpack(f"<{n}i", bytes(self.uc.mem_read(p, 4 * n)))
        except UcError:
            raise Unsupported(f"pointer {p:#010x} is not mapped")

    def cs_init(self, p):                    # XP layout: DebugInfo, LockCount, RecursionCount, Owner, Sem, Spin
        self._write(p, struct.pack("<IiiIII", 0, -1, 0, 0, 0, 0))
        return 0, (self._norm(p),)

    def cs_enter(self, p):
        lock, rec = self._ints(p + 4, 2)
        self._write(p + 4, struct.pack("<iiI", lock + 1, rec + 1, THREAD_ID))
        return 0, (self._norm(p),)

    def cs_leave(self, p):
        lock, rec = self._ints(p + 4, 2)
        self._write(p + 4, struct.pack("<iiI", lock - 1, rec - 1, THREAD_ID if rec - 1 > 0 else 0))
        return 0, (self._norm(p),)

    def cs_delete(self, p):
        return 0, (self._norm(p),)

    def interlocked_inc(self, p):
        v = (self._dword(p) + 1) & 0xFFFFFFFF
        self._write(p, struct.pack("<I", v))
        return v, (self._norm(p),)

    def interlocked_dec(self, p):
        v = (self._dword(p) - 1) & 0xFFFFFFFF
        self._write(p, struct.pack("<I", v))
        return v, (self._norm(p),)

    def interlocked_xchg(self, p, v):
        old = self._dword(p)
        self._write(p, struct.pack("<I", v))
        return old, (self._norm(p), v)

    def thread_id(self):
        return THREAD_ID, ()

    def process_id(self):
        return PROCESS_ID, ()

    def tls_alloc(self):
        i, self.tls_next = self.tls_next, self.tls_next + 1
        self.tls[i] = 0
        return i, ()

    def tls_get(self, i):
        self.last_error = 0
        return self.tls.setdefault(i, 0), (i,)      # a slot allocated before this run starts empty

    def tls_set(self, i, v):
        self.tls[i] = v
        return 1, (i, self._norm(v))

    def tls_free(self, i):
        self.tls.pop(i, None)
        return 1, (i,)

    # ------------------------------------------------ registry: seeded machine values and values written by the run
    # A valid environment the game handles (D3DX's CPU-dispatch setup asks for an optional key,
    # GP4 for optional settings); the calls are logged and compared like every other import.
    # Opens still succeed half the time. A successful open of GP4's Audio key can now find the
    # seeded GUID/Desc/Module/EAX values, a DirectX open its SDK path, and any key the values the
    # run itself wrote (i01's settings path). Missing values still return ERROR_FILE_NOT_FOUND.
    def _reg_path(self, hkey: int, sub: str) -> str:
        base = REG_ROOTS.get(hkey, self.reg_paths.get(hkey, ""))
        parts = []
        for text in (base, sub):
            parts += [p for p in text.replace("/", "\\").split("\\") if p]
        return "\\".join(parts).lower()

    def reg_open_key(self, hkey, sub, ph):
        subname = self._cstring(sub) if sub else ""
        logged = (hkey, subname if sub else None, self._norm(ph))
        if not ph:
            return 87, logged                        # ERROR_INVALID_PARAMETER
        path = self._reg_path(hkey, subname)
        can_open = self.rng.randrange(2) == 0
        if (self.dsound_usable is False and
                path == "hkey_local_machine\\software\\infogrames\\grand prix 4\\audio"):
            can_open = False
        if can_open:
            h, self.next_reg = self.next_reg, self.next_reg + 4
            self.reg_keys.add(h)
            self.reg_paths[h] = path
            self._write(ph, struct.pack("<I", h))
            return 0, logged                         # ERROR_SUCCESS
        self._write(ph, b"\0\0\0\0")
        return 2, logged                             # ERROR_FILE_NOT_FOUND

    def reg_open_key_ex(self, hkey, sub, options, sam, ph):
        eax, logged = self.reg_open_key(hkey, sub, ph)
        return eax, logged + (options, sam)

    def reg_query_value_ex(self, hkey, name, reserved, ptype, data, pcb):
        value_name = self._cstring(name) if name else ""
        logged = (hkey, value_name if name else None, self._norm(ptype), self._norm(data), self._norm(pcb))
        if hkey not in self.reg_keys:
            return 6, logged                         # ERROR_INVALID_HANDLE
        key = (self.reg_paths.get(hkey, ""), value_name.lower())
        found = self.reg_written.get(key) or self.reg_machine.get(key)
        if found is None:
            return 2, logged                         # ERROR_FILE_NOT_FOUND
        dwtype, raw = found
        if data and not pcb:
            return 87, logged                        # ERROR_INVALID_PARAMETER
        try:
            capacity = struct.unpack("<I", bytes(self.uc.mem_read(pcb, 4)))[0] if pcb else len(raw)
        except UcError:
            raise Unsupported(f"size pointer {pcb:#010x} is not mapped")
        if data and capacity < len(raw):
            self._write(pcb, struct.pack("<I", len(raw)))
            return 234, logged                       # ERROR_MORE_DATA
        if ptype:
            self._write(ptype, struct.pack("<I", dwtype))
        if data:
            self._write(data, raw)
        if pcb:
            self._write(pcb, struct.pack("<I", len(raw)))
        return 0, logged                             # ERROR_SUCCESS

    def reg_create_key_ex(self, hkey, sub, reserved, cls, options, sam, sec, ph, pdisp):
        """A create that succeeds (4 of 5): the new key lives in reg_keys so values can be
        written to it and it can be closed (i01: GP4 stores its settings under a key it
        creates on first run)."""
        subname = self._cstring(sub) if sub else ""
        logged = (hkey, subname if sub else None, reserved,
                  self._cstring(cls) if cls else None, options, sam,
                  self._norm(sec), self._norm(ph), self._norm(pdisp))
        if not ph:
            return 87, logged                        # ERROR_INVALID_PARAMETER
        if self.rng.randrange(5) == 0:
            self._write(ph, b"\0\0\0\0")
            return 5, logged                         # ERROR_ACCESS_DENIED
        h, self.next_reg = self.next_reg, self.next_reg + 4
        self.reg_keys.add(h)
        self.reg_paths[h] = self._reg_path(hkey, subname)
        self._write(ph, struct.pack("<I", h))
        if pdisp:
            self._write(pdisp, struct.pack("<I", self.rng.choice((1, 2))))   # REG_CREATED / REG_OPENED
        return 0, logged                             # ERROR_SUCCESS

    def reg_set_value_ex(self, hkey, name, reserved, dwtype, data, cb):
        if cb > MAX_IO:
            raise Unsupported(f"RegSetValueExA of {cb:#x} bytes")
        try:
            raw = b"" if not data or cb == 0 else bytes(self.uc.mem_read(data, cb))
        except UcError:
            raise Unsupported(f"pointer {data:#010x} is not mapped")
        value_name = self._cstring(name) if name else ""
        # log the value as text: _show() formats non-str args as hex ints, and bytes would crash it
        logged = (hkey, value_name if name else None, reserved, dwtype,
                  raw.hex() if len(raw) <= 32 else hashlib.sha256(raw).hexdigest()[:16], cb)
        if hkey not in self.reg_keys:
            return 6, logged                         # ERROR_INVALID_HANDLE
        if self.rng.randrange(8) == 0:
            return 5, logged                         # ERROR_ACCESS_DENIED
        self.reg_written[(self.reg_paths.get(hkey, ""), value_name.lower())] = (dwtype, raw)
        return 0, logged                             # ERROR_SUCCESS

    def reg_close_key(self, hkey):
        if hkey in self.reg_keys:
            self.reg_keys.remove(hkey)
            self.reg_paths.pop(hkey, None)
            return 0, (hkey,)                        # ERROR_SUCCESS
        return 6, (hkey,)                            # ERROR_INVALID_HANDLE

    def get_version(self):
        """GetVersion for the same fixed operating system as GetVersionExA: Windows XP SP3
        (5.1.2600, NT). The low byte is the major version, the next byte the minor one, and
        bits 16..29 the build; bit 31 is clear on NT."""
        return 0x0A280105, ()

    def get_version_ex(self, p):
        """A fixed Windows XP SP3 (5.1.2600, NT platform): OSVERSIONINFOA, or the EX form (size 156)."""
        size = struct.unpack("<I", bytes(self.uc.mem_read(p, 4)))[0] if p else 0
        if size not in (148, 156):
            self.last_error = 87                     # ERROR_INVALID_PARAMETER
            return 0, (self._norm(p), size)
        info = struct.pack("<5I", size, 5, 1, 2600, 2) + b"Service Pack 3".ljust(128, b"\0")
        if size == 156:
            info += struct.pack("<HHHBB", 3, 0, 0x100, 1, 0)   # SP 3.0, suite single-user TS, workstation
        self._write(p, info)
        return 1, (self._norm(p), size)

    def is_processor_feature_present(self, feature):
        """No extension reported (MMX, SSE, 3DNow!, ...): D3DX's CPU dispatch then keeps its plain x87
        routines - a valid configuration, and the one the emulator runs most faithfully."""
        return 0, (feature,)

    def get_file_type(self, h):
        if self._file(h) is not None:
            return 1, (h,)                           # FILE_TYPE_DISK
        self.last_error = 6                          # ERROR_INVALID_HANDLE
        return 0, (h,)                               # FILE_TYPE_UNKNOWN

    def get_last_error(self):
        return self.last_error, ()

    def set_last_error(self, v):
        self.last_error = v
        return 0, (v,)

    def virtual_alloc(self, addr, size, kind, protect):
        if addr:                              # committing pages of an earlier reservation: mapped already
            if not VALLOC_BASE <= addr < self.valloc_next:
                raise Unsupported(f"VirtualAlloc at {addr:#010x}, outside this run's reservations")
            return addr, (addr, size, kind, protect)
        size = (size + 0xFFFF) & ~0xFFFF          # allocation granularity
        if self.valloc_next + size > VALLOC_BASE + VALLOC_SIZE:
            return 0, (0, size, kind, protect)
        p = self.valloc_next
        self.valloc_next += size
        return p, (0, size, kind, protect)

    def virtual_free(self, addr, size, kind):
        return 1, (self._norm(addr), size, kind)

    def mb_to_wc(self, cp, flags, src, n, dst, cap):
        raw = (self._cstring(src).encode("latin1") + bytes(1)) if n == 0xFFFFFFFF else bytes(self.uc.mem_read(src, n))
        out = raw.decode("cp1252", errors="replace").encode("utf-16-le")
        chars = len(out) // 2
        if cap:
            if chars > cap:
                self.last_error = 122             # ERROR_INSUFFICIENT_BUFFER
                return 0, (cp, flags, raw.hex(), cap)
            self._write(dst, out)
        return chars, (cp, flags, raw.hex(), cap)

    def wc_to_mb(self, cp, flags, src, n, dst, cap, default, used):
        if n == 0xFFFFFFFF:
            buf = bytearray()
            while len(buf) < 0x10000:
                ch = bytes(self.uc.mem_read(src + len(buf), 2))
                buf += ch
                if ch == bytes(2):
                    break
            raw = bytes(buf)
        else:
            raw = bytes(self.uc.mem_read(src, 2 * n))
        out = raw.decode("utf-16-le", errors="replace").encode("cp1252", errors="replace")
        if used:
            self._write(used, struct.pack("<I", int(b"?" in out)))
        if cap:
            if len(out) > cap:
                self.last_error = 122
                return 0, (cp, flags, raw.hex(), cap)
            self._write(dst, out)
        return len(out), (cp, flags, raw.hex(), cap, self._norm(default))

    def std_handle(self, which):
        return {0xFFFFFFF6: 0x00000F10, 0xFFFFFFF5: 0x00000F14, 0xFFFFFFF4: 0x00000F18}.get(which, INVALID_HANDLE), (which,)

    def startup_info(self, p):
        """A fixed STARTUPINFOA (68 bytes): cb only, no title/desktop, no inherited handles
        (cbReserved2 = 0, lpReserved2 = NULL) - what a process started from Explorer sees. The CRT's
        _ioinit reads it to set up the low-level handle table."""
        self._write(p, struct.pack("<I", 68) + bytes(64))
        return 0, (self._norm(p),)

    def system_info(self, p):
        """A fixed single-processor x86 machine (SYSTEM_INFO, 36 bytes). GP4 reads only
        dwProcessorType at +0x18 in its start-up probe; the rest is the ordinary 32-bit Windows XP
        layout: 4 KiB pages, the usual user address range and 64 KiB allocation granularity."""
        self._write(p, struct.pack("<HH7IHH", 0, 0, 0x1000, 0x00010000, 0x7FFEFFFF,
                                   1, 1, 586, 0x00010000, 6, 0))
        return 0, (self._norm(p),)

    def set_handle_count(self, n):
        return n, (n,)                               # Win32: no effect, returns the argument

    def module_file_name(self, h, buf, n):
        text = MODULE_PATH.encode()
        if n:
            self._write(buf, (text + bytes(1))[:n])
        return min(len(text), max(n - 1, 0)), (h, n)

    def module_handle(self, name):
        """NULL or the game's own module name ("GP4.exe", "gp4", any path ending in it): the image
        base 0x400000 (the image has no relocations, so this is its address in every run). Any other
        module is not loaded: 0 with ERROR_MOD_NOT_FOUND."""
        if not name:
            return MODULE_BASE, (0,)
        text = self._cstring(name, 260)
        base = text.replace("/", "\\").rsplit("\\", 1)[-1].lower()
        if base in ("gp4.exe", "gp4"):
            return MODULE_BASE, (text,)
        self.last_error = 126                        # ERROR_MOD_NOT_FOUND
        return 0, (text,)

    def create_mutex(self, sa, initial_owner, name_ptr):
        """Always a fresh handle; only a second creation of the same name reports
        ERROR_ALREADY_EXISTS (the game's single-instance check keyes on it)."""
        name = self._cstring(name_ptr) if name_ptr else ""
        h, self.next_mutex = self.next_mutex, self.next_mutex + 4
        self.last_error = 183 if name and name in self.mutex_names else 0   # ERROR_ALREADY_EXISTS
        if name:
            self.mutex_names.add(name)
        return h, (self._norm(sa), initial_owner, name)

    def create_sync_object(self, sa, a, b, name_ptr):
        """CreateEventA(sa, manual, initial, name) and CreateSemaphoreA(sa, initial, maximum, name): a fresh handle."""
        name = self._cstring(name_ptr) if name_ptr else ""
        h, self.next_mutex = self.next_mutex, self.next_mutex + 4
        self.last_error = 0
        return h, (self._norm(sa), a, b, name)

    def wait_for_single_object(self, h, ms):
        """One thread runs, so an endless wait succeeds at once; one with a limit may also run out."""
        if not h:
            self.last_error = 6
            return 0xFFFFFFFF, (h, ms)
        return (0 if ms == 0xFFFFFFFF or self.gdi_rng.randrange(2) else 0x102), (h, ms)

    def release_mutex(self, h):
        return int(h != 0), (h,)

    def co_create_instance(self, clsid_p, outer, ctx, iid_p, pp):
        """CoCreateInstance for the two DirectPlay classes GP4 uses. Unknown classes or interfaces
        are outside the model; creation itself fails with E_OUTOFMEMORY in about one case in eight."""
        from .com_dp import COCREATE, COCREATE_NAMES
        if outer:
            raise Unsupported("CoCreateInstance with aggregation")
        clsid = bytes(self.uc.mem_read(clsid_p, 16))
        iid = bytes(self.uc.mem_read(iid_p, 16))
        if clsid not in COCREATE or iid not in COCREATE[clsid]:
            raise Unsupported("CoCreateInstance for a class or interface the model does not know")
        ok = self.rng.randrange(8)
        self._write(pp, struct.pack("<I", self.com.new(COCREATE[clsid][iid]) if ok else 0))
        return (0 if ok else 0x8007000E), (COCREATE_NAMES[clsid], outer, ctx, COCREATE_NAMES[iid], self._norm(pp))

    # DirectX entry points (the objects' methods are modelled in gp4re/com.py)
    def direct3d_create(self, sdk):
        return (self.com.new("IDirect3D8") if self.rng.randrange(16) else 0), (sdk,)

    def direct_input_create(self, hinst, version, riid, pp, outer):
        from .com_dx import IIDS
        want = IIDS.get(bytes(self.uc.mem_read(riid, 16)))
        if want != "IDirectInput8A" or outer:
            raise Unsupported("DirectInput8Create for another interface or with aggregation")
        ok = self.rng.randrange(16)
        self._write(pp, struct.pack("<I", self.com.new("IDirectInput8A") if ok else 0))
        return (0 if ok else 0x80040154), (hinst, version, "IID_IDirectInput8A", self._norm(pp))

    def direct_sound_create(self, guid, pp, outer):
        if outer:
            raise Unsupported("DirectSoundCreate8 with aggregation")
        device = bytes(self.uc.mem_read(guid, 16)).hex() if guid else None
        ok = self.rng.randrange(8)
        self._write(pp, struct.pack("<I", self.com.new("IDirectSound8") if ok else 0))
        return (0 if ok else DSERR_NODRIVER), (device, self._norm(pp))

    # ---------------------------------------------------------------- Bink video
    def _bink_fields(self, h: int) -> tuple[int, int, int, int, int, int, int]:
        """The public prefix of a Bink 1 handle: width, height, frames, current and last frame,
        frame-rate numerator and denominator. GP4 reads these fields straight out of the handle."""
        if not h or h & 3:
            raise Unsupported(f"Bink handle {h:#010x} is invalid")
        try:
            return struct.unpack("<7I", bytes(self.uc.mem_read(h, 28)))
        except UcError:
            raise Unsupported(f"Bink handle {h:#010x} is not mapped")

    def _bink_write_frame(self, h: int, frame: int, last: int) -> None:
        self._write(h + 0x0C, struct.pack("<II", frame & 0xFFFFFFFF, last & 0xFFFFFFFF))

    def bink_open(self, name_p, flags):
        """Open a seeded valid video, or fail in about one case in eight. The fake handle is a
        heap block because game code reads the public BINK header directly from it."""
        name = self._cstring(name_p)
        logged = (name, flags)
        if self.bink_rng.randrange(8) == 0:
            return 0, logged
        h = self._alloc(0x100, True)
        if not h:
            return 0, logged
        width, height = self.bink_rng.choice(((320, 240), (640, 480), (512, 256), (256, 256)))
        frames = self.bink_rng.choice((1, 2, 15, 60, 300))
        rate = self.bink_rng.choice((15, 25, 30))
        # Width, Height, Frames, FrameNum=1, LastFrameNum=0, FrameRate, FrameRateDiv.
        self._write(h, struct.pack("<7I", width, height, frames, 1, 0, rate, 1))
        return h, logged

    def bink_close(self, h):
        self._bink_fields(h)                         # an invalid/closed handle is outside the model
        return 0, (self._norm(h),)

    def bink_wait(self, h):
        self._bink_fields(h)
        # BinkWait is the timing gate: nonzero means the next frame is not due. Keep both
        # outcomes common so mode-1 playback covers the service and decode branches.
        return (1 if self.bink_rng.randrange(8) < 3 else 0), (self._norm(h),)

    def bink_service(self, h):
        self._bink_fields(h)
        return 0, (self._norm(h),)

    def bink_do_frame(self, h):
        width, height, frames, frame, last, rate, div = self._bink_fields(h)
        self._bink_write_frame(h, frame, frame)      # the current frame has been decoded
        return 0, (self._norm(h),)

    def bink_next_frame(self, h):
        width, height, frames, frame, last, rate, div = self._bink_fields(h)
        self._bink_write_frame(h, frame + 1, frame)  # one past Frames is the finished state
        return 0, (self._norm(h),)

    def bink_goto(self, h, frame, flags):
        self._bink_fields(h)
        self._bink_write_frame(h, frame, (frame - 1) & 0xFFFFFFFF)
        return 0, (self._norm(h), frame, flags)

    def bink_copy_to_buffer(self, h, dest, pitch_raw, destheight, destx, desty, flags):
        """Copy a deterministic stand-in frame into the destination rectangle.

        The return is 0 (the measured Bink 1 convention even for a successful copy), while the
        memory effect matters: Width/Height come from the public handle, the low surface selector
        picks 16/24/32-bit pixels, and the signed pitch and x/y clip the rows. Absurd input
        dimensions are outside the model rather than a silent multi-gigabyte write.
        """
        logged = (self._norm(h), self._norm(dest), pitch_raw, destheight, destx, desty, flags)
        width, height, frames, frame, last, rate, div = self._bink_fields(h)
        if not dest:
            return 0, logged
        if not (0 < width <= 4096 and 0 < height <= 4096 and destheight <= 4096):
            raise Unsupported(f"Bink frame geometry {width}x{height} into height {destheight}")
        pitch = struct.unpack("<i", struct.pack("<I", pitch_raw))[0]
        if pitch == 0 or abs(pitch) > MAX_IO:
            raise Unsupported(f"Bink destination pitch {pitch}")
        selector = flags & 0xFF
        bpp = 4 if selector == 3 else 3 if selector == 1 else 2
        avail_rows = destheight - desty if desty < destheight else 0
        rows = min(height, avail_rows)
        avail_cols = max(0, abs(pitch) - destx * bpp) // bpp
        cols = min(width, avail_cols)
        if rows and cols:
            rowbytes = cols * bpp
            if rows * rowbytes > MAX_IO:
                raise Unsupported(f"Bink copy of {rows * rowbytes:#x} bytes")
            seed = hashlib.sha256(struct.pack("<6I", width, height, frame, flags, bpp, self.seed)).digest()
            row = bytes(seed[k % len(seed)] for k in range(rowbytes))
            for y in range(rows):
                off = (desty + y) * pitch + destx * bpp
                self._write(dest + off, row)
        return 0, logged

    def bink_set_volume(self, h, track, volume):
        self._bink_fields(h)
        return 0, (self._norm(h), track, volume)

    def bink_set_sound_system(self, open_fn, param):
        return 1, (open_fn, param)

    def bink_open_direct_sound(self, param):
        return self._alloc(16, True), (param,)

    def direct_sound_enumerate(self, cb, ctx):
        """DirectSoundEnumerateA: 1-in-8 no driver at all (DSERR_NODRIVER, the callback
        never runs); otherwise 0..3 stub-heap devices - the primary driver first, then
        "Sound Device i" with a random GUID - each delivered through the callback."""
        logged = (cb, self._norm(ctx))
        pinned = "dsound:usable" in self.env_pin.split("+")
        if not pinned and self.rng.randrange(8) == 0:
            self.dsound_usable = False
            return DSERR_NODRIVER, logged
        # env=dsound:usable is the lead-evidenced input-domain pin for code that
        # assumes the machine's sound device exists: enumeration succeeds and,
        # behind the primary-device entry, reports one or two real devices.
        n_devs = 2 + self.rng.randrange(2) if pinned else self.rng.randrange(4)
        if n_devs >= 2:
            self.dsound_usable = True
        elif self.dsound_usable is not True:
            self.dsound_usable = False
        items = ([(0, self._alloc_cstr("Primary Sound Driver"), self._alloc_cstr(""), ctx)] if n_devs
                 else [])
        items += [(self._alloc_bytes(self.rng.randbytes(16)), self._alloc_cstr(f"Sound Device {i}"),
                   self._alloc_cstr(f"dsdrv{i}.dll"), ctx) for i in range(1, n_devs)]
        self.start_callback_enum(self._cur_ret, self._cur_esp, cb, items, 0, "dsound.dll!#2")
        return CALLBACK_PENDING, logged

    # ---------------------------------------------------------------- dispatch
    def call(self, name: str) -> None:
        """Run the model at an import trap: pop the stdcall frame and return to the caller."""
        nargs, fn = STUBS[name]
        uc = self.uc
        esp = uc.reg_read(X.UC_X86_REG_ESP)
        try:
            ret, *args = struct.unpack(f"<{1 + nargs}I", bytes(uc.mem_read(esp, 4 + 4 * nargs)))
        except UcError:
            raise Unsupported("stack frame is not mapped")
        self._cur_ret, self._cur_esp = ret, esp + 4 + 4 * nargs
        eax, logged = fn(self, *args)
        short = name.split("!", 1)[-1]
        self.log.append((short,) + tuple(logged))
        result = None if eax is CALLBACK_PENDING else eax & 0xFFFFFFFF
        self.trace_log.append((short, tuple(logged), result))
        uc.reg_write(X.UC_X86_REG_ECX, 0)                    # volatile registers: a fixed clobber
        uc.reg_write(X.UC_X86_REG_EDX, 0)
        if eax is CALLBACK_PENDING:
            return                                           # redirected into a callback frame
        uc.reg_write(X.UC_X86_REG_EAX, eax & 0xFFFFFFFF)
        uc.reg_write(X.UC_X86_REG_ESP, esp + 4 + 4 * nargs)
        uc.reg_write(X.UC_X86_REG_EIP, ret)


STUBS = {
    "kernel32.dll!GetProcessHeap": (0, ImportStubs.get_process_heap),
    "kernel32.dll!HeapAlloc": (3, ImportStubs.heap_alloc),
    "kernel32.dll!HeapFree": (3, ImportStubs.heap_free),
    "kernel32.dll!HeapReAlloc": (4, ImportStubs.heap_realloc),
    "kernel32.dll!HeapSize": (3, ImportStubs.heap_size),
    "kernel32.dll!HeapValidate": (3, ImportStubs.heap_validate),
    "kernel32.dll!lstrcatA": (2, ImportStubs.lstrcat),
    "kernel32.dll!lstrcpyA": (2, ImportStubs.lstrcpy),
    "kernel32.dll!OutputDebugStringA": (1, ImportStubs.output_debug_string),
    "kernel32.dll!GetTickCount": (0, ImportStubs.tick),
    "kernel32.dll!QueryPerformanceCounter": (1, ImportStubs.qpc_counter),
    "kernel32.dll!QueryPerformanceFrequency": (1, ImportStubs.qpc_frequency),
    "kernel32.dll!Sleep": (1, ImportStubs.sleep),
    "kernel32.dll!GetSystemTimeAsFileTime": (1, ImportStubs.system_time_as_file_time),
    "kernel32.dll!GlobalAlloc": (2, ImportStubs.global_alloc),
    "kernel32.dll!GlobalFree": (1, ImportStubs.global_free),
    "kernel32.dll!GlobalHandle": (1, ImportStubs.global_handle),
    "kernel32.dll!GlobalMemoryStatus": (1, ImportStubs.global_memory_status),
    "kernel32.dll!GetLocalTime": (1, ImportStubs.local_time),
    "kernel32.dll!GetSystemTime": (1, ImportStubs.local_time),
    "kernel32.dll!FileTimeToLocalFileTime": (2, ImportStubs.file_time_to_local_file_time),
    "kernel32.dll!FileTimeToSystemTime": (2, ImportStubs.file_time_to_system_time),
    "kernel32.dll!GetTimeZoneInformation": (1, ImportStubs.timezone_information),
    "kernel32.dll!CreateFileA": (7, ImportStubs.create_file),
    "kernel32.dll!ReadFile": (5, ImportStubs.read_file),
    "kernel32.dll!WriteFile": (5, ImportStubs.write_file),
    "kernel32.dll!SetFilePointer": (4, ImportStubs.set_file_pointer),
    "kernel32.dll!GetFileSize": (2, ImportStubs.get_file_size),
    "kernel32.dll!CloseHandle": (1, ImportStubs.close_handle),
    "kernel32.dll!CreateFileMappingA": (6, ImportStubs.create_file_mapping),
    "kernel32.dll!MapViewOfFile": (5, ImportStubs.map_view_of_file),
    "kernel32.dll!UnmapViewOfFile": (1, ImportStubs.unmap_view_of_file),
    "kernel32.dll!FindFirstFileA": (2, ImportStubs.find_first_file),
    "kernel32.dll!FindNextFileA": (2, ImportStubs.find_next_file),
    "kernel32.dll!FindClose": (1, ImportStubs.find_close),
    "kernel32.dll!DeleteFileA": (1, ImportStubs.path_op),
    "kernel32.dll!MoveFileA": (2, ImportStubs.move_file),
    "kernel32.dll!SetCurrentDirectoryA": (1, ImportStubs.set_current_directory),
    "kernel32.dll!CreateDirectoryA": (2, ImportStubs.create_directory),
    "kernel32.dll!GetFileAttributesA": (1, ImportStubs.file_attributes),
    "kernel32.dll!GetCurrentDirectoryA": (2, ImportStubs.current_directory),
    "kernel32.dll!GetFullPathNameA": (4, ImportStubs.full_path_name),
    "kernel32.dll!GetPrivateProfileStringA": (6, ImportStubs.private_profile_string),
    "user32.dll!MapVirtualKeyA": (2, ImportStubs.map_virtual_key),
    "user32.dll!MessageBoxA": (4, ImportStubs.message_box),
    "user32.dll!MessageBoxExA": (5, ImportStubs.message_box_ex),
    "user32.dll!PostMessageA": (4, ImportStubs.post_message),
    "user32.dll!PeekMessageA": (5, ImportStubs.peek_message_no_message),
    "user32.dll!GetAsyncKeyState": (1, ImportStubs.get_async_key_state),
    "user32.dll!GetKeyNameTextA": (3, ImportStubs.key_name),
    "user32.dll!LoadCursorA": (2, ImportStubs.load_cursor),
    "user32.dll!SetCursor": (1, ImportStubs.set_cursor),
    "user32.dll!ShowCursor": (1, ImportStubs.show_cursor),
    "user32.dll!GetWindowRect": (2, ImportStubs.get_window_rect),
    "user32.dll!MoveWindow": (6, ImportStubs.move_window),
    "user32.dll!SetRect": (5, ImportStubs.set_rect),
    "user32.dll!GetClassLongA": (2, ImportStubs.get_class_long),
    "user32.dll!GetDC": (1, ImportStubs.get_dc),
    "user32.dll!GetIconInfo": (2, ImportStubs.get_icon_info),
    "user32.dll!GetClientRect": (2, ImportStubs.get_client_rect),
    "user32.dll!ClientToScreen": (2, ImportStubs.client_to_screen),
    "user32.dll!SetCursorPos": (2, ImportStubs.set_cursor_pos),
    "kernel32.dll!GetLogicalDrives": (0, ImportStubs.logical_drives),
    "kernel32.dll!GetDriveTypeA": (1, ImportStubs.drive_type),
    "gdi32.dll!GetObjectA": (3, ImportStubs.get_object),
    "gdi32.dll!GetDIBits": (7, ImportStubs.get_di_bits),
    "gdi32.dll!CreateDCA": (4, ImportStubs.create_printer_dc),
    "gdi32.dll!StartDocA": (2, ImportStubs.start_doc),
    "gdi32.dll!StartPage": (1, ImportStubs.print_step),
    "gdi32.dll!EndPage": (1, ImportStubs.print_step),
    "gdi32.dll!EndDoc": (1, ImportStubs.print_step),
    "gdi32.dll!TextOutA": (5, ImportStubs.text_out),
    "gdi32.dll!MoveToEx": (4, ImportStubs.move_to),
    "gdi32.dll!LineTo": (3, ImportStubs.line_to),
    "gdi32.dll!CreatePen": (3, ImportStubs.create_pen),
    "gdi32.dll!CreateFontIndirectA": (1, ImportStubs.create_font_indirect),
    "gdi32.dll!GetDeviceCaps": (2, ImportStubs.get_device_caps),
    "gdi32.dll!GetTextMetricsA": (2, ImportStubs.get_text_metrics),
    "gdi32.dll!CreateRectRgn": (4, ImportStubs.create_rect_rgn),
    "gdi32.dll!SelectClipRgn": (2, ImportStubs.select_clip_rgn),
    "gdi32.dll!SelectObject": (2, ImportStubs.select_object),
    "gdi32.dll!SetTextColor": (2, ImportStubs.set_color),
    "gdi32.dll!SetBkColor": (2, ImportStubs.set_color),
    "gdi32.dll!GetTextExtentPoint32A": (4, ImportStubs.text_extent),
    "gdi32.dll!CreateScalableFontResourceA": (4, ImportStubs.create_font_resource),
    "gdi32.dll!AddFontResourceA": (1, ImportStubs.add_font_resource),
    "gdi32.dll!RemoveFontResourceA": (1, ImportStubs.remove_font_resource),
    "gdi32.dll!CreateFontA": (14, ImportStubs.create_font),
    "gdi32.dll!CreateCompatibleDC": (1, ImportStubs.create_dc),
    "gdi32.dll!CreateDIBSection": (6, ImportStubs.create_dib),
    "gdi32.dll!SetTextAlign": (2, ImportStubs.dc_setting),
    "gdi32.dll!SetMapMode": (2, ImportStubs.dc_setting),
    "gdi32.dll!GetTextExtentPoint32W": (4, ImportStubs.text_extent_w),
    "gdi32.dll!ExtTextOutW": (8, ImportStubs.ext_text_out_w),
    "gdi32.dll!DeleteObject": (1, ImportStubs.delete_gdi),
    "gdi32.dll!DeleteDC": (1, ImportStubs.delete_gdi),
    "winspool.drv!EnumPrintersA": (7, ImportStubs.enum_printers),
    "winspool.drv!OpenPrinterA": (3, ImportStubs.open_printer),
    "winspool.drv!DocumentPropertiesA": (6, ImportStubs.document_properties),
    "winspool.drv!ClosePrinter": (1, ImportStubs.close_printer),
    "winmm.dll!timeGetTime": (0, ImportStubs.tick),
    "kernel32.dll!InitializeCriticalSection": (1, ImportStubs.cs_init),
    "kernel32.dll!EnterCriticalSection": (1, ImportStubs.cs_enter),
    "kernel32.dll!LeaveCriticalSection": (1, ImportStubs.cs_leave),
    "kernel32.dll!DeleteCriticalSection": (1, ImportStubs.cs_delete),
    "kernel32.dll!InterlockedIncrement": (1, ImportStubs.interlocked_inc),
    "kernel32.dll!InterlockedDecrement": (1, ImportStubs.interlocked_dec),
    "kernel32.dll!InterlockedExchange": (2, ImportStubs.interlocked_xchg),
    "kernel32.dll!GetCurrentThreadId": (0, ImportStubs.thread_id),
    "kernel32.dll!GetCurrentProcessId": (0, ImportStubs.process_id),
    "kernel32.dll!TlsAlloc": (0, ImportStubs.tls_alloc),
    "kernel32.dll!TlsGetValue": (1, ImportStubs.tls_get),
    "kernel32.dll!TlsSetValue": (2, ImportStubs.tls_set),
    "kernel32.dll!TlsFree": (1, ImportStubs.tls_free),
    "kernel32.dll!GetLastError": (0, ImportStubs.get_last_error),
    "kernel32.dll!GetFileType": (1, ImportStubs.get_file_type),
    "kernel32.dll!GetVersion": (0, ImportStubs.get_version),
    "kernel32.dll!GetVersionExA": (1, ImportStubs.get_version_ex),
    "kernel32.dll!IsProcessorFeaturePresent": (1, ImportStubs.is_processor_feature_present),
    "advapi32.dll!RegOpenKeyA": (3, ImportStubs.reg_open_key),
    "advapi32.dll!RegOpenKeyExA": (5, ImportStubs.reg_open_key_ex),
    "advapi32.dll!RegQueryValueExA": (6, ImportStubs.reg_query_value_ex),
    "advapi32.dll!RegCreateKeyExA": (9, ImportStubs.reg_create_key_ex),
    "advapi32.dll!RegSetValueExA": (6, ImportStubs.reg_set_value_ex),
    "advapi32.dll!RegCloseKey": (1, ImportStubs.reg_close_key),
    "kernel32.dll!SetLastError": (1, ImportStubs.set_last_error),
    "kernel32.dll!VirtualAlloc": (4, ImportStubs.virtual_alloc),
    "kernel32.dll!VirtualFree": (3, ImportStubs.virtual_free),
    "kernel32.dll!MultiByteToWideChar": (6, ImportStubs.mb_to_wc),
    "kernel32.dll!WideCharToMultiByte": (8, ImportStubs.wc_to_mb),
    "kernel32.dll!GetStdHandle": (1, ImportStubs.std_handle),
    "kernel32.dll!GetModuleFileNameA": (3, ImportStubs.module_file_name),
    "kernel32.dll!GetModuleHandleA": (1, ImportStubs.module_handle),
    "kernel32.dll!GetStartupInfoA": (1, ImportStubs.startup_info),
    "kernel32.dll!GetSystemInfo": (1, ImportStubs.system_info),
    "kernel32.dll!SetHandleCount": (1, ImportStubs.set_handle_count),
    "kernel32.dll!CreateEventA": (4, ImportStubs.create_sync_object),
    "kernel32.dll!CreateSemaphoreA": (4, ImportStubs.create_sync_object),
    "kernel32.dll!WaitForSingleObject": (2, ImportStubs.wait_for_single_object),
    "kernel32.dll!ReleaseMutex": (1, ImportStubs.release_mutex),
    "kernel32.dll!CreateMutexA": (3, ImportStubs.create_mutex),
    "ole32.dll!CoCreateInstance": (5, ImportStubs.co_create_instance),
    "d3d8.dll!Direct3DCreate8": (1, ImportStubs.direct3d_create),
    "dinput8.dll!DirectInput8Create": (5, ImportStubs.direct_input_create),
    "binkw32.dll!_BinkOpen@8": (2, ImportStubs.bink_open),
    "binkw32.dll!_BinkClose@4": (1, ImportStubs.bink_close),
    "binkw32.dll!_BinkWait@4": (1, ImportStubs.bink_wait),
    "binkw32.dll!_BinkService@4": (1, ImportStubs.bink_service),
    "binkw32.dll!_BinkDoFrame@4": (1, ImportStubs.bink_do_frame),
    "binkw32.dll!_BinkNextFrame@4": (1, ImportStubs.bink_next_frame),
    "binkw32.dll!_BinkGoto@12": (3, ImportStubs.bink_goto),
    "binkw32.dll!_BinkCopyToBuffer@28": (7, ImportStubs.bink_copy_to_buffer),
    "binkw32.dll!_BinkSetVolume@12": (3, ImportStubs.bink_set_volume),
    "binkw32.dll!_BinkSetSoundSystem@8": (2, ImportStubs.bink_set_sound_system),
    "binkw32.dll!_BinkOpenDirectSound@4": (1, ImportStubs.bink_open_direct_sound),
    "dsound.dll!#2": (2, ImportStubs.direct_sound_enumerate),     # DirectSoundEnumerateA
    "dsound.dll!#11": (3, ImportStubs.direct_sound_create),       # DirectSoundCreate8
}


def first_difference(a: list[tuple], b: list[tuple]) -> str | None:
    """Describe the first difference between two stub call logs, or None when equal."""
    if a == b:
        return None
    for k, (x, y) in enumerate(zip(a, b)):
        if x != y:
            return f"import call #{k}: original {_show(x)} vs reconstruction {_show(y)}"
    k = min(len(a), len(b))
    longer, who = (a, "original") if len(a) > len(b) else (b, "reconstruction")
    return f"import calls: only the {who} makes call #{k} {_show(longer[k])} ({len(a)} vs {len(b)} calls)"


def _show(entry: tuple) -> str:
    name, *args = entry
    return name + "(" + ", ".join(f"{v:#x}" if isinstance(v, int) else repr(v) for v in args) + ")"
