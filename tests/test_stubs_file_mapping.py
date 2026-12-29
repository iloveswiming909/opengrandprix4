"""CreateFileMappingA, MapViewOfFile and UnmapViewOfFile: the read-only whole-file mapping D3DX uses."""
import unittest

from gp4re.com import Unsupported
from gp4re.stubs import HEAP_BASE, STUBS, ImportStubs, _File


class FakeUc:
    def __init__(self):
        self.mem = {}

    def mem_read(self, a, n):
        return bytes(self.mem.get(a + i, 0) for i in range(n))

    def mem_write(self, a, data):
        self.mem.update({a + i: b for i, b in enumerate(data)})


class FileMappingTests(unittest.TestCase):
    def setUp(self):
        self.uc = FakeUc()
        self.s = ImportStubs(self.uc, lambda a, n: None, (0x7000, 0x8000))
        self.s.files[0x500] = _File(b"DDS image", sure=True)

    def map(self, h=0x500):
        return self.s.create_file_mapping(h, 0, 2, 0, 0, 0)[0]

    def test_registered(self):
        for name, n in (("CreateFileMappingA", 6), ("MapViewOfFile", 5), ("UnmapViewOfFile", 1)):
            self.assertEqual(STUBS["kernel32.dll!" + name][0], n)

    def test_view_holds_the_file_after_both_handles_are_closed(self):
        m = self.map()
        p, _ = self.s.map_view_of_file(m, 4, 0, 0, 0)
        self.assertGreaterEqual(p, HEAP_BASE)
        self.assertEqual(self.s.close_handle(m)[0], 1)
        self.assertEqual(self.s.close_handle(0x500)[0], 1)
        self.assertEqual(self.uc.mem_read(p, 9), b"DDS image")
        self.assertNotIn(p, self.s.blocks)
        self.assertEqual(self.s.unmap_view_of_file(p)[0], 1)
        self.assertNotEqual(self.uc.mem_read(p, 9), b"DDS image")
        self.assertEqual(self.s.unmap_view_of_file(p)[0], 0)

    def test_failures(self):
        self.s.files[0x504] = _File(b"", sure=True)
        self.assertEqual(self.map(0x504), 0)
        self.assertEqual(self.s.last_error, 1006)
        self.assertEqual(self.map(0x77777771), 0)
        self.assertEqual(self.s.map_view_of_file(0x1234, 4, 0, 0, 0)[0], 0)
        self.assertEqual(self.s.close_handle(0x1234)[0], 0)

    def test_unsure_files_fail_sometimes(self):
        self.s.files[0x508] = _File(b"x")
        got = {bool(self.map(0x508)) for _ in range(100)}
        self.assertEqual(got, {True, False})

    def test_other_uses_are_external(self):
        for args in ((0x500, 0, 4, 0, 0, 0), (0x500, 0, 2, 0, 0x1000, 0), (0x500, 0, 2, 0, 0, 0x100)):
            with self.assertRaises(Unsupported):
                self.s.create_file_mapping(*args)
        m = self.map()
        with self.assertRaises(Unsupported):
            self.s.map_view_of_file(m, 4, 0, 0x10000, 0)


if __name__ == "__main__":
    unittest.main()
