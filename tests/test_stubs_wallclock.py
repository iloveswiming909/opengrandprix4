"""The wall clock model (docs/laptop/models/wall-clock.md): kernel32!GetSystemTimeAsFileTime in
gp4re/stubs.py and the CRT's __inittime 0x005dec91 in the oracle's init calls.

The stub-level tests need nothing; the emulator tests run GP4.exe's own clock() 0x005dec4e,
__inittime and Clock_Seconds 0x005c0260 (skipped without the user's install), and the invariance
test also needs the analysis database (function starts) for a few accepted functions' specs."""
from __future__ import annotations

import hashlib
import random
import re
import struct
import unittest
from pathlib import Path
from unittest.mock import patch

from gp4re.stubs import FT_BASE, STUBS, WALL_BANDS, ImportStubs

ROOT = Path(__file__).resolve().parents[1]
CLOCK, INITTIME, CLOCK_SECONDS, START_TICS = 0x005DEC4E, 0x005DEC91, 0x005C0260, 0x00B477B0


class FakeUc:
    def __init__(self):
        self.mem = bytearray(0x10000)

    def mem_read(self, a, n):
        return bytes(self.mem[a:a + n])

    def mem_write(self, a, data):
        self.mem[a:a + len(data)] = data


def have_gp4() -> bool:
    try:
        from gp4re.paths import find_exe
        return find_exe().exists()
    except SystemExit:
        return False


def have_analysis() -> bool:
    from gp4re import db
    try:
        return db.connect().execute("SELECT COUNT(*) FROM functions").fetchone()[0] > 0
    except Exception:
        return False


class _Fixed:
    """A stand-in for the wall stream: every step 0 ms, a fixed sub-millisecond fraction."""
    def __init__(self, frac):
        self.frac = frac

    def randint(self, lo, hi):
        return 0

    def randrange(self, n):
        return self.frac


class StubTests(unittest.TestCase):
    def setUp(self):
        self.uc = FakeUc()
        self.s = ImportStubs(self.uc, lambda a, n: None, (0x8000, 0x10000))

    def filetime(self, p=0x100):
        return struct.unpack("<Q", self.uc.mem_read(p, 8))[0]

    def test_registered(self):
        self.assertEqual(STUBS["kernel32.dll!GetSystemTimeAsFileTime"],
                         (1, ImportStubs.system_time_as_file_time))
        self.assertEqual(FT_BASE, 0x01C208FF45C4C000)
        self.assertEqual(sum(w for w, _, _ in WALL_BANDS), 100)

    def test_frozen_before_init_ends(self):
        for seed in (0, 1, 12345):
            self.s.seed = seed
            self.s.reset()
            for _ in range(3):
                self.assertEqual(self.s.system_time_as_file_time(0x100), (0, (0x100,)))
                self.assertEqual(self.filetime(), FT_BASE)

    def test_stack_pointer_normalised(self):
        self.s.wall_live = True
        self.s.reset(7)
        self.assertEqual(self.s.system_time_as_file_time(0x9000), (0, ("stack",)))

    def test_two_calls_advance_0_to_20_ms(self):
        self.s.wall_live = True
        steps = set()
        for seed in range(300):
            self.s.reset(seed)
            start = self.s.wall_ms
            self.s.system_time_as_file_time(0x100)
            a = self.filetime()
            self.s.system_time_as_file_time(0x100)
            b = self.filetime()
            ma, mb = (a - FT_BASE) // 10_000, (b - FT_BASE) // 10_000
            self.assertTrue(0 <= ma - start <= 20 and 0 <= mb - ma <= 20, (seed, start, ma, mb))
            steps.add(mb - ma)
            # the same seed replays the same readings (original and reconstruction runs of a case)
            self.s.reset(seed)
            self.s.system_time_as_file_time(0x100)
            self.assertEqual(self.filetime(), a)
        self.assertIn(0, steps)                     # same-millisecond readings occur
        self.assertTrue(max(steps) >= 15)

    def test_bands(self):
        self.s.wall_live = True
        seen = [0] * len(WALL_BANDS)
        for seed in range(2000):
            self.s.reset(seed)
            k = next(i for i, (_, lo, hi) in enumerate(WALL_BANDS) if lo <= self.s.wall_ms < hi)
            seen[k] += 1
        self.assertTrue(all(seen), seen)

    def test_no_other_draw_changes(self):
        """The wall stream is separate: every other stub draw is the same with it on or off."""
        def state(live, seed, fail):
            s = ImportStubs(FakeUc(), lambda a, n: None, (0x8000, 0x10000))
            s.alloc_fail = fail
            s.wall_live = live
            s.reset(seed)
            return (s.rng.getstate(), s.clock, s.qpc, s.alloc_fail_at)
        for seed in list(range(50)) + [0xDEADBEEF, 0xFFFFFFFF]:
            for fail in (0, 3):
                self.assertEqual(state(False, seed, fail), state(True, seed, fail), seed)


