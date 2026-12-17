"""clusters.order: a wrapper goes after its todo callee; one whose callee cannot be claimed goes last."""
import sqlite3
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from gp4re import clusters  # noqa: E402


def make(states, edges, sizes=None):
    con = sqlite3.connect(":memory:")
    con.executescript("CREATE TABLE functions(addr INT, size INT, norm_hash TEXT);"
                      "CREATE TABLE ledger(addr INT, state TEXT, src TEXT);"
                      "CREATE TABLE edges(src INT, dst INT, kind TEXT);"
                      "CREATE TABLE func_globals(addr INT, gaddr INT);")
    for a, st in states.items():
        con.execute("INSERT INTO functions VALUES(?,?,NULL)", (a, (sizes or {}).get(a, 10)))
        con.execute("INSERT INTO ledger VALUES(?,?,NULL)", (a, st))
    con.executemany("INSERT INTO edges VALUES(?,?,'call')", edges)
    return con


def rows(addrs, pri=None):
    return [{"addr": a, "priority": (pri or {}).get(a, 0), "size": 10, "pending": 0} for a in addrs]


class CalleeFirst(unittest.TestCase):
    def test_wrapper_after_callee(self):
        con = make({1: "todo", 2: "todo"}, [(1, 2)])      # 1 (lower address, sorts first) calls 2
        got = [r["addr"] for r in clusters.order(con, rows([1, 2]))]
        self.assertEqual(got, [2, 1])

    def test_unclaimable_callee_goes_last(self):
        con = make({1: "todo", 2: "deferred", 3: "todo"}, [(1, 2)])
        got = [r["addr"] for r in clusters.order(con, rows([1, 3]))]
        self.assertEqual(got, [3, 1])

    def test_accepted_callee_ignored_and_priority_kept(self):
        con = make({1: "todo", 2: "accepted", 3: "todo", 4: "deferred"}, [(1, 2), (3, 4)])
        got = [r["addr"] for r in clusters.order(con, rows([1, 3], {3: 5}))]
        self.assertEqual(got, [3, 1])


if __name__ == "__main__":
    unittest.main()
