"""Models of the window, timer, joystick and process calls that GP4's start-up and shell code makes.

A mixin of `gp4re.stubs.ImportStubs` (see there for the rules every model follows: arguments logged, results
seeded per case, nothing represented that the oracle cannot compare). These calls draw from a random stream of
their own, so the other draws of a case do not depend on them.

What they leave out: no window procedure runs (CreateWindowExA, DispatchMessageA, DefWindowProcA, ShowWindow and
the like only log their arguments and return a value), and a timer never fires. What the calls are given, in which
order, and what the code does with each possible result is compared.

Four effects are opt-in, because they change what a run does (spec `env=`):
  messages   PeekMessageA and GetMessageA see a queue of zero to three messages instead of an empty one. Once it
             is empty, a Sleep brings a WM_ACTIVATE; dispatching that stores what the game's window procedure
             0x00509250 stores for it (g_dwWin_IsActive, g_dwWin_IsMinimized), so a loop that waits for the
             window to become active ends.
  mouse      IDirectInputDevice8A::GetDeviceData reports mouse events (axes, wheel, buttons) instead of any bytes.
  noqpc      Every other machine has no high-resolution performance counter.
  throw      RaiseException ends the run there, as a C++ exception that the function does not catch does.
             What both bodies did up to it is compared, and both must end the same way.
"""
from __future__ import annotations

import random
import struct

from unicorn import UcError

WM = (0x000F, 0x0100, 0x0101, 0x0102, 0x0113, 0x0200, 0x0201, 0x0407, 0xC0A1)   # the last one: a registered message
WM_ACTIVATE, WM_QUIT = 0x0006, 0x0012
IS_ACTIVE = 0x00B1C8C8           # g_dwWin_IsActive, then g_dwWin_IsMinimized
MMSYSERR_BADDEVICEID, MMSYSERR_NODRIVER, MMSYSERR_INVALPARAM = 2, 6, 11
JOYERR_UNPLUGGED, TIMERR_NOCANDO = 167, 97
LR_LOADFROMFILE, LR_CREATEDIBSECTION = 0x10, 0x2000


class RunEnds(Exception):
    """The modelled call never returns to its caller."""


def _ansi_case(code: int, upper: bool) -> int:
    """One code page 1252 character in the other case; a character without a counterpart there stays."""
    try:
        text = bytes((code,)).decode("cp1252")
        out = (text.upper() if upper else text.lower()).encode("cp1252")
    except UnicodeError:
        return code
    return out[0] if len(out) == 1 else code


