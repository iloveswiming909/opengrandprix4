"""tools/lane_split.py: a batch for a second machine, its ledger copy, and bringing the results back."""
import sys
import tempfile
import time
import unittest
from pathlib import Path
from unittest import mock

REPO = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(REPO))
sys.path.insert(0, str(REPO / "tools"))
from gp4re import capture, clusters, db as dbm, work  # noqa: E402
import lane_split as S  # noqa: E402

A, B, C, D = 0x401000, 0x402000, 0x403000, 0x404000      # open, open, with captured states, claimed by a PC worker


class Split(unittest.TestCase):
    def setUp(self):
        t = tempfile.TemporaryDirectory(ignore_cleanup_errors=True)
        self.addCleanup(t.cleanup)
        self.root = Path(t.name)
        self.con = self.open("pc.sqlite")
        for a in (A, B, C, D):
            self.con.execute("INSERT INTO functions(addr, end_addr, size, kind, region, norm_hash) VALUES(?,?,16,'game','r',?)",
                             (a, a + 16, str(a)))
            self.con.execute("INSERT INTO ledger(addr, state, track, updated) VALUES(?,'todo','c',0)", (a,))
        self.con.execute("UPDATE ledger SET state='claimed', owner='oc001', lease_until=? WHERE addr=?", (time.time() + 999, D))
        for p in (mock.patch.object(capture, "states_by_function", lambda root: {C: {}}),
                  mock.patch.object(clusters, "order", lambda con, rows: rows)):
            p.start()
            self.addCleanup(p.stop)

    def open(self, name):
        with mock.patch.object(dbm, "db_path", lambda: self.root / name):
            con = dbm.connect()
        self.addCleanup(con.close)
        return con

    def state(self, con, a):
        return tuple(con.execute("SELECT state, owner FROM ledger WHERE addr=?", (a,)).fetchone())

    def split(self):
        self.assertEqual(sorted(S.reserve(self.con, "vm1", time.time() + 999)), [A, B])
        self.assertEqual(S.snapshot(self.con, "vm1", self.root / "vm.sqlite"), 2)
        return self.open("vm.sqlite")

    def test_each_machine_sees_only_its_own_functions_as_open(self):
        vm = self.split()
        self.assertEqual([self.state(vm, x) for x in (A, B, C, D)],
                         [("todo", None), ("todo", None), ("claimed", "pc"), ("claimed", "pc")])
        self.assertEqual([self.state(self.con, x) for x in (A, B, C, D)],
                         [("claimed", "vm1"), ("claimed", "vm1"), ("todo", None), ("claimed", "oc001")])
        self.assertEqual(sorted(work.peek(vm, 9, goal="")), [A, B])
        self.assertEqual(work.peek(self.con, 9, goal=""), [C])

    def test_every_nth_function_can_be_left_to_the_pc(self):
        self.assertEqual(S.reserve(self.con, "vm1", time.time() + 999, leave_every=2), [A])
        self.assertEqual(self.state(self.con, B), ("todo", None))

    def results(self, vm):
        (self.root / "a.cpp").write_text("source of A\n")
        (self.root / "v1.cpp").write_text("a try at B\n")
        vm.execute("UPDATE ledger SET state='accepted', owner='cc001', src='a.cpp', updated=? WHERE addr=?", (time.time() + 1, A))
        vm.execute("INSERT INTO attempts(addr, agent, ts, file, verdict, summary) VALUES(?,?,?,'v1.cpp','fail','{}')",
                   (B, "cc001", time.time() + 1))
        work.defer(vm, B, "cc001", "needs a layout", "layout of ecx")
        vm.execute("UPDATE ledger SET updated=? WHERE addr=?", (time.time() + 1, B))
        with dbm.tx(vm):
            work._propose_name(vm, 0x800000, "g_lap", None, "cc001", "read by A", "global")
            vm.execute("UPDATE names SET ts=?", (time.time() + 1,))
        return S.results(vm, self.root)

    def test_results_come_back_once_and_only_through_the_gates(self):
        res = self.results(self.split())
        calls = []

        def passes(root, addr, agent):
            calls.append((addr, agent, (root / "build/scratch" / addr[2:] / "cand.cpp").read_text()))
            self.con.execute("UPDATE ledger SET state='accepted', owner=? WHERE addr=?", (agent, int(addr, 16)))
            return True, ""

        out = S.adopt(self.con, self.root, res, passes)
        self.assertEqual((out["accepted"], out["deferred"], out["failed"]), (["0x00401000"], ["0x00402000"], []))
        self.assertEqual(calls, [("0x00401000", "vm1-cc001", "source of A\n")])
        self.assertEqual(self.state(self.con, B), ("deferred", "vm1-cc001"))
        t = self.con.execute("SELECT agent, file FROM attempts WHERE addr=?", (B,)).fetchall()
        self.assertEqual([tuple(x) for x in t], [("vm1-cc001", "build/scratch/00402000/vm1-v1.cpp")])
        self.assertEqual(self.con.execute("SELECT name, conf, source FROM names").fetchone()[:], ("g_lap", "provisional", "vm1-cc001"))
        again = S.adopt(self.con, self.root, res, passes)
        self.assertEqual((again["skipped"], len(calls)), (2, 1))

    def test_an_accept_that_fails_here_goes_back_to_the_queue(self):
        res = self.results(self.split())
        out = S.adopt(self.con, self.root, res, lambda *x: (False, "emu mismatch"))
        self.assertEqual([f["addr"] for f in out["failed"]], ["0x00401000"])
        self.assertEqual(self.state(self.con, A), ("todo", None))

    def test_adopt_stops_while_src_must_not_change(self):
        out = S.adopt(self.con, self.root, self.results(self.split()), lambda *x: self.fail("verified"), stop=lambda: True)
        self.assertTrue(out["stopped"])
        self.assertEqual(self.state(self.con, A), ("claimed", "vm1"))


if __name__ == "__main__":
    unittest.main()
