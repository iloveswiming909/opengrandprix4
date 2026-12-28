"""Checkpoint 8 rules: i01 registry write stubs (RegCreateKeyExA/RegSetValueExA/RegCloseKey),
i21/i25 inconclusive-coverage gate fixes in verify._all_external, and the lead-slip guard that
`work defer` cannot unset an accepted ledger state."""
from __future__ import annotations

import sqlite3
import struct
import unittest

from gp4re import db as dbm
from gp4re import work
from gp4re.stubs import STUBS, ImportStubs, Unsupported, first_difference
from gp4re.verify import _all_external, _summary


class FakeUc:
    def __init__(self):
        self.mem = bytearray(0x10000)

    def mem_read(self, a, n):
        return bytes(self.mem[a:a + n])

    def mem_write(self, a, data):
        self.mem[a:a + len(data)] = data


class Rng:
    """A stub stream: randrange never picks the injected failure (index 0), choice picks first."""
    def randrange(self, n):
        return 1

    def choice(self, seq):
        return seq[0]


class FailingRng(Rng):
    """randrange always picks index 0: every injected failure fires."""
    def randrange(self, n):
        return 0


class RegistryStubTests(unittest.TestCase):
    SUB, CLS, NAME, DATA, PH, PDISP = 0x0100, 0x0120, 0x0140, 0x0160, 0x0600, 0x0604

    def setUp(self):
        self.uc = FakeUc()
        self.s = ImportStubs(self.uc, lambda a, n: None, (0x8000, 0x10000))
        self.s.rng = Rng()
        self.uc.mem_write(self.SUB, b"Software\\Simergy\\GP4\0")
        self.uc.mem_write(self.CLS, b"cls\0")
        self.uc.mem_write(self.NAME, b"Setting\0")
        self.uc.mem_write(self.DATA, struct.pack("<I", 0xDEADBEEF))

    def create(self, ph=None, pdisp=None):
        return self.s.reg_create_key_ex(0x80000001, self.SUB, 0, self.CLS, 0, 0xF003F, 0,
                                        self.PH if ph is None else ph,
                                        self.PDISP if pdisp is None else pdisp)

    def test_registered(self):
        self.assertEqual(STUBS["advapi32.dll!RegCreateKeyExA"], (9, ImportStubs.reg_create_key_ex))
        self.assertEqual(STUBS["advapi32.dll!RegSetValueExA"], (6, ImportStubs.reg_set_value_ex))
        self.assertIn("advapi32.dll!RegCloseKey", STUBS)

    def test_create_set_close(self):
        eax, logged = self.create()
        self.assertEqual(eax, 0)
        self.assertEqual(logged[1], "Software\\Simergy\\GP4")
        self.assertEqual(logged[3], "cls")
        h = struct.unpack("<I", self.uc.mem_read(self.PH, 4))[0]
        self.assertEqual(h, 0x5000)                       # REG_BASE: first created key
        disp = struct.unpack("<I", self.uc.mem_read(self.PDISP, 4))[0]
        self.assertEqual(disp, 1)                         # Rng.choice picks the first of (1, 2)
        eax, logged = self.s.reg_set_value_ex(h, self.NAME, 0, 4, self.DATA, 4)
        self.assertEqual(eax, 0)
        self.assertEqual(logged[4], "efbeadde")             # value bytes logged as hex text
        self.assertEqual(self.s.reg_close_key(h)[0], 0)
        self.assertEqual(self.s.reg_close_key(h)[0], 6)   # no longer open
        self.assertEqual(self.s.reg_set_value_ex(h, self.NAME, 0, 4, self.DATA, 4)[0], 6)

    def test_create_without_ph(self):
        self.assertEqual(self.create(ph=0)[0], 87)        # ERROR_INVALID_PARAMETER

    def test_create_access_denied_writes_null(self):
        self.s.rng = FailingRng()
        self.assertEqual(self.create()[0], 5)
        self.assertEqual(self.uc.mem_read(self.PH, 4), b"\0\0\0\0")

    def test_unknown_handle_is_invalid(self):
        self.assertEqual(self.s.reg_close_key(0x5000)[0], 6)
        self.assertEqual(self.s.reg_set_value_ex(0x5000, self.NAME, 0, 4, self.DATA, 4)[0], 6)

    def test_open_key_success(self):
        # randrange(2)==0 -> the open succeeds: an empty key (values missing) that can be closed
        self.s.rng = FailingRng()
        eax, logged = self.s.reg_open_key_ex(0x80000001, self.SUB, 0, 0xF003F, self.PH)
        self.assertEqual(eax, 0)
        self.assertEqual(logged[1], "Software\\Simergy\\GP4")
        h = struct.unpack("<I", self.uc.mem_read(self.PH, 4))[0]
        self.assertEqual(h, 0x5000)
        self.assertIn(h, self.s.reg_keys)
        self.assertEqual(self.s.reg_query_value_ex(h, self.NAME, 0, 0, 0, 0)[0], 2)
        self.assertEqual(self.s.reg_close_key(h)[0], 0)
        self.assertNotIn(h, self.s.reg_keys)

    def test_open_key_not_found(self):
        self.uc.mem_write(self.PH, b"\xAA" * 4)
        eax, _ = self.s.reg_open_key_ex(0x80000001, self.SUB, 0, 0xF003F, self.PH)   # Rng -> 1: miss
        self.assertEqual(eax, 2)                            # ERROR_FILE_NOT_FOUND
        self.assertEqual(self.uc.mem_read(self.PH, 4), b"\0" * 4)   # out param cleared
        self.assertFalse(self.s.reg_keys)

    def test_open_key_null_ph_is_invalid(self):
        self.s.rng = FailingRng()
        self.assertEqual(self.s.reg_open_key_ex(0x80000001, self.SUB, 0, 0xF003F, 0)[0], 87)
        self.assertFalse(self.s.reg_keys)

    def test_query_value_open_vs_unknown_handle(self):
        self.assertEqual(self.s.reg_query_value_ex(0x5000, self.NAME, 0, 0, 0, 0)[0], 6)
        self.assertEqual(self.create()[0], 0)
        h = struct.unpack("<I", self.uc.mem_read(self.PH, 4))[0]
        self.assertEqual(self.s.reg_query_value_ex(h, self.NAME, 0, 0, 0, 0)[0], 2)

    def test_set_value_failure_keeps_key_open(self):
        self.create(pdisp=0)
        h = struct.unpack("<I", self.uc.mem_read(self.PH, 4))[0]
        self.s.rng = FailingRng()
        self.assertEqual(self.s.reg_set_value_ex(h, self.NAME, 0, 4, self.DATA, 4)[0], 5)
        self.assertIn(h, self.s.reg_keys)                 # a failed write does not close the key
        self.assertEqual(self.s.reg_close_key(h)[0], 0)

    def test_value_bytes_are_logged(self):
        self.create(pdisp=0)
        h = struct.unpack("<I", self.uc.mem_read(self.PH, 4))[0]
        self.uc.mem_write(0x200, b"\x11\x22\x33\x44")
        self.uc.mem_write(0x210, b"\x55\x66\x77\x88")
        _, a = self.s.reg_set_value_ex(h, self.NAME, 0, 3, 0x200, 4)
        _, b = self.s.reg_set_value_ex(h, self.NAME, 0, 3, 0x210, 4)
        self.assertNotEqual(a, b)
        self.assertEqual(a[4], "11223344")
        # first_difference must describe the mismatch, not crash on the logged value
        diff = first_difference([("advapi32.dll!RegSetValueExA", *a)],
                                [("advapi32.dll!RegSetValueExA", *b)])
        self.assertIsInstance(diff, str)
        self.assertIn("11223344", diff)

    def test_oversize_value_is_external(self):
        self.create(pdisp=0)
        h = struct.unpack("<I", self.uc.mem_read(self.PH, 4))[0]
        with self.assertRaises(Unsupported):
            self.s.reg_set_value_ex(h, self.NAME, 0, 3, self.DATA, 0x400001)


