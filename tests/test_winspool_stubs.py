"""winspool.drv models: seeded level-4 printer enumeration, printer handles and DEVMODEA output."""
import struct
import unittest

from gp4re.stubs import DEVMODEA_SIZE, PRINT_HANDLE_BASE, STUBS, ImportStubs


class FakeUc:
    def __init__(self):
        self.mem = bytearray(0x8000)

    def mem_read(self, a, n):
        return bytes(self.mem[a:a + n])

    def mem_write(self, a, data):
        self.mem[a:a + len(data)] = data


class WinspoolStubTests(unittest.TestCase):
    def setUp(self):
        self.uc = FakeUc()
        self.s = ImportStubs(self.uc, lambda a, n: None, (0x7000, 0x8000))
        self.set_seed(0)

    def set_seed(self, seed):
        self.s.seed = seed
        self.s.reset()
        while not self.s.printer_names or self.s.printer_open_fail[self.s.printer_names[0]]:
            seed += 1
            self.s.seed = seed
            self.s.reset()
        return seed

    def test_registered(self):
        self.assertEqual(STUBS["winspool.drv!EnumPrintersA"][0], 7)
        self.assertEqual(STUBS["winspool.drv!OpenPrinterA"][0], 3)
        self.assertEqual(STUBS["winspool.drv!DocumentPropertiesA"][0], 6)
        self.assertEqual(STUBS["winspool.drv!ClosePrinter"][0], 1)

    def test_size_query_reports_needed_bytes_without_a_returned_count(self):
        need = self.s._printer_info4_need()
        self.assertGreater(need, 0)
        self.uc.mem_write(0x504, b"\xcc" * 4)
        result, logged = self.s.enum_printers(2, 0, 4, 0, 0, 0x500, 0x504)
        self.assertEqual(result, 0)
        self.assertEqual(logged, (2, 0, 4, 0, 0, 0x500, 0x504))
        self.assertEqual(struct.unpack("<I", self.uc.mem_read(0x500, 4))[0], need)
        self.assertEqual(self.uc.mem_read(0x504, 4), b"\xcc" * 4)
        self.assertEqual(self.s.last_error, 122)

    def test_level4_enumeration_writes_records_and_inline_strings(self):
        need = self.s._printer_info4_need()
        result, _ = self.s.enum_printers(2, 0, 4, 0x1000, need, 0x500, 0x504)
        self.assertEqual(result, 1)
        self.assertEqual(struct.unpack("<II", self.uc.mem_read(0x500, 8)),
                         (need, len(self.s.printer_names)))
        pos = 0x1000 + 12 * len(self.s.printer_names)
        for i, name in enumerate(self.s.printer_names):
            p_name, p_server, attrs = struct.unpack("<III", self.uc.mem_read(0x1000 + 12 * i, 12))
            self.assertEqual(p_name, pos)
            self.assertEqual(p_server, 0)
            self.assertEqual(attrs, 2)
            raw = name.encode("latin1") + b"\0"
            self.assertEqual(self.uc.mem_read(pos, len(raw)), raw)
            pos += len(raw)
        self.assertEqual(pos, 0x1000 + need)

    def test_open_document_properties_and_close(self):
        name = self.s.printer_names[0]
        self.uc.mem_write(0x600, name.encode("latin1") + b"\0")
        result, logged = self.s.open_printer(0x600, 0x680, 0)
        self.assertEqual(result, 1)
        self.assertEqual(logged, (name, 0x680, 0))
        handle = struct.unpack("<I", self.uc.mem_read(0x680, 4))[0]
        self.assertEqual(handle, PRINT_HANDLE_BASE)
        self.assertIn(handle, self.s.open_printers)

        result, logged = self.s.document_properties(0x1234, handle, 0x600, 0, 0, 0)
        self.assertEqual(result, self.s.devmode_size)
        self.assertEqual(logged, (0x1234, handle, name, 0, 0, 0))

        result, _ = self.s.document_properties(0x1234, handle, 0x600, 0x2000, 0x2000, 2)
        self.assertEqual(result, 1)
        dm = self.uc.mem_read(0x2000, self.s.devmode_size)
        self.assertEqual(dm[:len(name)], name.encode("latin1"))
        self.assertEqual(dm[len(name)], 0)
        spec, driver, size, extra, fields = struct.unpack_from("<HHHHI", dm, 0x20)
        self.assertEqual((spec, driver, size, extra, fields),
                         (0x0401, 0, DEVMODEA_SIZE, self.s.devmode_size - DEVMODEA_SIZE, 0))

        self.assertEqual(self.s.close_printer(handle), (1, (handle,)))
        self.assertNotIn(handle, self.s.open_printers)
        self.assertEqual(self.s.close_printer(handle), (0, (handle,)))

    def test_unknown_printer_fails_open(self):
        self.uc.mem_write(0x600, b"No Such Printer\0")
        self.uc.mem_write(0x680, b"\xcc" * 4)
        result, logged = self.s.open_printer(0x600, 0x680, 0)
        self.assertEqual(result, 0)
        self.assertEqual(logged, ("No Such Printer", 0x680, 0))
        self.assertEqual(self.uc.mem_read(0x680, 4), bytes(4))
        self.assertEqual(self.s.last_error, 1801)

    def test_document_properties_rejects_a_closed_handle(self):
        result, _ = self.s.document_properties(0, PRINT_HANDLE_BASE + 0x400, 0, 0, 0, 0)
        self.assertEqual(result, 0xFFFFFFFF)
        self.assertEqual(self.s.last_error, 6)

    def test_seeded_printer_shapes_cover_the_game_branches(self):
        counts, default_open_fails = [], []
        base = (0x00507A20 * 7919) & 0xFFFFFFFF
        for i in range(32):
            self.s.seed = (base + i) & 0xFFFFFFFF
            self.s.reset()
            counts.append(len(self.s.printer_names))
            first = self.s.printer_names[0] if self.s.printer_names else None
            default_open_fails.append(bool(first and self.s.printer_open_fail[first]))
        self.assertIn(0, counts)                  # Printer_ReadDevMode's no-printer exit
        self.assertTrue(any(default_open_fails))  # OpenPrinter failure exit
        self.assertTrue(any(not x for x in default_open_fails))
        self.assertTrue(any(n > 8 for n in counts))  # the enumeration callee's eight-entry clamp


if __name__ == "__main__":
    unittest.main()
