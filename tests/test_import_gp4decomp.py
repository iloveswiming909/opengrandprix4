"""tools/import_gp4decomp.py on a small synthetic clone: approval rules, notes parsing, outputs."""
import csv
import io
import json
import sys
import tempfile
import unittest
from contextlib import redirect_stdout
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(REPO / "tools"))
import import_gp4decomp as I  # noqa: E402

ASM = """\
; ----------------------------------------------------------------------
; FUNCTION: GP4 0x00401000
;
; Math_ISqrt32_EAX                                      [95 %]
;   EAX = integer square root of EAX.
; ----------------------------------------------------------------------
Math_ISqrt32_EAX:
        ret                                                 ; 00401000  c3
; ----------------------------------------------------------------------
; FUNCTION: GP4 0x00401010
;
; Car_Guess_Something                                   [50 %]
;   Not sure.
; ----------------------------------------------------------------------
; FUNCTION: GP4 0x00401050
;
; TrackCfg_UnpackBlock                                  [80 %]
;   Spreads the track block over globals.
; ----------------------------------------------------------------------
"""


class Import(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        t = Path(self.tmp.name)
        self.src, self.root = t / "ext", t / "repo"
        (self.src / "symbols").mkdir(parents=True)
        (self.src / "src" / "asm").mkdir(parents=True)
        (self.src / "src" / "asm" / "m.asm").write_text(ASM)
        (self.src / "symbols" / "functions.csv").write_text(
            "address,name,origin,xrefs\n0x00401000,Math_ISqrt32_EAX,game,1\n0x00401010,Car_Guess_Something,game,1\n"
            "0x00401020,Sim_StepWorld,game,1\n0x00401030,lowerCaseName,game,1\n0x00401040,Menu_Loop_NoReturn,game,1\n"
            "0x005daabc,__ftol,game,1\n0x00401005,Dead_LoneRet,game,0\n0x00401050,TrackCfg_UnpackBlock,game,1\n"
            "0x00401060,D3DEngine_Constructor,game,1\n0x00401070,Their_GuessName,game,1\n")
        (self.src / "symbols" / "globals.csv").write_text(
            "address,name,ghidra_type,xrefs\n0x0066fef0,g_abCarArray,GP4_Car[22],10\n0x00600000,arrTeamNames,char[11],1\n")
        (self.root / "progress").mkdir(parents=True)
        (self.root / "progress" / "functions.tsv").write_text(
            "addr\tend\tsize\tkind\tregion\n" + "".join(
                f"0x{a:08x}\t0\t16\t{k}\t{r}\n" for a, k, r in [
                    (0x401000, "game", "R1-asm-core"), (0x401010, "game", "R1-asm-core"),
                    (0x401020, "game", "R1-asm-core"), (0x401030, "game", "R1-asm-core"),
                    (0x401040, "compiler", "R3-c-legacy"), (0x5daabc, "game", "R6-crt"),
                    (0x401050, "game", "R1-asm-core"), (0x401060, "game", "R2-cpp-renderer"),
                    (0x401070, "game", "R1-asm-core")]))
        (self.root / "progress" / "symbols.txt").write_text(
            "# addr name kind conf type\n0x00401000 FUN_00401000 func provisional\n0x00401020 Sim_Tick func confirmed\n"
            "0x00600000 arrTeamNames global confirmed\n0x00401050 Flags_Imul func provisional\n"
            "0x00401060 Class_005f04b8_Constructor func provisional\n0x00401070 Ours_Behaviour func provisional\n")
        (self.root / "progress" / "ledger.txt").write_text(
            "# addr state src\n0x00401000 accepted x\n0x00401040 excluded\n0x005daabc excluded\n")

    def tearDown(self):
        self.tmp.cleanup()

    def rows(self, name):
        with open(self.root / "docs" / "naming" / name, encoding="utf-8") as fh:
            return {r["addr"]: r for r in csv.DictReader(fh, delimiter="\t")}

    def test_rules(self):
        out = io.StringIO()
        with redirect_stdout(out):
            self.assertEqual(I.main(["--src", str(self.src), "--root", str(self.root)]), 0)
        summary = json.loads(out.getvalue())
        f = self.rows("gp4decomp-functions.tsv")
        self.assertEqual(f["0x00401000"]["approve"], "y")                    # FUN_ here: take theirs
        self.assertIn("[95 %] in src/asm/m.asm", f["0x00401000"]["evidence"])
        self.assertIn("deoka31", f["0x00401000"]["evidence"])               # credit travels with every name
        self.assertIn("github.com/deoka31/gp4-decomp", f["0x00401000"]["evidence"])
        self.assertEqual(f["0x00401010"]["note"], "confidence 50 % under 60 %")
        self.assertTrue(f["0x00401020"]["note"].startswith("clash"))          # Sim_Tick stays for the lead
        self.assertIn("confirmed: keep ours", f["0x00401020"]["note"])
        self.assertEqual(f["0x00401050"]["approve"], "y")                    # step 2: their 80 % note wins
        self.assertTrue(f["0x00401050"]["note"].startswith("replaces our provisional Flags_Imul:"))
        self.assertEqual(f["0x00401060"]["approve"], "y")                    # ours is a placeholder
        self.assertIn("placeholder", f["0x00401060"]["note"])
        self.assertEqual(f["0x00401070"]["approve"], "n")                    # no strong note: keep ours
        self.assertIn("keep ours", f["0x00401070"]["note"])
        self.assertEqual(f["0x00401030"]["note"], "name style")
        self.assertTrue(f["0x00401040"]["note"].startswith("excluded here"))  # game region, game-style name
        self.assertTrue(f["0x005daabc"]["note"].startswith("library or excluded"))
        self.assertEqual(f["0x00401005"]["note"], "not a function start here")
        self.assertEqual(summary["recheck_exclusions"], ["0x00401040"])
        g = self.rows("gp4decomp-globals.tsv")
        self.assertEqual((g["0x0066fef0"]["approve"], g["0x0066fef0"]["kind"]), ("y", "global"))
        self.assertEqual(g["0x00600000"]["note"], "same name already")
        notes = [json.loads(x) for x in (self.root / "analysis" / "gp4decomp" / "notes.jsonl").read_text().splitlines()]
        self.assertEqual(notes[0], {"addr": "0x00401000", "name": "Math_ISqrt32_EAX", "conf": 95,
                                    "file": "src/asm/m.asm", "text": "EAX = integer square root of EAX."})

    def test_replace_provisional(self):
        import contextlib
        import sqlite3
        import name_batch as NB
        con = sqlite3.connect(":memory:")
        con.execute("CREATE TABLE names(addr, name, kind, type, conf, source, evidence, ts)")
        con.execute("CREATE TABLE names_proposed(addr, name, type, agent, evidence, ts, resolved DEFAULT 0)")
        con.execute("INSERT INTO names VALUES(1, 'Flags_Imul', 'func', NULL, 'provisional', 'w', 'old ev', 0)")
        con.execute("INSERT INTO names VALUES(2, 'Sim_Tick', 'func', NULL, 'confirmed', 'lead', 'gp4pp', 0)")

        class D:
            @staticmethod
            @contextlib.contextmanager
            def tx(c):
                yield
                c.commit()
        self.assertEqual(NB.replace_provisional(con, D, 1, "Flags_Imul", "TrackCfg_UnpackBlock", "func", "deoka31"),
                         "replaced Flags_Imul")
        name, conf, ev = con.execute("SELECT name, conf, evidence FROM names WHERE addr=1").fetchone()
        self.assertEqual((name, conf), ("TrackCfg_UnpackBlock", "provisional"))
        self.assertIn("deoka31", ev)
        self.assertIn("replaced provisional Flags_Imul (its evidence: old ev)", ev)
        self.assertTrue(NB.replace_provisional(con, D, 2, "Sim_Tick", "Sim_StepWorld", "func", "x").startswith("skipped"))
        self.assertEqual(con.execute("SELECT name FROM names WHERE addr=2").fetchone()[0], "Sim_Tick")

    def test_missing_clone(self):
        self.assertEqual(I.main(["--src", str(self.root / "nope"), "--root", str(self.root)]), 2)


if __name__ == "__main__":
    unittest.main()
