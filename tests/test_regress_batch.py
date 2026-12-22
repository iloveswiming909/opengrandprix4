"""tools/regress_batch.py: the order and the time limit of the weeknight regress."""
import sqlite3
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import regress_batch as R  # noqa: E402


class RegressBatch(unittest.TestCase):
    def test_never_checked_first_then_oldest(self):
        con = sqlite3.connect(":memory:")
        con.execute("CREATE TABLE regress_fp(addr INTEGER PRIMARY KEY, fp TEXT, overall TEXT, ts REAL)")
        con.executemany("INSERT INTO regress_fp VALUES(?,?,?,?)",
                        [(1, "", "pass", 30.0), (2, "", "fail", 10.0), (4, "", "pass", 20.0)])
        self.assertEqual(R.oldest_first(con, [1, 2, 3, 4]), [3, 2, 4, 1])

    def test_time_limit_closes_the_source(self):
        closed = []

        def source():
            try:
                yield from range(10)
            finally:
                closed.append(True)

        ticks = iter([1, 2, 3, 4])
        self.assertEqual(list(R.until(source(), 3, lambda: next(ticks))), [0, 1, 2])
        self.assertEqual(closed, [True])
        self.assertEqual(list(R.until(source(), None)), list(range(10)))


if __name__ == "__main__":
    unittest.main()
