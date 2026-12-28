"""GetFullPathNameA and GetPrivateProfileStringA models (item 57)."""
import struct
import unittest

from gp4re.com import Unsupported
from gp4re.stubs import STUBS, ImportStubs, _full_path


class FakeUc:
    def __init__(self):
        self.mem = bytearray(0x8000)

    def mem_read(self, a, n):
        return bytes(self.mem[a:a + n])

    def mem_write(self, a, data):
        self.mem[a:a + len(data)] = data


class PathIniTests(unittest.TestCase):
    def setUp(self):
        self.uc = FakeUc()
        self.s = ImportStubs(self.uc, lambda a, n: None, (0x7000, 0x8000))
        self.s.cwd = "C:\\Games\\GP4"

    def put(self, a, text):
        self.uc.mem_write(a, text.encode("latin1") + b"\0")
        return a

    def test_registered(self):
        self.assertEqual(STUBS["kernel32.dll!GetFullPathNameA"][0], 4)
        self.assertEqual(STUBS["kernel32.dll!GetPrivateProfileStringA"][0], 6)

    def test_path_arithmetic(self):
        cwd = "C:\\Games\\GP4"
        for name, want in (("fonts\\", "C:\\Games\\GP4\\fonts\\"), ("a/b.tga", "C:\\Games\\GP4\\a\\b.tga"),
                           ("..\\x", "C:\\Games\\x"), ("..\\..\\..\\x", "C:\\x"), ("\\x\\.\\y", "C:\\x\\y"),
                           ("D:\\a\\\\b", "D:\\a\\b"), ("D:a", "D:\\a"), ("c:a", "c:\\Games\\GP4\\a"), ("D:.", "D:\\"),
                           (".", "C:\\Games\\GP4"), ("\\", "C:\\"), ("a. ", "C:\\Games\\GP4\\a")):
            self.assertEqual(_full_path(name, cwd), want, name)
        self.assertEqual(_full_path("fonts", "C:\\"), "C:\\fonts")
        self.assertIsNone(_full_path("", cwd))
        for name in ("\\\\server\\share", "nul", "a\\COM1.txt"):
            with self.assertRaises(Unsupported):
                _full_path(name, cwd)

    def test_result_buffer_and_file_part(self):
        n, _ = self.s.full_path_name(self.put(0x100, "a\\b.tga"), 0x104, 0x1000, 0x200)
        self.assertEqual(self.uc.mem_read(0x1000, n + 1), b"C:\\Games\\GP4\\a\\b.tga\0")
        self.assertEqual(struct.unpack("<I", self.uc.mem_read(0x200, 4))[0], 0x1000 + n - len("b.tga"))
        self.s.full_path_name(self.put(0x100, "fonts\\"), 0x104, 0x1000, 0x200)
        self.assertEqual(self.uc.mem_read(0x200, 4), bytes(4))

    def test_short_buffer_reports_the_size_and_writes_nothing(self):
        self.uc.mem_write(0x1000, b"\xcc" * 32)
        need, _ = self.s.full_path_name(self.put(0x100, "x"), 14, 0x1000, 0)
        self.assertEqual(need, len("C:\\Games\\GP4\\x") + 1)
        self.assertEqual(self.uc.mem_read(0x1000, 32), b"\xcc" * 32)
        self.assertEqual(self.s.full_path_name(0x100, need, 0x1000, 0)[0], need - 1)

    def ini(self, key, n=0x100, seed=0, file="C:\\GP4\\cards.txt", default="error"):
        self.s.seed = seed
        r, log = self.s.private_profile_string(self.put(0x100, "general"), self.put(0x140, key),
                                               self.put(0x180, default), 0x1000, n, self.put(0x1C0, file))
        return r, self.uc.mem_read(0x1000, 0x40).split(b"\0")[0].decode(), log

    def test_ini_value_is_stable_and_ignores_case(self):
        for seed in range(20):
            self.assertEqual(self.ini("reflections", seed=seed)[:2],
                             self.ini("Reflections", seed=seed, file="c:/gp4/CARDS.TXT")[:2])

    def test_ini_draws_reach_every_kind_of_value(self):
        seen = {self.ini("tnl", seed=k)[1] for k in range(400)}
        self.assertTrue({"error", "", "on", "off", "0", "1", "2"} <= seen, seen)

    def test_ini_default_and_truncation(self):
        seed = next(k for k in range(100) if self.s_value(k) is None)
        self.assertEqual(self.ini("tnl", seed=seed, default="error  ")[:2], (5, "error"))
        self.assertEqual(self.ini("tnl", n=4, seed=seed)[:2], (3, "err"))

    def s_value(self, seed):
        self.s.seed = seed
        return self.s._ini_value("C:\\GP4\\cards.txt", "general", "tnl")

    def test_ini_does_not_move_other_draws(self):
        self.s.reset(7)
        a = self.s.rng.getstate()
        self.ini("tnl", seed=7)
        self.assertEqual(self.s.rng.getstate(), a)

    def test_enumeration_is_unsupported(self):
        with self.assertRaises(Unsupported):
            self.s.private_profile_string(0, 0, 0, 0x1000, 16, self.put(0x1C0, "x.ini"))


if __name__ == "__main__":
    unittest.main()
