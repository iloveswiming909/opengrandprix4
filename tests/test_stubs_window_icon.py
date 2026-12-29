"""lstrcpyA/lstrcatA, window rectangles, and the icon bitmaps of 0x0050a360 in gp4re/stubs.py."""
import struct
import unittest

from gp4re.com import Unsupported
from gp4re.stubs import STUBS, ImportStubs


class FakeUc:
    def __init__(self):
        self.mem = bytearray(0x10000)

    def mem_read(self, a, n):
        return bytes(self.mem[a:a + n])

    def mem_write(self, a, data):
        self.mem[a:a + len(data)] = data


class WindowIconTests(unittest.TestCase):
    def stubs(self, seed=1):
        self.uc = FakeUc()
        s = ImportStubs(self.uc, lambda a, n: None, (0xF000, 0x10000))
        s.reset(seed)
        return s

    def ints(self, a, n):
        return struct.unpack(f"<{n}i", self.uc.mem_read(a, 4 * n))

    def test_argument_counts(self):
        for name, n in (("kernel32.dll!lstrcpyA", 2), ("kernel32.dll!lstrcatA", 2), ("user32.dll!GetWindowRect", 2),
                        ("user32.dll!MoveWindow", 6), ("user32.dll!SetRect", 5), ("user32.dll!GetClassLongA", 2),
                        ("user32.dll!GetDC", 1), ("user32.dll!GetIconInfo", 2), ("gdi32.dll!GetObjectA", 3),
                        ("gdi32.dll!GetDIBits", 7)):
            self.assertEqual(STUBS[name][0], n, name)

    def test_strings(self):
        s = self.stubs()
        self.uc.mem_write(0x100, b"HAL\0")
        self.uc.mem_write(0x200, b"\xcc" * 16)
        self.assertEqual(s.lstrcpy(0x200, 0x100)[0], 0x200)
        self.assertEqual(self.uc.mem_read(0x200, 5), b"HAL\0\xcc")
        self.assertEqual(s.lstrcat(0x200, 0x100)[0], 0x200)
        self.assertEqual(self.uc.mem_read(0x200, 8), b"HALHAL\0\xcc")
        self.assertEqual(s.lstrcpy(0, 0x100)[0], 0)
        self.assertEqual(s.lstrcat(0x200, 0)[0], 0)
        self.assertEqual(self.uc.mem_read(0x200, 8), b"HALHAL\0\xcc")

    def test_rectangles(self):
        s = self.stubs()
        self.assertEqual(s.set_rect(0x100, 1, 2, 3, 0xFFFFFFFF)[0], 1)
        self.assertEqual(self.ints(0x100, 4), (1, 2, 3, -1))
        self.assertEqual(s.get_window_rect(1, 0x100)[0], 1)
        x0, y0, x1, y1 = self.ints(0x100, 4)
        self.assertTrue(0 <= x0 < x1 and 0 <= y0 < y1)
        self.assertEqual(s.get_window_rect(1, 0)[0], 0)

    def icon(self, seed):
        s = self.stubs(seed)
        return (s, *self.ints(0x100, 5)) if s.get_icon_info(0x10003, 0x100)[0] else None

    def test_icons(self):
        kinds = set()
        for seed in range(60):
            got = self.icon(seed)
            if not got:
                kinds.add("fail")
                continue
            s, is_icon, x, y, mask, colour = got
            self.assertEqual(is_icon, 0)
            if not s.get_object(mask, 24, 0x200)[0]:
                continue
            _t, w, h, stride = self.ints(0x200, 4)
            self.assertEqual(h, w if colour else 2 * w)
            self.assertEqual(stride, w // 8)
            self.assertTrue(0 <= x < w and 0 <= y < w)
            self.uc.mem_write(0x300, struct.pack("<3IHH6I", 44, w, h, 1, 32, 0, 0, 0, 0, 0, 0))
            self.uc.mem_write(0x1000, b"\xcc" * (w * h * 4 + 4))
            self.assertEqual(s.get_di_bits(1, mask, 0, h, 0x1000, 0x300, 0)[0], h)
            px = struct.unpack(f"<{w * h}I", self.uc.mem_read(0x1000, w * h * 4))
            self.assertEqual(set(px), {0, 0xFFFFFF})
            self.assertEqual(self.uc.mem_read(0x1000 + w * h * 4, 4), b"\xcc" * 4)
            if colour:
                self.assertEqual(s.get_di_bits(1, colour, 0, w, 0x1000, 0x300, 0)[0], w)
            kinds.add("colour" if colour else "mono")
        self.assertEqual(kinds, {"fail", "colour", "mono"})

    def test_same_seed_same_icon(self):
        self.assertEqual([(self.icon(n) or (0,))[1:] for n in range(9)], [(self.icon(n) or (0,))[1:] for n in range(9)])

    def test_refusals(self):
        s = self.stubs()
        with self.assertRaises(Unsupported):
            s.get_object(0x1234, 24, 0x200)
        self.uc.mem_write(0x300, struct.pack("<3IHH6I", 44, 32, 32, 1, 32, 0, 0, 0, 0, 0, 0))
        with self.assertRaises(Unsupported):
            s.get_di_bits(1, 0x1234, 0, 32, 0x1000, 0x300, 0)


if __name__ == "__main__":
    unittest.main()
