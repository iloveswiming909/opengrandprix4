"""`work claim --peek`: the lane-B driver's read-only empty-band probe."""
import argparse
import io
import json
import sqlite3
import time
import unittest
from contextlib import redirect_stdout
from unittest.mock import patch

from gp4re import cli, db as dbm, work


class PeekTests(unittest.TestCase):
    def setUp(self):
        self.con = sqlite3.connect(":memory:", isolation_level=None)
        self.con.row_factory = sqlite3.Row
        self.con.executescript(dbm.SCHEMA)
        for addr, size in ((0x1000, 32), (0x1100, 64), (0x1200, 128)):
            self.con.execute("INSERT INTO functions(addr, size, kind, region) VALUES(?, ?, 'game', 'R1')", (addr, size))
            self.con.execute("INSERT INTO ledger(addr, state, track) VALUES(?, 'todo', 'c')", (addr,))

    def tearDown(self):
        self.con.close()

    def test_peek_respects_filters_and_writes_nothing(self):
        got = work.peek(self.con, count=2, max_size=100)
        self.assertEqual(got, [0x1000, 0x1100])
        states = [r[0] for r in self.con.execute("SELECT state FROM ledger ORDER BY addr")]
        self.assertEqual(states, ["todo", "todo", "todo"])
        self.assertEqual(self.con.execute("SELECT COUNT(*) FROM events").fetchone()[0], 0)

    def test_peek_matches_the_next_real_claim(self):
        peeked = work.peek(self.con, count=2, max_size=100)
        claimed = work.claim(self.con, "tester", count=1, max_size=100)
        self.assertEqual(claimed, peeked[:1])
        self.assertEqual(self.con.execute("SELECT state FROM ledger WHERE addr=?", (peeked[0],)).fetchone()[0],
                         "claimed")
        self.assertEqual(self.con.execute("SELECT state FROM ledger WHERE addr=?", (peeked[1],)).fetchone()[0],
                         "todo")

    def test_peek_skips_live_claims(self):
        self.con.execute("UPDATE ledger SET state='claimed', owner='other', lease_until=? WHERE addr=?",
                         (time.time() + 3600, 0x1000))
        self.assertEqual(work.peek(self.con, count=1, max_size=100), [0x1100])

    def test_cli_peek_prints_the_count_without_claiming(self):
        args = argparse.Namespace(agent="tester", count=2, min_size=None, max_size=100, track=None,
                                  region=None, goal=None, addr=None, tag=None, cluster=None,
                                  callees_done=False, capture_first=False, context=False, peek=True)
        out = io.StringIO()
        with patch("gp4re.cli.dbm.connect", return_value=self.con), redirect_stdout(out):
            cli.cmd_claim(args)
        self.assertEqual(json.loads(out.getvalue()), {"agent": "tester", "empty": False, "would_claim": 2})
        self.assertEqual(self.con.execute("SELECT COUNT(*) FROM events").fetchone()[0], 0)
        self.assertEqual(self.con.execute("SELECT COUNT(*) FROM ledger WHERE state!='todo'").fetchone()[0], 0)


if __name__ == "__main__":
    unittest.main()
