"""Unit tests for tools/phase6_merge_judgement.py."""
from __future__ import annotations

import re
import sqlite3
import sys
import tempfile
import unittest
from pathlib import Path

from gp4re.paths import REPO

sys.path.insert(0, str(REPO / "tools"))
import phase6_merge_judgement as merge  # noqa: E402
import phase6_apply  # noqa: E402

FIELDS = ("addr", "file", "line", "old", "new", "rule", "evidence")


def row(addr: int, file: str, line: int, old: str, new: str, rule: str = "struct",
        evidence: str = "ev", risk: str | None = None) -> dict:
    out = {"addr": f"{addr:#x}", "file": file, "line": str(line), "old": old, "new": new,
           "rule": rule, "evidence": evidence}
    if risk is not None:
        out["risk"] = risk
    return out


class MergeRowsTests(unittest.TestCase):
    def test_judgement_supersedes_same_line_and_keeps_other_rows(self):
        base = [
            row(0x1000, "src/a.cpp", 2, "impl old", "impl new", "impl", "base impl"),
            row(0x1000, "src/a.cpp", 5, "field old", "field new", "field", "base field"),
        ]
        judgement = [
            row(0x1000, "src/a.cpp", 2, "impl old", "impl+type new", "struct", "judge ev",
                "identical by construction"),
        ]
        out, stats = merge.merge_rows(base, judgement)
        self.assertEqual(stats["superseded"], 1)
        self.assertEqual(stats["added"], 0)
        self.assertEqual(len(out), 2)
        by_line = {int(r["line"]): r for r in out}
        self.assertEqual(by_line[2]["new"], "impl+type new")
        self.assertIn("phase6-judgement risk: identical by construction", by_line[2]["evidence"])
        self.assertEqual(by_line[5]["new"], "field new")

    def test_new_judgement_rows_are_sorted_with_base_rows(self):
        base = [row(0x1000, "src/a.cpp", 8, "z", "Z")]
        judgement = [
            row(0x1000, "src/a.cpp", 2, "a", "A", risk="identical"),
            row(0x1000, "src/a.cpp", 4, "b", "B", risk="identical"),
        ]
        out, stats = merge.merge_rows(base, judgement)
        self.assertEqual([int(r["line"]) for r in out], [2, 4, 8])
        self.assertEqual(stats["added"], 2)

    def test_header_rows_are_not_merged(self):
        judgement = [row(0x1000, "include/gp4/types/T.h", 3, "old", "new", "header-correct",
                         risk="header change")]
        out, stats = merge.merge_rows([], judgement)
        self.assertEqual(out, [])
        self.assertEqual(stats["header_rows_skipped"], 1)
        self.assertEqual(stats["judgement_rows"], 0)

    def test_only_filter(self):
        judgement = [
            row(0x1000, "src/a.cpp", 2, "a", "A", risk="identical"),
            row(0x2000, "src/b.cpp", 2, "b", "B", risk="identical"),
        ]
        out, stats = merge.merge_rows([], judgement, only={0x2000})
        self.assertEqual([r["addr"] for r in out], ["0x2000"])
        self.assertEqual(stats["judgement_rows"], 1)

    def test_merge_is_idempotent(self):
        base = [row(0x1000, "src/a.cpp", 2, "a", "old")]
        judgement = [row(0x1000, "src/a.cpp", 2, "a", "A", risk="identical")]
        once, first = merge.merge_rows(base, judgement)
        twice, second = merge.merge_rows(once, judgement)
        self.assertEqual(once, twice)
        self.assertEqual(first["superseded"], 1)
        self.assertEqual(second["already_merged"], 1)
        self.assertEqual(second["superseded"], 0)

    def test_duplicate_judgement_line_rejected(self):
        judgement = [
            row(0x1000, "src/a.cpp", 2, "a", "A", risk="identical"),
            row(0x1001, "src/a.cpp", 2, "a", "B", risk="identical"),
        ]
        with self.assertRaises(ValueError):
            merge.merge_rows([], judgement)


