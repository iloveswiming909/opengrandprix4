"""tools/check_types.py: header sets (--source) and which header addresses are methods."""
import sys
import tempfile
import unittest
from pathlib import Path

from gp4re.paths import REPO

sys.path.insert(0, str(REPO / "tools"))
import check_types  # noqa: E402

HEADER = """// Demo: shared type.
//   constructor          0x005bd350 accepted: runs the base constructor 0x005ce0c0, stores the vtable 0x005fa138
//   destructor           0x005bd470 (todo; only caller 0x005b2b70)
//   GetFont              0x005b9740 todo (thiscall)
// The static instance at 0x00b2ec28; static instance 0x00b2ec28.
// VTABLE: GP4 0x005fa6b0 (31 slots). Accepted slot functions: 0 0x005ce180, 1/3/8/9/10 0x005cad90,
//   6-8 0x004cb890, 0x004cb8a0,
//   0x004cb8b0; 12 0x005cecc0
// operator new 0x00446a40, size 0x5e0
struct Demo {
    const void* vtable;  // 0x000 confirmed: 0x005a7ab0 (w), 0x005cecc0 (r, aligned copy) | stored by 0x005a77a0 elsewhere
    float scale;         // 0x004 provisional | 0x005cc3e1 (accepted 0x005cc3c0: fld ...); GetFont 0x005b9826 (fstp)
};
"""


class Methods(unittest.TestCase):
    def test_only_marked_addresses(self):
        got = check_types.header_functions(HEADER)
        want = {0x005BD350, 0x005BD470, 0x005B9740,                 # state word after the address
                0x005CE180, 0x005CAD90, 0x004CB890, 0x004CB8A0, 0x004CB8B0, 0x005CECC0,   # slot lists
                0x005A7AB0}                                         # field evidence `(w)`
        self.assertEqual(got, want)

    def test_excluded(self):
        got = check_types.header_functions(HEADER)
        for a in (0x005CE0C0,          # base constructor named in prose
                  0x005FA138, 0x005FA6B0,   # vtables
                  0x00B2EC28,          # static instance
                  0x005B2B70,          # a caller
                  0x00446A40,          # operator new
                  0x005A77A0,          # a function the comment only mentions
                  0x005CC3E1, 0x005B9826, 0x005CC3C0):   # instructions, and the function after `accepted 0x...`
            self.assertNotIn(a, got, hex(a))


class Sources(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        root = Path(self.tmp.name)
        self.src = {"adopted": root / "types", "proposed": root / "types" / "proposed"}
        self.src["proposed"].mkdir(parents=True)
        for d, names in ((self.src["adopted"], ("A.h", "B.h")), (self.src["proposed"], ("A.h", "C.h"))):
            for n in names:
                (d / n).write_text("struct X {};\n", encoding="utf-8")

    def tearDown(self):
        self.tmp.cleanup()

    def names(self, source, headers=()):
        return [(s, p.name) for s, p in check_types.header_paths(source, list(headers), self.src)]

    def test_both_is_default_and_tags_each(self):
        self.assertEqual(self.names("both"),
                         [("adopted", "A.h"), ("adopted", "B.h"), ("proposed", "A.h"), ("proposed", "C.h")])

    def test_single_sets(self):
        self.assertEqual(self.names("adopted"), [("adopted", "A.h"), ("adopted", "B.h")])
        self.assertEqual(self.names("proposed"), [("proposed", "A.h"), ("proposed", "C.h")])

    def test_named_headers_found_where_they_exist(self):
        self.assertEqual(self.names("both", ["A", "C.h"]), [("adopted", "A.h"), ("proposed", "A.h"), ("proposed", "C.h")])

    def test_set_directories(self):
        self.assertEqual(check_types.SOURCES["adopted"], REPO / "include" / "gp4" / "types")
        self.assertEqual(check_types.SOURCES["proposed"], REPO / "include" / "gp4" / "types" / "proposed")


if __name__ == "__main__":
    unittest.main()
