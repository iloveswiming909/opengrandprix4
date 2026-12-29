"""Printer pages, pens and fonts of gdi32, and the event, semaphore and mutex calls, in gp4re/stubs.py."""
import struct
import unittest

from gp4re.com import Unsupported
from gp4re.stubs import STUBS, ImportStubs


class FakeUc:
    def __init__(self):
        self.mem = bytearray(0x8000)

    def mem_read(self, a, n):
        return bytes(self.mem[a:a + n])

    def mem_write(self, a, data):
        self.mem[a:a + len(data)] = data


class PrintingTests(unittest.TestCase):
    def stubs(self, seed=1):
        self.uc = FakeUc()
        s = ImportStubs(self.uc, lambda a, n: None, (0x7000, 0x8000))
        s.reset(seed)
        s.seed = seed
        return s

    def test_argument_counts(self):
        for name, n in (("gdi32.dll!CreateDCA", 4), ("gdi32.dll!StartDocA", 2), ("gdi32.dll!StartPage", 1),
                        ("gdi32.dll!EndPage", 1), ("gdi32.dll!EndDoc", 1), ("gdi32.dll!TextOutA", 5),
                        ("gdi32.dll!MoveToEx", 4), ("gdi32.dll!LineTo", 3), ("gdi32.dll!CreatePen", 3),
                        ("gdi32.dll!CreateFontIndirectA", 1), ("gdi32.dll!GetDeviceCaps", 2),
                        ("gdi32.dll!GetTextMetricsA", 2), ("gdi32.dll!CreateRectRgn", 4), ("gdi32.dll!SelectClipRgn", 2),
                        ("kernel32.dll!CreateEventA", 4), ("kernel32.dll!CreateSemaphoreA", 4),
                        ("kernel32.dll!WaitForSingleObject", 2), ("kernel32.dll!ReleaseMutex", 1)):
            self.assertEqual(STUBS[name][0], n, name)

    def test_strings_are_compared_by_content(self):
        s = self.stubs()
        self.uc.mem_write(0x100, b"Lap 1\0")
        self.assertEqual(s.text_out(5, 1, 2, 0x100, 5), (1, (5, 1, 2, 5, "Lap 1")))
        self.uc.mem_write(0x200, struct.pack("<3I", 20, 0x100, 0))
        self.assertEqual(s.start_doc(5, 0x200)[1], (5, 20, "Lap 1", 0))

    def test_failures_happen(self):
        dc, job, page = set(), set(), set()
        for seed in range(80):
            s = self.stubs(seed)
            self.uc.mem_write(0x200, struct.pack("<3I", 20, 0, 0))
            dc.add(s.create_printer_dc(0, 0, 0, 0)[0] != 0)
            job.add(s.start_doc(5, 0x200)[0] == 0xFFFFFFFF)
            page.add(s.print_step(5)[0])
        self.assertEqual((dc, job, page), ({True, False}, {True, False}, {1, 0xFFFFFFFF}))

    def test_device_caps(self):
        s = self.stubs(3)
        self.assertEqual(s.get_device_caps(5, 8), s.get_device_caps(5, 8))
        self.assertEqual({self.stubs(n).get_device_caps(5, 8)[0] for n in range(60)}, {640, 1024, 2400, 4960})
        with self.assertRaises(Unsupported):
            s.get_device_caps(5, 2)

    def test_font_and_metrics(self):
        s = self.stubs()
        self.uc.mem_write(0x100, struct.pack("<5i8B", -48, 0, 0, 0, 400, 0, 0, 0, 0, 7, 0, 0, 2) + b"Arial\0")
        h, logged = s.create_font_indirect(0x100)
        self.assertEqual(logged[1], "Arial")
        s.select_object(5, h)
        self.uc.mem_write(0x300, b"\xcc" * 64)
        s.get_text_metrics(5, 0x300)
        self.assertEqual(struct.unpack("<i", self.uc.mem_read(0x300, 4))[0], 48)
        self.assertGreater(struct.unpack("<i", self.uc.mem_read(0x314, 4))[0], 0)
        self.assertEqual(self.uc.mem_read(0x300 + 56, 8), b"\xcc" * 8)      # sizeof(TEXTMETRICA)

    def test_waits(self):
        s = self.stubs()
        h = s.create_sync_object(0, 0, 0, 0)[0]
        self.assertNotEqual(h, s.create_sync_object(0, 1, 1, 0)[0])
        self.assertEqual({s.wait_for_single_object(h, 0xFFFFFFFF)[0] for _ in range(20)}, {0})
        self.assertEqual({s.wait_for_single_object(h, 10)[0] for _ in range(40)}, {0, 0x102})
        self.assertEqual(s.wait_for_single_object(0, 10)[0], 0xFFFFFFFF)
        self.assertEqual((s.release_mutex(h)[0], s.release_mutex(0)[0]), (1, 0))

    def test_old_position_is_refused(self):
        with self.assertRaises(Unsupported):
            self.stubs().move_to(5, 1, 2, 0x100)


if __name__ == "__main__":
    unittest.main()
