"""Value sets on float fields and two's-complement hex in signed sets (laptop request 2026-12-07)."""
import random
import unittest

from gp4re.spec import SpecError, _type, parse


class ValueSetTests(unittest.TestCase):
    def test_float_value_sets(self):
        t = _type("f32{=0.5,1.0,-2.5}")
        self.assertEqual((t.kind, t.choices, t.exclusive), ("f32", (0.5, 1.0, -2.5), True))
        self.assertFalse(_type("f64{1e-3,2}").exclusive)
        with self.assertRaises(SpecError):
            _type("f32{=inf}")

    def test_signed_hex_is_twos_complement(self):
        self.assertEqual(_type("i32{=0xfffffff0,-1}").choices, (-16, -1))
        self.assertEqual(_type("i8{=0xff}").choices, (-1,))
        with self.assertRaises(SpecError):
            _type("i8{=0x100}")

    def test_float_sets_in_fills(self):
        parse("thiscall(ptr[0x40]:{0x10:f32{=0.25,4.0}, 0x14:i32{=0xffffffff}}, ptr[0x10]:f32{=1.5}) -> void")

    def test_exclusive_float_set_is_sampled_only(self):
        from gp4re.emu import CaseGen
        g = CaseGen.__new__(CaseGen)
        g.rng, g.constants = random.Random(1), []
        t = _type("f32{=0.25,4.0}")
        self.assertTrue(all(g.scalar(t) in (0.25, 4.0) for _ in range(200)))


if __name__ == "__main__":
    unittest.main()