class CliTests(unittest.TestCase):
    def test_dry_run_does_not_write_and_write_updates_output(self):
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            subs = root / "subs.tsv"
            judge = root / "judge.tsv"
            out = root / "out.tsv"
            subs.write_text("addr\tfile\tline\told\tnew\trule\tevidence\n"
                            "0x1000\tsrc/a.cpp\t2\ta\told\timpl\tbase\n", encoding="utf-8")
            judge.write_text("addr\tfile\tline\told\tnew\trule\tevidence\trisk\n"
                             "0x1000\tsrc/a.cpp\t2\ta\tA\tstruct\tjudge\tidentical\n",
                             encoding="utf-8")
            before = subs.read_text(encoding="utf-8")
            rc = merge.main(["--substitutions", str(subs), "--judgement", str(judge),
                             "--out", str(out)])
            self.assertEqual(rc, 0)
            self.assertEqual(subs.read_text(encoding="utf-8"), before)
            self.assertFalse(out.exists())
            rc = merge.main(["--substitutions", str(subs), "--judgement", str(judge),
                             "--out", str(out), "--write"])
            self.assertEqual(rc, 0)
            text = out.read_text(encoding="utf-8")
            self.assertIn("\tA\tstruct\tjudge; phase6-judgement risk: identical\n", text)


ITEM23 = {0x00448e40, 0x00448fd0, 0x005a7b40, 0x005a7e50, 0x005b3b80, 0x005b7d80,
          0x005b9640, 0x005b96d0, 0x005bd350, 0x005bd540, 0x005cad60, 0x005cae50,
          0x005cb080, 0x005cb150, 0x005cb440, 0x005cb940, 0x005cb970}
ITEM43_BATCH1 = {0x0040489c, 0x00409416, 0x00409754, 0x0040f175, 0x0040f19d,
                 0x00405e19, 0x0040cee7}
ITEM45_MERGED = {
    0x00411109, 0x00412bd1, 0x00413666, 0x004161fb, 0x004165c9, 0x004168fd,
    0x0041af84, 0x0041afb1, 0x0041bb36, 0x0041d22c, 0x0041e156, 0x0041e49e,
    0x00426031, 0x00426261, 0x00426a66, 0x004289d0, 0x00429c7f, 0x00431018,
    0x004320b2, 0x004322a6, 0x00433d52, 0x00434930, 0x00435893, 0x00435a4e,
    0x0043883d, 0x0043c6fb, 0x0044e6f0, 0x00459810, 0x00459830, 0x00459880,
    0x00459990, 0x0045a070, 0x0045a090, 0x0045a0e0, 0x0045afb0, 0x0045afc0,
    0x0045afe0, 0x0045c120, 0x0045df90, 0x0045e0a0, 0x004cb7d0, 0x004d2b80,
    0x004d3940, 0x004d3c50, 0x004d3cf0, 0x004d3d60, 0x004d4800, 0x004d4ec0,
    0x004d4f20, 0x004d4f80, 0x004d6460, 0x004d87e0, 0x00553a5e, 0x005b2210,
    0x005b2280, 0x005b4290, 0x005cb460, 0x005d4150,
}


