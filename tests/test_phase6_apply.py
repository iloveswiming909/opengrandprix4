"""Phase 6 substitution apply: tools/phase6_apply.py turns docs/types/phase6-substitutions.tsv
into one lint-checked cand.cpp per function under build/phase6/candidates/."""
from __future__ import annotations

import json
import sys
import tempfile
import unittest
from pathlib import Path

from gp4re.paths import REPO

sys.path.insert(0, str(REPO / "tools"))
import phase6_apply  # noqa: E402

SRC = """// FUNCTION: GP4 0x00405e45
#include <gp4/gp4.h>
struct Unknown_00405e45 {
    uint8_t pad[4];
};
GP4_IMPL(0x00405e45)
int f_00405e45(struct Unknown_00405e45 *s) {
    return s->pad[0];
}
"""


def esc(s: str) -> str:
    return s.replace("\\", "\\\\").replace("\t", "\\t").replace("\n", "\\n")


def tsv_text(rows: list[tuple]) -> str:
    out = ["addr\tfile\tline\told\tnew\trule\tevidence"]
    for addr, f, line, old, new, rule in rows:
        out.append(f"{addr:#x}\t{f}\t{line}\t{esc(old)}\t{esc(new)}\t{rule}\tx")
    return "\n".join(out) + "\n"


class UnescTests(unittest.TestCase):
    def test_escapes(self):
        self.assertEqual(phase6_apply.unesc(r"a\nb"), "a\nb")
        self.assertEqual(phase6_apply.unesc(r"a\tb"), "a\tb")
        self.assertEqual(phase6_apply.unesc(r"a\\b"), "a\\b")
        self.assertEqual(phase6_apply.unesc("plain"), "plain")

    def test_unknown_escape_raises(self):
        with self.assertRaises(ValueError):
            phase6_apply.unesc(r"a\qb")


class ApplyRowsTests(unittest.TestCase):
    def row(self, line, old, new, rule="struct"):
        return {"line": str(line), "old": esc(old), "new": esc(new), "rule": rule}

    def test_single_replacement(self):
        out = phase6_apply.apply_rows("a\nb\nc\n", [self.row(2, "b", "B")])
        self.assertEqual(out, "a\nB\nc\n")

    def test_multiline_new(self):
        out = phase6_apply.apply_rows("a\nb\nc\n", [self.row(2, "b", "x\ny")])
        self.assertEqual(out, "a\nx\ny\nc\n")

    def test_delete_line(self):
        out = phase6_apply.apply_rows("a\nb\nc\n", [self.row(2, "b", "")])
        self.assertEqual(out, "a\nc\n")

    def test_mismatch_raises(self):
        with self.assertRaises(ValueError):
            phase6_apply.apply_rows("a\nb\nc\n", [self.row(2, "zzz", "B")])

    def test_duplicate_line_raises(self):
        with self.assertRaises(ValueError):
            phase6_apply.apply_rows("a\nb\n", [self.row(2, "b", "B"), self.row(2, "b", "C")])

    def test_out_of_range_raises(self):
        with self.assertRaises(ValueError):
            phase6_apply.apply_rows("a\n", [self.row(5, "a", "b")])
        with self.assertRaises(ValueError):
            phase6_apply.apply_rows("a\n", [self.row(0, "a", "b")])

    def test_crlf_input(self):
        out = phase6_apply.apply_rows("a\r\nb\r\n", [self.row(2, "b", "B")])
        self.assertEqual(out, "a\nB\n")


class GenerateTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        rel = self.root / "src" / "gp4" / "c" / "0040"
        rel.mkdir(parents=True)
        (rel / "00405e45.cpp").write_text(SRC, encoding="utf-8")
        self.rel = "src/gp4/c/0040/00405e45.cpp"
        rows = [
            (0x00405e45, self.rel, 3, "struct Unknown_00405e45 {", "", "struct"),
            (0x00405e45, self.rel, 7, "int f_00405e45(struct Unknown_00405e45 *s) {",
             "int f_00405e45(TrackSector *s) {", "field"),
        ]
        self.tsv = self.root / "subs.tsv"
        self.tsv.write_text(tsv_text(rows), encoding="utf-8")
        self.out = self.root / "out"

    def tearDown(self):
        self.tmp.cleanup()

    def cand_text(self) -> str:
        return (self.out / "00405e45" / "cand.cpp").read_text(encoding="utf-8")

    def test_write_and_manifest(self):
        res = phase6_apply.generate(self.tsv, self.root, self.out)
        self.assertEqual(res["failed"], 0, res["errors"])
        self.assertEqual(res["written"], 1)
        cand = self.cand_text()
        self.assertIn("int f_00405e45(TrackSector *s) {", cand)
        self.assertNotIn("struct Unknown_00405e45 {", cand)
        self.assertIn("uint8_t pad[4];", cand)                # only line 3 deleted, not the body
        manifest = json.loads((self.out / "manifest.json").read_text(encoding="utf-8"))
        self.assertEqual(manifest["rows"], 2)
        self.assertEqual(manifest["entries"][0]["addr"], "0x00405e45")
        self.assertEqual(manifest["entries"][0]["rules"], ["field", "struct"])

    def test_dry_run_writes_nothing(self):
        res = phase6_apply.generate(self.tsv, self.root, self.out, dry_run=True)
        self.assertEqual(res["failed"], 0, res["errors"])
        self.assertEqual(res["written"], 0)
        self.assertFalse(self.out.exists())

    def test_only_filter(self):
        res = phase6_apply.generate(self.tsv, self.root, self.out, only={0x12345678})
        self.assertEqual(res["files"], 0)
        self.assertFalse((self.out / "00405e45").exists())
        self.assertEqual(json.loads((self.out / "manifest.json").read_text())["entries"], [])

    def test_rule_filter(self):
        res = phase6_apply.generate(self.tsv, self.root, self.out, rules={"field"})
        self.assertEqual(res["failed"], 0, res["errors"])
        cand = self.cand_text()
        self.assertIn("int f_00405e45(TrackSector *s) {", cand)
        self.assertIn("struct Unknown_00405e45 {", cand)      # struct-rule row skipped

    def test_mismatch_fails_file(self):
        self.tsv.write_text(tsv_text([(0x00405e45, self.rel, 3, "nonsense", "", "struct")]),
                            encoding="utf-8")
        res = phase6_apply.generate(self.tsv, self.root, self.out)
        self.assertEqual(res["failed"], 1)
        self.assertTrue(res["errors"])

    def test_lint_failure_recorded(self):
        self.tsv.write_text(tsv_text(
            [(0x00405e45, self.rel, 7, "int f_00405e45(struct Unknown_00405e45 *s) {",
              "GP4_IMPL(0x00409793)\nint f(void) {", "impl")]), encoding="utf-8")
        res = phase6_apply.generate(self.tsv, self.root, self.out)
        self.assertEqual(res["failed"], 1)
        self.assertIn("lint", res["errors"][0])


class AlreadyAppliedTests(unittest.TestCase):
    def row(self, line, old, new):
        return {"line": str(line), "old": esc(old), "new": esc(new), "rule": "struct"}

    def test_applied_file_is_recognised(self):
        rows = [self.row(2, "b", "B"), self.row(3, "c", "x\ny")]
        self.assertTrue(phase6_apply.already_applied("a\nB\nx\ny\n", rows))

    def test_untouched_file_is_not(self):
        self.assertFalse(phase6_apply.already_applied("a\nb\nc\n", [self.row(2, "b", "B")]))

    def test_impl_row_with_a_later_spec_counts_as_applied(self):
        rows = [self.row(2, 'GP4_IMPL(0x00401000, FUN_00401000, "cdecl() -> i32")',
                         'GP4_IMPL(0x00401000, Name, "cdecl() -> i32")')]
        self.assertTrue(phase6_apply.already_applied('a\nGP4_IMPL(0x00401000, Name, "cdecl(u32) -> i32")\n', rows))
        self.assertFalse(phase6_apply.already_applied('a\nGP4_IMPL(0x00401000, Other, "cdecl() -> i32")\n', rows))

    def test_half_applied_file_is_not(self):
        rows = [self.row(2, "b", "B"), self.row(3, "c", "C")]
        self.assertFalse(phase6_apply.already_applied("a\nB\nc\n", rows))


class RealTsvTests(unittest.TestCase):
    def test_real_substitutions_apply_cleanly(self):
        tsv = REPO / "docs" / "types" / "phase6-substitutions.tsv"
        if not tsv.exists():
            self.skipTest("phase6-substitutions.tsv not present")
        res = phase6_apply.generate(tsv, REPO, REPO / "build" / "phase6" / "candidates",
                                    dry_run=True, check_lint=True)
        # the TSV is rewritten by later laptop passes (L9: 143 files, L11: 54) and files leave it as they
        # are re-accepted, so no fixed count: every row applies, or its file already carries it
        self.assertGreater(res["files"], 0)
        self.assertEqual(res["failed"], 0, res["errors"][:10])
        self.assertEqual(res["errors"], [])
        self.assertEqual(res["files"], len(res["entries"]) + len(res["already_applied"]))


if __name__ == "__main__":
    unittest.main()