@unittest.skipUnless(have_gp4(), "needs the user's GP4.exe")
class EmulatorTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        from gp4re.binary import Binary
        from gp4re.config import oracle
        from gp4re.emu import Machine
        from gp4re.paths import find_exe
        cls.gp4 = Binary.load(find_exe())
        cls.init_calls = list(oracle("init_calls"))
        cls.m = Machine(cls.gp4, None, fpucw=0x037F)
        cls.init_problems = cls.m.run_init(cls.init_calls)

    def test_inittime_in_init_calls(self):
        self.assertEqual(self.init_problems, [])
        k = self.init_calls.index(INITTIME)
        self.assertEqual(self.init_calls[k - 1], 0x005DD62B)       # right after _initstdio
        self.assertEqual(struct.unpack("<Q", bytes(self.m.uc.mem_read(START_TICS, 8)))[0], FT_BASE)
        self.assertTrue(self.m.stubs.wall_live)

    def run_at(self, target, wall_ms, frac, n_st_out=0):
        s = self.m.stubs

        def fixed():
            s.wall_ms, s.wall_rng = wall_ms, _Fixed(frac)
        with patch.object(s, "_wall_reset", fixed):
            self.m.reset()
            r = self.m.call(target, regs={}, stack=b"", st_in=[], n_st_out=n_st_out,
                            capture_flags=False, maxinsn=200_000)
        self.assertEqual(r.status, "ok", r.detail)
        self.assertEqual(r.stub_log, [("GetSystemTimeAsFileTime", "stack")])
        return r

    def test_clock_returns_wall_ms(self):
        cases = [0, 1, 999, 100_000, 3_599_999, (1 << 31) - 1, 1 << 31, (1 << 31) + 5, (1 << 31) + 4_999]
        for wall in cases:
            for frac in (0, 1, 9_999):
                r = self.run_at(CLOCK, wall, frac)
                self.assertEqual(r.regs["eax"], wall & 0xFFFFFFFF, (wall, frac))

    def test_clock_seconds_negative_band(self):
        f001 = struct.unpack("<f", struct.pack("<f", 0.001))[0]
        for wall, signed in ((1000, 1000), ((1 << 31) - 1, (1 << 31) - 1), (1 << 31, -(1 << 31)),
                             ((1 << 31) + 5, -(1 << 31) + 5)):
            r = self.run_at(CLOCK_SECONDS, wall, 1234, n_st_out=1)
            self.assertAlmostEqual(r.st[0], signed * f001, delta=1e-6 * max(1, abs(signed)))
        r = self.run_at(CLOCK_SECONDS, 1 << 31, 0, n_st_out=1)
        self.assertAlmostEqual(r.st[0], -2147483.75, places=2)


# Accepted functions that never read the wall clock (their runs use the heap stubs), specs without fuzzed globals.
INVARIANT = (0x00446A40, 0x004523D0, 0x00456E40, 0x00459A40)   # all call HeapAlloc (seeded bytes)


@unittest.skipUnless(have_gp4() and have_analysis(), "needs GP4.exe and the analysis database")
class InvarianceTests(unittest.TestCase):
    """Generated cases and the original's runs on them are byte-identical with the wall clock
    disabled (init calls without __inittime, the stream frozen) and enabled."""

    @classmethod
    def setUpClass(cls):
        from gp4re import db
        from gp4re.binary import Binary
        from gp4re.paths import find_exe
        cls.gp4 = Binary.load(find_exe())
        con = db.connect()
        cls.starts = {r[0] for r in con.execute("SELECT addr FROM functions WHERE kind!='data'")}

    def digests(self, addr, enabled):
        from gp4re import config, emu
        from gp4re.emu import Impl, differential
        from gp4re.spec import parse
        src = next((ROOT / "src" / "gp4").glob(f"*/{addr:08x}"[:6] + f"/{addr:08x}.cpp"))
        m = re.search(r'GP4_IMPL\(0x[0-9a-fA-F]+,\s*(\w+),\s*"([^"]*)"', src.read_text(errors="replace"))
        name, text = m.group(1), m.group(2)
        runs, cases = [], []
        real_call, real_case = emu.Machine.call, emu.CaseGen.__init__

        def call(machine, target, **kw):
            r = real_call(machine, target, **kw)
            if target != addr:          # the init calls differ by design (__inittime)
                return r
            h = hashlib.sha1()
            for p in sorted(machine.dirty):
                if emu.STACK_LO <= p < emu.STACK_LO + emu.STACK_SIZE:   # init calls' stack residue (not compared)
                    continue
                page = bytearray(machine.uc.mem_read(p, emu.PAGE))
                if p <= START_TICS < p + emu.PAGE:   # start_tics itself: FT_BASE vs 0 in the start state
                    page[START_TICS - p: START_TICS - p + 8] = bytes(8)
                h.update(p.to_bytes(4, "little") + bytes(page))
            runs.append(repr((target, r.status, r.detail, sorted(r.regs.items()), r.st, r.stub_log, r.insns,
                              h.hexdigest())))
            return r

        def casegen(g, spec, seed, **kw):
            real_case(g, spec, seed, **kw)
            cases.append(seed)

        init = list(config.oracle("init_calls"))
        frozen = ImportStubs._wall_reset

        def disabled(s):
            s.wall_live = False
            frozen(s)
        patches = [patch.object(emu.Machine, "call", call), patch.object(emu.CaseGen, "__init__", casegen)]
        if not enabled:
            init = [a for a in init if a != INITTIME]
            patches.append(patch.object(ImportStubs, "_wall_reset", disabled))
        real_oracle = config.oracle
        patches.append(patch("gp4re.config.oracle",
                             side_effect=lambda k: init if k == "init_calls" else real_oracle(k)))
        for p in patches:
            p.start()
        try:
            res = differential(self.gp4, None, Impl(addr, 0, name, text), parse(text), fpucw=0x037F,
                               cases=24, function_starts=self.starts, original_only=True)
        finally:
            for p in reversed(patches):
                p.stop()
        return res.get("passed"), cases, hashlib.sha1("\n".join(runs).encode()).hexdigest(), len(runs)

    def test_original_runs_unchanged(self):
        for addr in INVARIANT:
            with self.subTest(addr=hex(addr)):
                off, on = self.digests(addr, False), self.digests(addr, True)
                self.assertGreater(off[3], 0)
                self.assertEqual(off, on)


if __name__ == "__main__":
    unittest.main()