class Item23IntegrationTests(unittest.TestCase):
    def test_merged_rows_generate_candidates_that_pass_readability(self):
        """The 17 lane-A item-23 files lose every readability failure after regeneration.

        The connection is a minimal in-memory ledger: names come from progress/symbols.txt and
        functions are present only so clusters can tie vtable methods (notably 0x005b3b80).
        """
        from gp4re import clusters, readability

        subs = REPO / "docs" / "types" / "phase6-substitutions.tsv"
        if not subs.exists():
            self.skipTest("phase6-substitutions.tsv not present")
        with tempfile.TemporaryDirectory() as td:
            outdir = Path(td) / "candidates"
            rows = merge.read_tsv(subs)
            if {int(r["addr"], 16) for r in rows} & ITEM23 != ITEM23:
                self.skipTest("item-23 rows have left phase6-substitutions.tsv after re-acceptance")
            res = phase6_apply.generate(subs, REPO, outdir, check_lint=True, only=ITEM23)
            self.assertEqual(res["failed"], 0, res["errors"])
            self.assertEqual(res["written"] + len(res["already_applied"]), len(ITEM23))

            con = sqlite3.connect(":memory:")
            con.execute("CREATE TABLE names(addr INTEGER, name TEXT)")
            con.execute("CREATE TABLE func_imports(import TEXT)")
            con.execute("CREATE TABLE func_globals(addr INTEGER, gaddr INTEGER)")
            con.execute("CREATE TABLE functions(addr INTEGER, size INTEGER)")
            for line in (REPO / "progress" / "symbols.txt").read_text(encoding="utf-8").splitlines():
                parts = line.split()
                if parts and not line.startswith("#") and int(parts[0], 16) in ITEM23:
                    con.execute("INSERT INTO names(addr, name) VALUES (?, ?)", (int(parts[0], 16), parts[1]))
            con.executemany("INSERT INTO functions(addr, size) VALUES (?, 32)", [(a,) for a in ITEM23])

            built = clusters.build(con)
            real_build = clusters.build
            clusters.build = lambda _con, *a, **k: built
            try:
                failures = {}
                for addr in sorted(ITEM23):
                    h = f"{addr:08x}"
                    cand = outdir / h / "cand.cpp"
                    if not cand.exists():
                        matches = sorted((REPO / "src" / "gp4").glob(f"*/{h[:4]}/{h}.cpp"))
                        self.assertEqual(len(matches), 1, f"accepted source for {addr:#x}")
                        cand = matches[0]
                    probs = readability.check(con, addr, cand.read_text(encoding="utf-8"))
                    if probs:
                        failures[f"{addr:#x}"] = probs
            finally:
                clusters.build = real_build
                con.close()
            self.assertEqual(failures, {})


class Item43Batch1IntegrationTests(unittest.TestCase):
    def test_merged_rows_generate_candidates_that_pass_readability_after_rename(self):
        """The seven item-43 batch-1 fallback files lose the per-file Unknown structs.

        The normal item-43 route runs rename_from_ledger before phase6_apply. These judgement rows
        deliberately cover only the type substitution, so the test applies the ledger's own name in
        memory before the readability check.
        """
        from gp4re import clusters, readability

        subs = REPO / "docs" / "types" / "phase6-substitutions.tsv"
        if not subs.exists():
            self.skipTest("phase6-substitutions.tsv not present")
        rows = merge.read_tsv(subs)
        if {int(r["addr"], 16) for r in rows} & ITEM43_BATCH1 != ITEM43_BATCH1:
            self.skipTest("item-43 batch-1 rows have left phase6-substitutions.tsv after re-acceptance")
        with tempfile.TemporaryDirectory() as td:
            outdir = Path(td) / "candidates"
            res = phase6_apply.generate(subs, REPO, outdir, check_lint=True, only=ITEM43_BATCH1)
            self.assertEqual(res["failed"], 0, res["errors"])
            self.assertEqual(res["written"] + len(res["already_applied"]), len(ITEM43_BATCH1))

            names = {}
            for line in (REPO / "progress" / "symbols.txt").read_text(encoding="utf-8").splitlines():
                parts = line.split()
                if parts and not line.startswith("#") and int(parts[0], 16) in ITEM43_BATCH1:
                    names[int(parts[0], 16)] = parts[1]
            con = sqlite3.connect(":memory:")
            con.execute("CREATE TABLE names(addr INTEGER, name TEXT)")
            con.execute("CREATE TABLE func_imports(import TEXT)")
            con.execute("CREATE TABLE func_globals(addr INTEGER, gaddr INTEGER)")
            con.execute("CREATE TABLE functions(addr INTEGER, size INTEGER)")
            con.executemany("INSERT INTO names(addr, name) VALUES (?, ?)", names.items())
            con.executemany("INSERT INTO functions(addr, size) VALUES (?, 32)", [(a,) for a in ITEM43_BATCH1])

            built = clusters.build(con)
            real_build = clusters.build
            clusters.build = lambda _con, *a, **k: built
            try:
                failures = {}
                for addr in sorted(ITEM43_BATCH1):
                    cand = outdir / f"{addr:08x}" / "cand.cpp"
                    if not cand.exists():
                        h = f"{addr:08x}"
                        matches = sorted((REPO / "src" / "gp4").glob(f"*/{h[:4]}/{h}.cpp"))
                        self.assertEqual(len(matches), 1, f"accepted source for {addr:#x}")
                        cand = matches[0]
                    text = cand.read_text(encoding="utf-8")
                    if addr in names:
                        text = re.sub(rf"\bFUN_{addr:08x}\b", names[addr], text)
                    probs = readability.check(con, addr, text)
                    if probs:
                        failures[f"{addr:#x}"] = probs
            finally:
                clusters.build = real_build
                con.close()
            self.assertEqual(failures, {})


