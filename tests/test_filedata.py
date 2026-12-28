"""files={...}: contents for the fake file system (item 58)."""
import random
import struct
import unittest

from gp4re import filedata as F
from gp4re.spec import SpecError, parse
from gp4re.stubs import INVALID_HANDLE, OPEN_EXISTING, CREATE_ALWAYS, ImportStubs


class FakeUc:
    def __init__(self):
        self.mem = bytearray(0x8000)

    def mem_read(self, a, n):
        return bytes(self.mem[a:a + n])

    def mem_write(self, a, data):
        self.mem[a:a + len(data)] = data


def rules(text):
    return F.FileRules(parse(f"cdecl() -> void; files={text}").files)


class Content(unittest.TestCase):
    def test_buf_uses_the_field_grammar(self):
        r = rules("{*.bin: buf[0x10]:{0x0:u32{=7}, 0x4*3/4:u32[1..3]}}")
        v = struct.unpack("<4I", r.render(0, "a.bin", 5))
        self.assertEqual(v[0], 7)
        self.assertTrue(all(1 <= x <= 3 for x in v[1:]))

    def test_text_tokens(self):
        for seed in range(20):
            out = rules("{*.ssc: text[2..4]{BEGIN|#|a~b}}").render(0, "x.ssc", seed).decode()
            n = len(out.replace("a b", "ab").split())
            self.assertTrue(2 <= n <= 4, out)

    def test_same_name_same_image(self):
        r = rules("{*.t: buf[0x40]:{*bytes, 0:u8}}")
        self.assertEqual(r.render(0, "a.t", 1), r.render(0, "A.T", 1))
        self.assertNotEqual(r.render(0, "a.t", 1), r.render(0, "b.t", 1))
        self.assertNotEqual(r.render(0, "a.t", 1), r.render(0, "a.t", 2))

    def test_first_match_and_sure(self):
        r = rules("{car*.tga!: empty, *.tga: empty}")
        self.assertEqual(r.match("gfx\\Car1.TGA"), (0, True))
        self.assertEqual(r.match("gfx/x.tga"), (1, False))
        self.assertIsNone(r.match("x.bin"))

    def test_errors(self):
        for bad in ("{*.x}", "{*.x: buf[4]:{0:ptr[4]:zero}}", "{*.x: nosuchfile}", "{*.x: text[3..1]{a}}", "*.x: empty",
                    "{*.x: text[1..2]{a||b}}"):
            with self.assertRaises((SpecError, ValueError), msg=bad):
                rules(bad)

    def test_json_image(self):
        d = {"parts": [{"text": "HD"}, {"u16": [2, 4], "as": "n"}, {"u32": {"at": "body", "add": 1}}, {"pad": 8},
                       {"mark": "body"}, {"repeat": "n", "parts": [{"u8": {"of": ["0x4d", 5]}}, {"zero": 1}]},
                       {"f32": 1.5}]}
        for seed in range(20):
            b = F.render_json(d, random.Random(seed))
            n, at = struct.unpack_from("<HI", b, 2)
            self.assertEqual((b[:2], at), (b"HD", 9))
            self.assertEqual(len(b), 8 + 2 * n + 4)
            self.assertLessEqual(set(b[8:8 + 2 * n:2]), {0x4D, 5})
            self.assertEqual(struct.unpack_from("<f", b, len(b) - 4)[0], 1.5)
        with self.assertRaises(ValueError):
            F.render_json({"parts": [{"u32": {"at": "x"}}]}, random.Random(0))
        with self.assertRaises(ValueError):
            F.render_json({"parts": [{"u8": 1, "text": "a"}]}, random.Random(0))

    def test_script_parts(self):
        d = {"parts": [{"text": "v "}, {"dec": 2}, {"repeat": 3, "as": "i", "parts": [
            {"text": "\n"}, {"real": 0.5}, {"text": " ;"}, {"cstr": "0x100", "stride": 16, "index": "i"}]}]}
        self.assertEqual(F.render_json(d, random.Random(0), lambda a: f"k{a:x}"),
                         b"v 2\n0.5000 ;k100\n0.5000 ;k110\n0.5000 ;k120")

    def test_tga(self):
        b = F.render_json({"parts": [{"image": "tga", "w": 4, "h": 2, "bpp": 32}]}, random.Random(1))
        self.assertEqual((len(b), b[2], struct.unpack_from("<HH", b, 12), b[16]), (18 + 32, 2, (4, 2), 32))


class Stubs(unittest.TestCase):
    def setUp(self):
        self.uc = FakeUc()
        self.s = ImportStubs(self.uc, lambda a, n: None, (0x7000, 0x8000))
        self.s.reset()
        self.uc.mem_write(0x100, b"d\\a.bin\0")

    def open(self, creation=OPEN_EXISTING):
        return self.s.create_file(0x100, 0, 0, 0, creation, 0, 0)[0]

    def test_sure_opens_and_reads(self):
        self.s.file_rules = rules("{*.bin!: buf[8]:{0:u32{=1}, 4:u32{=2}}}")
        for _ in range(60):
            h = self.open()
            self.assertNotEqual(h, INVALID_HANDLE)
            self.assertEqual(self.s.read_file(h, 0x200, 0x20, 0x300, 0)[0], 1)
            self.assertEqual(struct.unpack("<II", self.uc.mem_read(0x200, 8)), (1, 2))
            self.assertEqual(self.uc.mem_read(0x300, 4), b"\x08\0\0\0")
            self.assertEqual(self.s.get_file_size(h, 0)[0], 8)

    def test_unsure_still_fails_sometimes(self):
        self.s.file_rules = rules("{*.bin: buf[8]:{0:u32{=1}}}")
        got = [self.open() for _ in range(100)]
        self.assertTrue(0 < got.count(INVALID_HANDLE) < 100)

    def test_find_reports_the_size(self):
        self.s.file_rules = rules("{*.bin!: buf[8]:{0:u32{=1}}}")
        h, _ = self.s.find_first_file(0x100, 0x400)
        self.assertNotEqual(h, INVALID_HANDLE)
        self.assertEqual(struct.unpack("<I", self.uc.mem_read(0x400 + 32, 4))[0], 8)
        self.assertEqual(self.uc.mem_read(0x400 + 44, 6), b"a.bin\0")
        self.assertEqual(self.s.find_next_file(h, 0x400)[0], 0)

    def test_created_files_start_empty(self):
        self.s.file_rules = rules("{*.bin!: buf[8]:{0:u32{=1}}}")
        got = [h for h in (self.open(CREATE_ALWAYS) for _ in range(20)) if h != INVALID_HANDLE]
        self.assertTrue(got and all(self.s.get_file_size(h, 0)[0] == 0 for h in got))


if __name__ == "__main__":
    unittest.main()
