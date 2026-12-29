"""The font and off-screen bitmap models of gdi32 in gp4re/stubs.py."""
import struct
import unittest

from gp4re.com import Unsupported
from gp4re.stubs import HEAP_BASE, STUBS, ImportStubs


class FakeUc:
    def __init__(self):
        self.low, self.heap = bytearray(0x8000), bytearray(0x100000)

    def _at(self, a):
        return (self.heap, a - HEAP_BASE) if a >= HEAP_BASE else (self.low, a)

    def mem_read(self, a, n):
        m, o = self._at(a)
        return bytes(m[o:o + n])

    def mem_write(self, a, data):
        m, o = self._at(a)
        m[o:o + len(data)] = data


class GdiTests(unittest.TestCase):
    INFO, PP, TEXT, SIZE = 0x100, 0x200, 0x300, 0x400

    def stubs(self, seed):
        self.uc = FakeUc()
        s = ImportStubs(self.uc, lambda a, n: None, (0x7000, 0x8000))
        s.reset(seed)
        return s

    def bitmap(self, s, w=64, h=-32, bpp=32):
        self.uc.mem_write(self.INFO, struct.pack("<IiiHHIIiiII", 40, w, h, 1, bpp, 0, 0, 0, 0, 0, 0))
        b, _ = s.create_dib(1, self.INFO, 0, self.PP, 0, 0)
        return b, struct.unpack("<I", self.uc.mem_read(self.PP, 4))[0]

    def draw(self, seed, h=-32):
        s = self.stubs(seed)
        dc, _ = s.create_dc(0)
        b, bits = self.bitmap(s, h=h)
        s.fonts[0x77] = 16
        s.select_object(dc, b)
        s.select_object(dc, 0x77)
        self.uc.mem_write(self.TEXT, "A".encode("utf-16le"))
        s.text_extent_w(dc, self.TEXT, 1, self.SIZE)
        w, th = struct.unpack("<ii", self.uc.mem_read(self.SIZE, 8))
        s.ext_text_out_w(dc, 0, 0, 2, 0, self.TEXT, 1, 0)
        return self.uc.mem_read(bits, 64 * 32 * 4), w, th

    def test_argument_counts(self):
        for name, n in (("CreateScalableFontResourceA", 4), ("AddFontResourceA", 1), ("RemoveFontResourceA", 1),
                        ("CreateFontA", 14), ("CreateCompatibleDC", 1), ("CreateDIBSection", 6), ("SetTextAlign", 2),
                        ("SetMapMode", 2), ("GetTextExtentPoint32W", 4), ("ExtTextOutW", 8), ("DeleteObject", 1),
                        ("DeleteDC", 1)):
            self.assertEqual(STUBS["gdi32.dll!" + name][0], n, name)

    def test_text_is_drawn_inside_its_cell_and_the_same_in_both_runs(self):
        px, w, th = self.draw(5)
        self.assertEqual(self.draw(5)[0], px)
        self.assertNotEqual(self.draw(6)[0], px)
        lit = {(i // 4 % 64, i // 4 // 64) for i in range(0, len(px), 4) if any(px[i:i + 4])}
        self.assertTrue(lit)
        self.assertTrue(all(x < w and y < th for x, y in lit))
        up = self.draw(5, h=32)[0]                                   # bottom-up rows
        self.assertEqual([up[256 * r:256 * r + 256] for r in range(31, -1, -1)], [px[256 * r:256 * r + 256] for r in range(32)])

    def test_new_bitmap_is_zeroed_and_bad_headers_are_not_modelled(self):
        s = self.stubs(1)
        _b, bits = self.bitmap(s)
        self.assertEqual(self.uc.mem_read(bits, 64 * 32 * 4), bytes(64 * 32 * 4))
        with self.assertRaises(Unsupported):
            self.bitmap(s, bpp=8)

    def test_create_font_sometimes_fails_and_shifts_no_other_draw(self):
        self.uc = None
        seen = set()
        for seed in range(60):
            s = self.stubs(seed)
            before = s.rng.getstate()
            h, _ = s.create_font((-24) & 0xFFFFFFFF, *([0] * 12), 0)
            self.assertEqual(s.rng.getstate(), before)
            seen.add(h != 0)
            if h:
                self.assertEqual(s.fonts[h], 24)
        self.assertEqual(seen, {True, False})


if __name__ == "__main__":
    unittest.main()