class SummaryRuleTests(unittest.TestCase):
    """_summary's pass-pending-runtime rule (i21/i25): only genuine unmodelled stops with
    coverage (or real replay states) qualify."""

    def summarize(self, emu):
        return _summary(0x401000, [{"gate": "shape", "status": "pass", "tier": "A"}, emu])

    def emu(self, **kw):
        g = {"gate": "emu", "status": "inconclusive",
             "invalid_reasons": {"external: kernel32.dll!GetCommandLineA": 8}}
        g.update(kw)
        return g

    def test_modelled_stub_external_fails(self):
        res = self.summarize(self.emu(invalid_reasons={
            "external: kernel32.dll!HeapReAlloc (HeapReAlloc of 0x20000000, a block this run did not allocate)": 4}))
        self.assertEqual(res["overall"], "fail", res)
        self.assertIn("emu-inconclusive", res["failed"])

    def test_zero_coverage_fails(self):
        res = self.summarize(self.emu(reason="insufficient target-body coverage",
                                      coverage={"blocks_hit": 0, "blocks_total": 6}))
        self.assertEqual(res["overall"], "fail", res)
        self.assertIn("emu-inconclusive", res["failed"])

    def test_little_coverage_without_a_skip_fails(self):
        few = {"reason": "insufficient target-body coverage", "coverage": {"blocks_hit": 3, "blocks_total": 132}}
        self.assertEqual(self.summarize(self.emu(**few))["overall"], "fail")
        half = {**few, "coverage": {"blocks_hit": 66, "blocks_total": 132}}
        self.assertEqual(self.summarize(self.emu(**half))["overall"], "pass-pending-runtime")

    def test_unmodelled_import_with_coverage_is_pending(self):
        res = self.summarize(self.emu(coverage={"blocks_hit": 5, "blocks_total": 6}))
        self.assertEqual(res["overall"], "pass-pending-runtime", res)

    def test_replay_states_rescue_zero_coverage(self):
        res = self.summarize(self.emu(reason="insufficient target-body coverage",
                                      coverage={"blocks_hit": 0, "blocks_total": 6}, replay_passed=20))
        self.assertEqual(res["overall"], "pass-pending-runtime", res)

    def test_explicit_skip_is_pending(self):
        res = self.summarize(self.emu(status="skipped", reason="spec emu=skip"))
        self.assertEqual(res["overall"], "pass-pending-runtime", res)

    def test_non_external_reasons_fail(self):
        res = self.summarize(self.emu(invalid_reasons={"external: kernel32.dll!GetCommandLineA": 3, "fault": 2}))
        self.assertEqual(res["overall"], "fail", res)
        self.assertIn("emu-inconclusive", res["failed"])

    def test_all_external_unit(self):
        self.assertTrue(_all_external(self.emu()))
        self.assertFalse(_all_external(self.emu(invalid_reasons={})))
        self.assertFalse(_all_external(self.emu(invalid_reasons={"fault": 3})))


