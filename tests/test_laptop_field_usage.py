"""Regression tests for the laptop field-use scanner's raw pointer arithmetic scaling."""
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import laptop_field_usage as fu  # noqa: E402


class RawPointerScalingTests(unittest.TestCase):
    def rows(self, text):
        return [row for _pos, row in fu.raw_use_rows(text, 0x1000, "x.cpp", "", "R1",
                                                     {"car": "test", "words": "test", "rec": "test"})]

    def test_const_byte_pointer_arithmetic_is_byte_scaled(self):
        rows = self.rows("""
void f() {
    const uint8_t *car = 0;
    uint8_t a = car[0x40];
    uint8_t b = *reinterpret_cast<const uint8_t*>(car + 0x20);
    uint32_t c = *reinterpret_cast<const uint32_t*>(car + 0x1c);
}
""")
        self.assertIn(("0x40", "const uint8_t"), [(r[4], r[5]) for r in rows])
        self.assertIn(("0x20", "uint8_t"), [(r[4], r[5]) for r in rows])
        self.assertIn(("0x1c", "uint32_t"), [(r[4], r[5]) for r in rows])

    def test_word_pointer_arithmetic_still_scales_by_the_pointee(self):
        rows = self.rows("""
void f() {
    uint32_t *words = 0;
    uint32_t x = words[3];
    const uint16_t *rec = 0;
    uint16_t y = rec[4];
}
""")
        got = [(r[4], r[5]) for r in rows]
        self.assertIn(("0xc", "uint32_t"), got)
        self.assertIn(("0x8", "const uint16_t"), got)

    def test_type_size_ignores_const(self):
        self.assertEqual(fu.type_size("const uint8_t"), 1)
        self.assertEqual(fu.type_size("const uint16_t"), 2)
        self.assertEqual(fu.type_size("uint32_t"), 4)
        self.assertEqual(fu.element_access(0x10, "const uint8_t[4]", 2), (0x12, "const uint8_t"))


if __name__ == "__main__":
    unittest.main()
