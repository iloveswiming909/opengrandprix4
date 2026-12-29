"""allocfail=@<k>,@<k>... list form and typed direction rows in specs/coverage_waivers.tsv."""
import random
import unittest
from unittest import mock

from gp4re import emu, verify
from gp4re.spec import SizeFail, SpecError, parse
from gp4re.stubs import ImportStubs

SIG = "thiscall(ptr[0x100]:bytes, i32) -> i32"


def _fail_at(seed: int, n: int = 0, pin=0) -> int:
    s = ImportStubs.__new__(ImportStubs)
    s.alloc_fail, s.alloc_fail_pin, s.seed = n, pin, seed
    s.floor, s.floor_blocks, s.floor_valloc = 0, {}, 0
    s.wall_live = False
    s.input_blocks = {}
    s.com = mock.Mock()
    s.reset()
    return s.alloc_fail_at


def _stream(seed: int) -> random.Random:
    return random.Random((seed * 0x9E3779B1 ^ 0xA110CFA11) & 0xFFFFFFFFFFFF)


class AllocfailSpec(unittest.TestCase):
    def test_forms(self):
        self.assertEqual(parse(f"{SIG}; allocfail=3").allocfail, 3)
        self.assertEqual(parse(f"{SIG}; allocfail=@8").allocfail_at, 8)
        self.assertEqual(parse(f"{SIG}; allocfail=@8,@10,@12").allocfail_at, (8, 10, 12))
        for bad in ("@8,10", "@0", "@65", "@8,@8", "@x"):
            with self.assertRaises(SpecError):
                parse(f"{SIG}; allocfail={bad}")

    def test_by_size(self):
        self.assertEqual(parse(f"{SIG}; allocfail=0xb30#3").allocfail_at, SizeFail(0xb30, 3))
        for bad in ("0xb30#0", "0xb30#65", "0#1", "0xb30#", "x#1"):
            with self.assertRaises(SpecError):
                parse(f"{SIG}; allocfail={bad}")

    def test_by_size_fails_one_call_of_that_size_only(self):
        failed = []
        for seed in range(200):
            s = ImportStubs.__new__(ImportStubs)
            s.alloc_fail, s.alloc_fail_pin, s.seed = 0, SizeFail(0xb30, 3), seed
            s.floor, s.floor_blocks, s.floor_valloc = 0, {}, 0
            s.wall_live, s.input_blocks, s.com = False, {}, mock.Mock()
            s.reset()
            s._alloc = lambda size, zero: 0x1000
            sizes = [0x10, 0xb30, 0x20, 0xb30, 0xb30, 0x10, 0xb30]
            failed.append([i for i, n in enumerate(sizes) if s.heap_alloc(1, 0, n)[0] == 0])
        self.assertTrue(all(len(f) <= 1 for f in failed))
        self.assertEqual({f[0] for f in failed if f}, {1, 3, 4})      # the first three of 0xb30 bytes
        self.assertTrue(60 < sum(map(bool, failed)) < 140)            # about half the cases

    def test_old_forms_unchanged(self):
        for seed in range(200):
            r = _stream(seed)
            self.assertEqual(_fail_at(seed, n=5), r.randint(1, 5) if r.random() < 0.5 else 0)
            r = _stream(seed)
            self.assertEqual(_fail_at(seed, pin=8), 8 if r.random() < 0.5 else 0)

    def test_list_picks_one_listed_index(self):
        got = [_fail_at(seed, pin=(8, 10, 12)) for seed in range(600)]
        self.assertEqual(got, [_fail_at(seed, pin=(8, 10, 12)) for seed in range(600)])   # deterministic
        self.assertEqual(set(got), {0, 8, 10, 12})
        self.assertTrue(200 < got.count(0) < 400)


class DirectionWaivers(unittest.TestCase):
    def _rows(self, text):
        with mock.patch("pathlib.Path.exists", return_value=True), \
                mock.patch("pathlib.Path.read_text", return_value=text):
            return emu.coverage_waivers(0x401000)

    def test_block_and_direction_rows(self):
        rows = self._rows("0x00401000\t0x00401010\t0x00401020\tfault\tr\td\tlead\n"
                          "0x00401000\t0x0040100a:taken\t0x00401020\tfault\tr\td\tlead\n"
                          "0x00401000\t0x0040100c:fallthrough\t0x00401020\tfault\tr\td\tlead\n")
        self.assertEqual([emu.waiver_label(w) for w in rows],
                         ["0x00401010", "0x0040100a:taken", "0x0040100c:fallthrough"])
        self.assertEqual(rows[1]["direction"], (0x40100a, True))
        cov = emu.Coverage(insns=set(), blocks=set(), branches={0x40100a: (0, 0), 0x40100c: (0, 0)})
        with mock.patch.object(emu, "coverage_waivers", return_value=rows):
            emu.check_waiver_directions(0x401000, cov)
            with self.assertRaises(ValueError):
                emu.check_waiver_directions(0x401000, emu.Coverage(insns=set(), blocks=set(),
                                                                   branches={0x40100a: (0, 0)}))

    def test_bad_direction(self):
        with self.assertRaises(ValueError):
            self._rows("0x00401000\t0x0040100a:both\t0x00401020\tfault\tr\td\tlead\n")

    def test_kind_column_and_dead_proof(self):
        rows = self._rows("0x00401000\t0x00401010\t0x00401020\tfault\tprobe reaches fault at 0x00401020\td\tlead\n"
                          "0x00401000\t0x00401030\t0x00401033\tdead\tcmp eax,0 at 0x00401033 is never equal on this path\td\tlead\n")
        self.assertEqual([w["kind"] for w in rows], ["fault", "dead"])
        for bad_kind in ("unknown", "Fault"):
            with self.assertRaisesRegex(ValueError, "kind"):
                self._rows(f"0x00401000\t0x00401010\t0x00401020\t{bad_kind}\tprobe reaches 0x00401020\td\tlead\n")
        for proof in ("dead", "no input reaches this", "0x00401033"):
            with self.assertRaisesRegex(ValueError, "proof reason"):
                self._rows(f"0x00401000\t0x00401030\t0x00401033\tdead\t{proof}\td\tlead\n")

    def test_schema_errors_are_global_not_only_for_the_named_function(self):
        with self.assertRaisesRegex(ValueError, "line 2"):
            self._rows("0x00401000\t0x00401010\t0x00401020\tfault\tprobe reaches 0x00401020\td\tlead\n"
                       "0x00402000\t0x00401010\t0x00401020\tunknown\tprobe reaches 0x00401020\td\tlead\n")

    def test_lint_reports_a_waiver_schema_error(self):
        with mock.patch.object(emu, "validate_coverage_waivers", side_effect=ValueError("bad waiver")):
            self.assertEqual(verify.lint_coverage_waivers(), ["bad waiver"])
        with mock.patch.object(emu, "validate_coverage_waivers", return_value=None):
            self.assertEqual(verify.lint_coverage_waivers(), [])

    def test_committed_table_validates(self):
        emu.validate_coverage_waivers()


if __name__ == "__main__":
    unittest.main()
