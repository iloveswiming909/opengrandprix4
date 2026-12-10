"""Phase 2 pieces: heap records across regions (gp4re.capture) and domain suggestions (gp4re.suggest)."""
import tempfile
import unittest
from pathlib import Path

from gp4re import capture

PAGE = 0x1000


class MaterializeTest(unittest.TestCase):
    def test_record_spanning_two_adjacent_regions(self):
        # the hook merges contiguous pages into one record even across a region boundary (c1b)
        regions = [(0x10000, PAGE), (0x11000, 2 * PAGE)]
        data = bytes([1]) * PAGE + bytes([2]) * PAGE
        with tempfile.TemporaryDirectory() as d:
            out = capture.materialize_heap(Path(d) / "x.cap", [(0x10000, data)], 0, regions)
        self.assertEqual(out[0], (0x10000, bytes([1]) * PAGE))
        self.assertEqual(out[1][1][:PAGE], bytes([2]) * PAGE)
        self.assertEqual(out[1][1][PAGE:], bytes(PAGE))

    def test_record_outside_regions_is_refused(self):
        with tempfile.TemporaryDirectory() as d:
            with self.assertRaises(capture.CaptureError):
                capture.materialize_heap(Path(d) / "x.cap", [(0x20000, bytes(PAGE))], 0, [(0x10000, PAGE)])


class SuggestTest(unittest.TestCase):
    def test_domains(self):
        from gp4re.suggest import Arg
        a = Arg("arg0", consts={1: 3, 5: 1})
        self.assertEqual(a.domain(False), "i32{=1,5}")
        a = Arg("eax", checks=[("ja", 0x10)])
        self.assertEqual(a.domain(True), "u32[0..17]")
        self.assertEqual(Arg("ecx", ptr_max=0x30).domain(True, 0x100), "ptr[0x100]:bytes")
        self.assertEqual(Arg("arg1", nonconst=2).domain(False), "i32")

    def test_suggestions_parse(self):
        try:
            import sqlite3
            from gp4re import suggest, verify
            con = sqlite3.connect("file:state/gp4re.sqlite?mode=ro", uri=True)
            con.row_factory = sqlite3.Row
            b = verify.gp4_binary()
        except Exception as e:                     # no ledger or no GP4.exe on this machine
            self.skipTest(str(e))
        rows = con.execute("SELECT addr FROM ledger WHERE state='todo' ORDER BY addr LIMIT 60").fetchall()
        for (addr,) in rows:
            s = suggest.suggest(con, b, addr)
            self.assertTrue(s.get("spec"), f"{addr:#x}: {s}")


if __name__ == "__main__":
    unittest.main()
