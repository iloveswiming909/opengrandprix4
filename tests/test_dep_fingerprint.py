"""Per-function dependency fingerprint for incremental regress (phase 0, C7)."""
import json
import sqlite3
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))

from gp4re import db as dbm, verify  # noqa: E402

ADDR = 0x00401000


class DepFingerprintTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        r = self.root = Path(self.tmp.name)
        for d in ("gp4re", "include/gp4", "specs/layouts", "src/gp4/runtime", "src/gp4/c/0040", "config"):
            (r / d).mkdir(parents=True)
        (r / "gp4re/emu.py").write_text("gate")
        (r / "gp4re/cli.py").write_text("cli")
        (r / "include/gp4/gp4.h").write_text("#include <gp4/inner.h>\n")
        (r / "include/gp4/inner.h").write_text("inner")
        (r / "include/gp4/x87.h").write_text("x87")
        (r / "specs/layouts/rec_00401000.json").write_text('{"fields": [], "layout": "sub_00402000"}')
        (r / "specs/layouts/sub_00402000.json").write_text('{"fields": [1]}')
        (r / "specs/layouts/other_00403000.json").write_text('{}')
        (r / "specs/flag_exempt.json").write_text(json.dumps({"0x00401000": {"flags": ["pf"]}, "0x00409999": {}}))
        self.src = r / "src/gp4/c/0040/00401000.cpp"
        self.src.write_text('#include <gp4/gp4.h>\nGP4_IMPL(0x00401000, F, "cdecl(ptr[8]:layout=rec_00401000) -> void")\n')
        self.con = sqlite3.connect(":memory:")
        self.con.row_factory = sqlite3.Row
        self.con.executescript(dbm.SCHEMA)
        self.con.execute("INSERT INTO functions(addr, end_addr, size) VALUES(?,?,?)", (ADDR, ADDR + 16, 16))

    def tearDown(self):
        self.tmp.cleanup()

    def fp(self):
        return verify.dep_fingerprint(self.con, ADDR, self.src, self.root)

    def changes(self, path, text):
        before = self.fp()
        (self.root / path).write_text(text)
        return before != self.fp()

    def test_inputs_that_matter(self):
        self.assertTrue(self.changes("include/gp4/inner.h", "inner2"))            # transitive header
        self.assertTrue(self.changes("specs/layouts/sub_00402000.json", '{"fields": [2]}'))  # transitive layout
        self.assertTrue(self.changes("gp4re/emu.py", "gate2"))                     # gate module
        self.assertTrue(self.changes("specs/flag_exempt.json",
                                     json.dumps({"0x00401000": {"flags": ["af"]}, "0x00409999": {}})))
        before = self.fp()
        self.con.execute("INSERT INTO edges VALUES(?,?,?)", (ADDR, 0x402000, "call"))   # analysis row
        self.assertNotEqual(before, self.fp())

    def test_inputs_that_do_not(self):
        self.assertFalse(self.changes("include/gp4/x87.h", "x87 v2"))              # not included
        self.assertFalse(self.changes("specs/layouts/other_00403000.json", '{"x": 1}'))  # not named
        self.assertFalse(self.changes("gp4re/cli.py", "cli2"))                     # not a gate module
        self.assertFalse(self.changes("specs/flag_exempt.json",                    # another function's entry
                                      json.dumps({"0x00401000": {"flags": ["pf"]}, "0x00409999": {"x": 1}})))


if __name__ == "__main__":
    unittest.main()
