"""The read commands open the ledger read-only: no schema run, no write possible (laptop request
2026-12-09: a read created the regress_fp table and changed the laptop's frozen hash)."""
import hashlib
import sqlite3
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from gp4re import db as dbm


class ReadOnlyLedger(unittest.TestCase):
    def test_readonly_open_creates_nothing_and_refuses_writes(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "ledger.sqlite"
            con = sqlite3.connect(p)
            con.execute("CREATE TABLE ledger(addr INTEGER PRIMARY KEY, state TEXT)")
            con.execute("INSERT INTO ledger VALUES(4198400, 'todo')")
            con.commit()
            con.close()
            before = hashlib.sha256(p.read_bytes()).hexdigest()
            with mock.patch.object(dbm, "db_path", return_value=p):
                ro = dbm.connect(readonly=True)
                self.assertEqual(ro.execute("SELECT state FROM ledger").fetchone()[0], "todo")
                tables = {r[0] for r in ro.execute("SELECT name FROM sqlite_master WHERE type='table'")}
                self.assertEqual(tables, {"ledger"})          # no schema run: no regress_fp etc.
                with self.assertRaises(sqlite3.Error):
                    ro.execute("CREATE TABLE x(a)")
                ro.close()
            self.assertEqual(hashlib.sha256(p.read_bytes()).hexdigest(), before)


if __name__ == "__main__":
    unittest.main()