class DeferGuardTests(unittest.TestCase):
    def setUp(self):
        self.con = sqlite3.connect(":memory:", isolation_level=None)
        self.con.row_factory = sqlite3.Row
        self.con.executescript(dbm.SCHEMA)

    def tearDown(self):
        self.con.close()

    def put(self, addr, state):
        self.con.execute("INSERT INTO ledger(addr, state) VALUES(?,?)", (addr, state))

    def state(self, addr):
        return self.con.execute("SELECT state FROM ledger WHERE addr=?", (addr,)).fetchone()["state"]

    def events(self, addr):
        return self.con.execute("SELECT count(*) AS n FROM events WHERE addr=? AND event='defer'",
                                (addr,)).fetchone()["n"]

    def test_refuses_accepted_states(self):
        for state in ("accepted", "accepted-runtime"):
            self.put(0x401000, state)
            err = work.defer(self.con, 0x401000, "dv001", "mistake", None)
            self.assertIsNotNone(err)
            self.assertIn("refused", err)
            self.assertEqual(self.state(0x401000), state)
            self.assertEqual(self.events(0x401000), 0)
            self.con.execute("DELETE FROM ledger WHERE addr=0x401000")

    def test_defers_open_states(self):
        for state in ("todo", "claimed", "deferred"):
            self.put(0x401000, state)
            self.assertIsNone(work.defer(self.con, 0x401000, "dv001", "why", "needs x"))
            self.assertEqual(self.state(0x401000), "deferred")
            self.assertEqual(self.events(0x401000), 1)
            self.con.execute("DELETE FROM ledger WHERE addr=0x401000")
            self.con.execute("DELETE FROM events")


if __name__ == "__main__":
    unittest.main()