class WindowStubs:
    env_pin = ""             # spec env=<pins>, +-separated

    def _win_reset(self) -> None:
        self.win_rng = r = random.Random((self.seed * 0x9E3779B1 ^ 0x71D0CA11) & 0xFFFFFFFFFFFF)
        self.win_origin = (r.randrange(0, 200), r.randrange(0, 150))
        self.win_error_mode = 0
        self.win_cursor = None
        self.messages = []
        if self._pinned("messages"):
            self.messages = [(r.randrange(1, 1 << 16), r.choice(WM), r.randrange(1 << 16), r.getrandbits(32),
                              r.getrandbits(31), r.randrange(1024), r.randrange(768)) for _ in range(r.randrange(4))]
            if self.messages and r.randrange(4) == 0:
                self.messages[-1] = (0, WM_QUIT) + self.messages[-1][2:]

    def _pinned(self, name: str) -> bool:
        return name in self.env_pin.split("+")

    def _pick(self, *values):
        return self.win_rng.choice(values)

    def _handle(self, *fail):
        """A new non-zero handle; one time in eight one of the failure values instead."""
        if fail and self.win_rng.randrange(8) == 0:
            return self.win_rng.choice(fail)
        return 0x00020000 | self.win_rng.randrange(1, 1 << 14) << 2

    def _text(self, p):
        """A string argument: its characters, or the number for 0 and resource identifiers."""
        return self._cstring(p) if p >> 16 else p

    def _bytes(self, p, n) -> bytes:
        from .stubs import Unsupported
        try:
            return bytes(self.uc.mem_read(p, n))
        except UcError:
            raise Unsupported(f"pointer {p:#010x} is not mapped")

    # ---------------------------------------------------------------- messages
    def peek_message(self, msg, hwnd, lo, hi, remove):
        logged = (self._norm(msg), hwnd, lo, hi, remove)
        if not self.messages:
            return 0, logged
        self._write(msg, struct.pack("<7I", *(self.messages.pop(0) if remove & 1 else self.messages[0])))
        return 1, logged

    def get_message(self, msg, hwnd, lo, hi):
        from .stubs import Unsupported
        if not self.messages:
            raise Unsupported("GetMessageA with an empty queue waits for ever")
        logged = (self._norm(msg), hwnd, lo, hi)
        if self.win_rng.randrange(8) == 0:
            return 0xFFFFFFFF, logged
        m = self.messages.pop(0)
        self._write(msg, struct.pack("<7I", *m))
        return int(m[1] != WM_QUIT), logged

    def translate_message(self, msg):
        return self._pick(0, 1), (self._norm(msg), self._bytes(msg, 28).hex())

    def dispatch_message(self, msg):
        raw = self._bytes(msg, 28)
        _window, kind, wparam = struct.unpack("<3I", raw[:12])
        if kind == WM_ACTIVATE and self._pinned("messages"):
            self._write(IS_ACTIVE, struct.pack("<2I", wparam & 0xFFFF, wparam >> 16))
        return self.win_rng.getrandbits(32), (self._norm(msg), raw.hex())

    def _after_sleep(self) -> None:
        if self._pinned("messages") and not self.messages:
            self.messages = [(0x1234, WM_ACTIVATE, self._pick(0, 1, 1, 2, 0x10001), 0, 0, 0, 0)]

    def def_window_proc(self, hwnd, msg, wparam, lparam):
        return self.win_rng.getrandbits(32), (hwnd, msg, wparam, lparam)

    def post_quit_message(self, code):
        return self.win_rng.getrandbits(32), (code,)           # void: eax is whatever it left

    def reply_message(self, result):
        return self._pick(0, 1), (result,)

    # ---------------------------------------------------------------- file times
    def get_file_time(self, handle, created, accessed, written):
        """Seeded times between 1970 and 2049; one call in eight fails and leaves the buffers alone."""
        logged = (handle, self._norm(created), self._norm(accessed), self._norm(written))
        if self.win_rng.randrange(8) == 0:
            self.last_error = 6                       # ERROR_INVALID_HANDLE
            return 0, logged
        for p in (created, accessed, written):
            if p:
                self._write(p, struct.pack("<Q", self.win_rng.randrange(0x019DB1DED53E8000, 0x01F8000000000000)))
        return 1, logged

    def file_time_to_dos_date_time(self, src, date, time):
        """The DOS date and time words of a FILETIME; years outside 1980 to 2107 have none."""
        from .stubs import _systemtime_fields
        raw = self._bytes(src, 8)
        year, month, _dow, day, hour, minute, second, _ms = _systemtime_fields(struct.unpack("<Q", raw)[0])
        logged = (self._norm(src), raw.hex(), self._norm(date), self._norm(time))
        if not 1980 <= year <= 2107:
            self.last_error = 87                      # ERROR_INVALID_PARAMETER
            return 0, logged
        self._write(date, struct.pack("<H", (year - 1980) << 9 | month << 5 | day))
        self._write(time, struct.pack("<H", hour << 11 | minute << 5 | second >> 1))
        return 1, logged

    # ---------------------------------------------------------------- windows
    def find_window(self, cls, title):
        return self._pick(0, self._handle()), (self._text(cls), self._text(title) if title else 0)

    def register_class_ex(self, p):
        v = struct.unpack("<12I", self._bytes(p, 48))
        return (0 if self.win_rng.randrange(8) == 0 else 0xC000 | self.win_rng.randrange(1, 0x3FFF)), (
            self._norm(p), *v[:9], self._text(v[9]), self._text(v[10]), v[11])

    def create_window_ex(self, ex, cls, title, style, x, y, w, h, parent, menu, inst, param):
        return self._handle(0), (ex, self._text(cls), self._text(title), style, x, y, w, h, parent, menu, inst, param)

    def adjust_window_rect_ex(self, p, style, menu, ex):
        left, top, right, bottom = self._ints(p, 4)
        logged = (self._norm(p), left, top, right, bottom, style, menu, ex)
        if self.win_rng.randrange(8) == 0:
            return 0, logged
        frame, caption = (4, 23) if style & 0x00C00000 else (0, 0)
        self._write(p, struct.pack("<4i", left - frame, top - frame - caption, right + frame, bottom + frame))
        return 1, logged

    def get_window_long(self, hwnd, index):
        return self.win_rng.getrandbits(32), (hwnd, index)

    def set_focus(self, hwnd):
        return self._handle(0), (hwnd,)

    def window_step(self, hwnd):
        return self._pick(0, 1), (hwnd,)

    def show_window(self, hwnd, show):
        return self._pick(0, 1), (hwnd, show)

    def begin_paint(self, hwnd, p):
        dc = self._handle(0)
        if dc:
            self._write(p, struct.pack("<2I4iII", dc, self._pick(0, 1), 0, 0, 640, 480, 0, 0) + self.win_rng.randbytes(32))
        return dc, (hwnd, self._norm(p))

    def end_paint(self, hwnd, p):
        return 1, (hwnd, self._norm(p), self._bytes(p, 32).hex())

    def get_cursor_pos(self, p):
        if self.win_cursor is None or self.win_rng.randrange(2):        # the mouse rests between two calls, or moves
            self.win_cursor = (self.win_rng.randrange(-20, 900), self.win_rng.randrange(-20, 700))
        self._write(p, struct.pack("<2i", *self.win_cursor))
        return 1, (self._norm(p),)

    def screen_to_client(self, hwnd, p):
        x, y = self._ints(p, 2)
        self._write(p, struct.pack("<2i", x - self.win_origin[0], y - self.win_origin[1]))
        return 1, (hwnd, self._norm(p), x, y)

    def pt_in_rect(self, p, x, y):
        left, top, right, bottom = self._ints(p, 4)
        sx, sy = struct.unpack("<2i", struct.pack("<2I", x, y))
        return int(left <= sx < right and top <= sy < bottom), (self._norm(p), left, top, right, bottom, x, y)

    def load_icon(self, inst, name):
        return self._handle(0), (inst, self._text(name))

    def release_dc(self, hwnd, dc):
        return self._pick(0, 1), (hwnd, dc)

    def stock_object(self, index):
        return 0x01900010 + index, (index,)

    def palette_use(self, dc):
        return self._pick(1, 2, 3), (dc,)

    def palette_entries(self, dc, start, n, p):
        if p and n <= 256:
            self._write(p, self.win_rng.randbytes(4 * n))
        return n if n <= 256 else 0, (dc, start, n, self._norm(p))

    def load_image(self, inst, name, kind, w, h, flags):
        """An 8-bit bitmap file as a DIB section. A file of another size or depth, and a missing one, occur too."""
        from .stubs import Unsupported
        if kind != 0 or flags != LR_LOADFROMFILE | LR_CREATEDIBSECTION or w or h:
            raise Unsupported(f"LoadImageA of kind {kind}, {w}x{h}, flags {flags:#x}")
        logged = (inst, self._text(name), kind, w, h, flags)
        side, bpp = self._pick((512, 8), (512, 8), (512, 8), (0, 0), (256, 8), (64, 24))
        if not side:
            return 0, logged
        bits = self._alloc_bytes(self.win_rng.randbytes(side * bpp // 8 * side))
        bitmap = self._handle()
        self.dibs[bitmap] = (bits, side, side, bpp)
        return bitmap, logged

    # ---------------------------------------------------------------- multimedia timer and joysticks
    def time_get_dev_caps(self, p, size):
        if self.win_rng.randrange(8) == 0:
            return TIMERR_NOCANDO, (self._norm(p), size)
        lo = self._pick(1, 1, 1, 5, 10)
        self._write(p, struct.pack("<2I", lo, self._pick(lo, 20, 1_000_000)))
        return 0, (self._norm(p), size)

    def time_period(self, ms):
        return self._pick(0, 0, 0, TIMERR_NOCANDO), (ms,)

    def time_set_event(self, delay, resolution, proc, user, event):
        return self._pick(0, 0x10, 0x21), (delay, resolution, proc, user, event)

    def time_kill_event(self, timer):
        return self._pick(0, 0, MMSYSERR_INVALPARAM, 1), (timer,)

    def joy_num_devs(self):
        return self._pick(0, 1, 2, 16, 16), ()

    def joy_get_pos_ex(self, joy, p):
        size, flags = struct.unpack("<2I", self._bytes(p, 8))
        code = self._pick(0, 0, JOYERR_UNPLUGGED, MMSYSERR_NODRIVER, MMSYSERR_INVALPARAM)
        if code == 0 and size == 52:
            r = self.win_rng
            self._write(p + 8, struct.pack("<11I", *(r.randrange(65536) for _ in range(6)), r.randrange(1 << 12),
                                           r.randrange(1, 13), r.choice((65535, 0, 9000, 18000)), 0, 0))
        return code, (joy, self._norm(p), size, flags)

    def joy_get_dev_caps(self, joy, p, size):
        code = self._pick(0, 0, 0, MMSYSERR_BADDEVICEID, MMSYSERR_NODRIVER)
        if code == 0:
            self._write(p, self.win_rng.randbytes(min(size, 404)))
        return code, (joy, self._norm(p), size)

    # ---------------------------------------------------------------- the system and the process
    def system_parameters_info(self, action, param, p, notify):
        """Reading one of the screen saver and power settings (0x10, 0x53, 0x54) stores a BOOL; setting one
        (0x11, 0x55, 0x56) only logs. The stored value overlaps the next setting's byte when the caller's
        fields are one byte apart, as Windows' does."""
        from .stubs import Unsupported
        logged = (action, param, self._norm(p), notify)
        if action in (0x10, 0x53, 0x54):
            self._write(p, struct.pack("<I", self._pick(0, 1)))
        elif action not in (0x11, 0x55, 0x56):
            raise Unsupported(f"SystemParametersInfoA action {action:#x}")
        return 1, logged

    def set_error_mode(self, mode):
        old, self.win_error_mode = self.win_error_mode, mode
        return old, (mode,)

    def set_file_attributes(self, path, attributes):
        return self._pick(0, 1, 1, 1), (self._cstring(path), attributes)

    def volume_information(self, root, name, n_name, p_serial, p_longest, p_flags, system, n_system):
        logged = (self._cstring(root) if root else 0, self._norm(name), n_name, self._norm(p_serial),
                  self._norm(p_longest), self._norm(p_flags), self._norm(system), n_system)
        if self.win_rng.randrange(4) == 0:
            return 0, logged
        for p, n, text in ((name, n_name, self._pick("", "SYSTEM", "GP4")), (system, n_system, self._pick("NTFS", "FAT32"))):
            if p and n > len(text):
                self._write(p, text.encode() + b"\0")
        for p, v in ((p_serial, self.win_rng.getrandbits(32)), (p_longest, 255), (p_flags, self._pick(0x0006, 0x00FF))):
            if p:
                self._write(p, struct.pack("<I", v))
        return 1, logged

    def _char_case(self, p, upper):
        if p >> 16 == 0:                             # one character in the low word
            return _ansi_case(p & 0xFF, upper), (p,)
        text = self._cstring(p)
        self._write(p, bytes(_ansi_case(c, upper) for c in text.encode("latin1")))
        return p, (self._norm(p), text)

    def char_upper(self, p):
        return self._char_case(p, True)

    def char_lower(self, p):
        return self._char_case(p, False)

    def co_initialize_ex(self, reserved, mode):
        return self._pick(0, 0, 1, 0x80010106), (reserved, mode)

    def co_uninitialize(self):
        return self.win_rng.getrandbits(32), ()                # void: eax is whatever it left

    def raise_exception(self, code, flags, n, args):
        from .stubs import Unsupported
        if not self._pinned("throw"):
            raise Unsupported("RaiseException without env=throw")
        values = tuple(self._norm(v) for v in struct.unpack(f"<{n}I", self._bytes(args, 4 * n))) if args and n < 16 else ()
        self.log.append(("RaiseException", code, flags, n) + values)
        raise RunEnds


W = WindowStubs
WINDOW_STUBS = {
    "kernel32.dll!FileTimeToDosDateTime": (3, W.file_time_to_dos_date_time),
    "kernel32.dll!GetFileTime": (4, W.get_file_time),
    "kernel32.dll!GetVolumeInformationA": (8, W.volume_information),
    "kernel32.dll!RaiseException": (4, W.raise_exception),
    "kernel32.dll!SetErrorMode": (1, W.set_error_mode),
    "kernel32.dll!SetFileAttributesA": (2, W.set_file_attributes),
    "user32.dll!AdjustWindowRectEx": (4, W.adjust_window_rect_ex),
    "user32.dll!BeginPaint": (2, W.begin_paint),
    "user32.dll!CharLowerA": (1, W.char_lower),
    "user32.dll!CharUpperA": (1, W.char_upper),
    "user32.dll!CreateWindowExA": (12, W.create_window_ex),
    "user32.dll!DefWindowProcA": (4, W.def_window_proc),
    "user32.dll!DispatchMessageA": (1, W.dispatch_message),
    "user32.dll!EndPaint": (2, W.end_paint),
    "user32.dll!FindWindowA": (2, W.find_window),
    "user32.dll!GetCursorPos": (1, W.get_cursor_pos),
    "user32.dll!GetMessageA": (4, W.get_message),
    "user32.dll!GetWindowLongA": (2, W.get_window_long),
    "user32.dll!LoadIconA": (2, W.load_icon),
    "user32.dll!LoadImageA": (6, W.load_image),
    "user32.dll!PeekMessageA": (5, W.peek_message),
    "user32.dll!PostQuitMessage": (1, W.post_quit_message),
    "user32.dll!PtInRect": (3, W.pt_in_rect),
    "user32.dll!RegisterClassExA": (1, W.register_class_ex),
    "user32.dll!ReleaseDC": (2, W.release_dc),
    "user32.dll!ReplyMessage": (1, W.reply_message),
    "user32.dll!ScreenToClient": (2, W.screen_to_client),
    "user32.dll!SetFocus": (1, W.set_focus),
    "user32.dll!SetForegroundWindow": (1, W.window_step),
    "user32.dll!ShowWindow": (2, W.show_window),
    "user32.dll!SystemParametersInfoA": (4, W.system_parameters_info),
    "user32.dll!TranslateMessage": (1, W.translate_message),
    "user32.dll!UpdateWindow": (1, W.window_step),
    "gdi32.dll!GetStockObject": (1, W.stock_object),
    "gdi32.dll!GetSystemPaletteEntries": (4, W.palette_entries),
    "gdi32.dll!GetSystemPaletteUse": (1, W.palette_use),
    "winmm.dll!joyGetDevCapsA": (3, W.joy_get_dev_caps),
    "winmm.dll!joyGetNumDevs": (0, W.joy_num_devs),
    "winmm.dll!joyGetPosEx": (2, W.joy_get_pos_ex),
    "winmm.dll!timeBeginPeriod": (1, W.time_period),
    "winmm.dll!timeEndPeriod": (1, W.time_period),
    "winmm.dll!timeGetDevCaps": (2, W.time_get_dev_caps),
    "winmm.dll!timeKillEvent": (1, W.time_kill_event),
    "winmm.dll!timeSetEvent": (5, W.time_set_event),
    "ole32.dll!CoInitializeEx": (2, W.co_initialize_ex),
    "ole32.dll!CoUninitialize": (0, W.co_uninitialize),
}