class RealTsvTests(unittest.TestCase):
    def test_real_merge_is_idempotent_for_item23_files(self):
        subs = REPO / "docs" / "types" / "phase6-substitutions.tsv"
        judge = REPO / "docs" / "types" / "phase6-judgement.tsv"
        if not subs.exists() or not judge.exists():
            self.skipTest("phase-6 TSVs not present")
        selected = {0x00448e40, 0x00448fd0, 0x005a7b40, 0x005a7e50, 0x005b3b80, 0x005b7d80,
                    0x005b9640, 0x005b96d0, 0x005bd350, 0x005bd540, 0x005cad60, 0x005cae50,
                    0x005cb080, 0x005cb150, 0x005cb440, 0x005cb940, 0x005cb970}
        rows, stats = merge.merge_rows(merge.read_tsv(subs), merge.read_tsv(judge), only=selected)
        rows2, stats2 = merge.merge_rows(rows, merge.read_tsv(judge), only=selected)
        self.assertEqual(rows, rows2)
        self.assertEqual(stats2["superseded"], 0)
        self.assertEqual(stats2["added"], 0)
        self.assertGreater(stats["judgement_rows"], 0)

    def test_real_merge_is_idempotent_for_item43_batch1_files(self):
        subs = REPO / "docs" / "types" / "phase6-substitutions.tsv"
        judge = REPO / "docs" / "types" / "phase6-judgement.tsv"
        if not subs.exists() or not judge.exists():
            self.skipTest("phase-6 TSVs not present")
        rows, stats = merge.merge_rows(merge.read_tsv(subs), merge.read_tsv(judge), only=ITEM43_BATCH1)
        rows2, stats2 = merge.merge_rows(rows, merge.read_tsv(judge), only=ITEM43_BATCH1)
        self.assertEqual(rows, rows2)
        self.assertEqual(stats2["superseded"], 0)
        self.assertEqual(stats2["added"], 0)
        self.assertEqual(stats["judgement_rows"], 96)

    def test_real_merge_is_idempotent_for_item45_files(self):
        """The 58 object-identical item-45 fallback files stay merged as one batch.

        0x004d2980 is deliberately outside the set: its judgement rows compile to the same
        stores in a different order, so it needs a lead/gate decision rather than a blind merge.
        """
        subs = REPO / "docs" / "types" / "phase6-substitutions.tsv"
        judge = REPO / "docs" / "types" / "phase6-judgement.tsv"
        if not subs.exists() or not judge.exists():
            self.skipTest("phase-6 TSVs not present")
        if {int(r["addr"], 16) for r in merge.read_tsv(subs)} & ITEM45_MERGED != ITEM45_MERGED:
            self.skipTest("item-45 rows have left phase6-substitutions.tsv after re-acceptance")
        rows, stats = merge.merge_rows(merge.read_tsv(subs), merge.read_tsv(judge), only=ITEM45_MERGED)
        rows2, stats2 = merge.merge_rows(rows, merge.read_tsv(judge), only=ITEM45_MERGED)
        self.assertEqual(rows, rows2)
        self.assertEqual(stats["judgement_rows"], 1167)
        self.assertEqual(stats2["already_merged"], 1167)
        self.assertEqual(stats2["superseded"], 0)
        self.assertEqual(stats2["added"], 0)


if __name__ == "__main__":
    unittest.main()
