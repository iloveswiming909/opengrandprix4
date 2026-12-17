"""Shape audit: VC6's `__chkstk` (0x5dd520) is compiler-implied, not part of the call contract.

0x00483380 has a 0x40020-byte frame: GP4.exe calls its own `__chkstk` with eax = frame size; our
build emits its own probe (or none). The audit must neither require 0x5dd520 nor count it as extra,
and every other missing callee must still fail. Synthetic images only; no game files needed.
"""
import sqlite3
import unittest

from gp4re import shape
from gp4re.emu import Impl

from test_shape_negated_imm import DLL_BASE, GP4_BASE, binary

CHKSTK = 0x5dd520


class CompilerImpliedTests(unittest.TestCase):
    def setUp(self):
        self.con = sqlite3.connect(":memory:")
        self.con.row_factory = sqlite3.Row
        self.con.executescript(f"""
            CREATE TABLE functions(addr INTEGER, n_insn INTEGER, x87 INTEGER, n_cond INTEGER, kind TEXT DEFAULT 'game');
            CREATE TABLE edges(src INTEGER, dst INTEGER);
            CREATE TABLE func_imports(addr INTEGER, import TEXT);
            CREATE TABLE func_globals(addr INTEGER, gaddr INTEGER);
            CREATE TABLE strings(gaddr INTEGER, text TEXT);
            INSERT INTO functions VALUES ({GP4_BASE + 0x1000}, 8, 0, 0, 'game');
        """)
        self.rec = Impl(GP4_BASE + 0x1000, DLL_BASE + 0x1000, "FUN_00401000", "cdecl() -> ()")

    def tearDown(self):
        self.con.close()

    def audit(self, edges: set[int]) -> dict:
        for d in edges:
            self.con.execute("INSERT INTO edges VALUES (?, ?)", (self.rec.addr, d))
        return shape.audit(self.con, binary(GP4_BASE, b"\xc3"), binary(DLL_BASE, b"\xc3"), self.rec, [self.rec])

    def test_chkstk_is_listed(self):
        self.assertIn(CHKSTK, shape.COMPILER_IMPLIED)

    def test_original_chkstk_not_required(self):
        r = self.audit({CHKSTK})
        self.assertEqual(r["missing_callees"], [], r)
        self.assertNotEqual(r["tier"], "C", r)

    def test_other_missing_callee_still_fails(self):
        r = self.audit({CHKSTK, 0x5dd4f0})
        self.assertEqual(r["missing_callees"], [hex(0x5dd4f0)])
        self.assertEqual(r["tier"], "C")


if __name__ == "__main__":
    unittest.main()
