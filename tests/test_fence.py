"""Region fence (meta 'fence'): the desktop must not claim, accept, name or exclude in the
laptop's region, even with `work claim --addr`."""
import sqlite3
import time
import unittest
from unittest.mock import patch

from gp4re import db as dbm, work


class FenceTests(unittest.TestCase):
    R1, R5 = 0x00401000, 0x005a5000

    def setUp(self):
        self.con = sqlite3.connect(":memory:", isolation_level=None)
        self.con.row_factory = sqlite3.Row
        self.con.executescript(dbm.SCHEMA)
        self.con.executemany("INSERT INTO regions(start, end_addr, label, kind) VALUES(?,?,?,?)",
                             [(0x00401000, 0x00446160, "R1-asm-core", "game"),
                              (0x005a4000, 0x005da800, "R5-cpp-mixed", "mixed")])
        for a, reg in ((self.R1, "R1-asm-core"), (self.R5, "R5-cpp-mixed")):
            self.con.execute("INSERT INTO functions(addr, size, kind, region) VALUES(?, 16, 'game', ?)", (a, reg))
            self.con.execute("INSERT INTO ledger(addr, state, track) VALUES(?, 'todo', 'c')", (a,))
        dbm.meta_set(self.con, "fence", "R5-cpp-mixed")

    def tearDown(self):
        self.con.close()

    def test_claim_lease_comes_from_queue_config(self):
        with patch("gp4re.work.queue_cfg", side_effect={"lease_hours": 3}.__getitem__):
            self.assertEqual(work.claim(self.con, "t", count=1), [self.R1])
        lease = self.con.execute("SELECT lease_until FROM ledger WHERE addr=?", (self.R1,)).fetchone()[0]
        self.assertAlmostEqual(lease - time.time(), 3 * 3600, delta=5)

    def test_claim_skips_the_fenced_region(self):
        self.assertEqual(work.claim(self.con, "t", count=5), [self.R1])

    def test_claim_by_address_is_fenced_too(self):
        self.assertEqual(work.claim(self.con, "t", addr=self.R5), [])
        self.assertEqual(self.con.execute("SELECT state FROM ledger WHERE addr=?", (self.R5,)).fetchone()[0], "todo")

    def test_accept_and_name_are_refused(self):
        self.assertEqual(work.accept(self.con, self.R5, "x.cpp", "t")["overall"], "refused")
        self.assertTrue(work.name(self.con, self.R5, "Foo", None, "t", "e", "func").startswith("refused"))
        self.assertIsNone(self.con.execute("SELECT 1 FROM names WHERE addr=?", (self.R5,)).fetchone())

    def test_ranges_and_non_starts(self):
        self.assertIsNotNone(work.fence_problem(self.con, 0x005a4010))            # not a function start
        self.assertIsNotNone(work.fence_problem(self.con, 0x00440000, 0x005b0000))  # range overlapping R5
        self.assertIsNone(work.fence_problem(self.con, self.R1))

    def test_no_fence_no_effect(self):
        dbm.meta_set(self.con, "fence", None)
        self.assertIsNone(work.fence_problem(self.con, self.R5))
        self.assertEqual(sorted(work.claim(self.con, "t", count=5)), [self.R1, self.R5])


if __name__ == "__main__":
    unittest.main()
