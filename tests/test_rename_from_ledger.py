"""tools/rename_from_ledger.py (gp4decomp-import step 3): renames, the credit line once, skips."""
import sys
import unittest
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(REPO / "tools"))
import phase6_apply as P  # noqa: E402
import rename_from_ledger as R  # noqa: E402

SRC = """#include <gp4/gp4.h>

// FUNCTION: GP4 0x{a:08x}
// Calls FUN_00402000 and reads DAT_00600000.
void __cdecl {old}(gp4::Regs* r) {{
    r->eax = GP4_GLOBAL(uint32_t, 0x00600000);
}}
GP4_IMPL(0x{a:08x}, {old}, "regs() -> (eax)")
"""
IMP = {"conf": "provisional", "kind": "func", "imported": True}
NAMES = {
    0x401000: dict(IMP, name="Math_First"),
    0x401100: dict(IMP, name="Math_Second"),
    0x401200: {"name": "Ours_Third", "conf": "confirmed", "kind": "func", "imported": False},
    0x402000: dict(IMP, name="Callee_Named"),
    0x600000: dict(IMP, name="g_nTable", kind="global"),
}


class Rename(unittest.TestCase):
    def run_one(self, a, old):
        text = SRC.format(a=a, old=old)
        rows, skipped = R.plan_file(f"src/gp4/c/0040/{a:08x}.cpp", text, NAMES, set())
        return P.apply_rows(text, rows), rows, skipped

    def test_three_functions(self):
        out1, rows1, _ = self.run_one(0x401000, "FUN_00401000")
        out2, _, _ = self.run_one(0x401100, "Old_Provisional")
        out3, _, _ = self.run_one(0x401200, "FUN_00401200")
        for out, nm in ((out1, "Math_First"), (out2, "Math_Second"), (out3, "Ours_Third")):
            self.assertIn(f"void __cdecl {nm}(gp4::Regs* r)", out)
            self.assertIn(f"GP4_IMPL(0x", out)
            self.assertIn("Calls Callee_Named and reads g_nTable.", out)       # callee and global renames
            self.assertEqual(out.count("// Globals named from gp4-decomp by deoka31"), 1)
        self.assertEqual(out1.count(R.CREDIT), 1)
        self.assertEqual(out2.count(R.CREDIT), 1)
        self.assertEqual(out3.count(R.CREDIT), 0)                                # our own name: no credit
        lines = out1.split("\n")
        self.assertEqual(lines[lines.index(R.CREDIT) + 2], "// FUNCTION: GP4 0x00401000")
        self.assertIn("callee", {x for r in rows1 for x in r["rule"].split("+")})
        again, _ = R.plan_file("x.cpp", out1, NAMES, set())                      # idempotent
        self.assertEqual(again, [])

    def test_skips_a_name_already_in_the_file(self):
        text = SRC.format(a=0x401000, old="FUN_00401000") + "// g_nTable\n"
        _, skipped = R.plan_file("x.cpp", text, NAMES, set())
        self.assertTrue(any("DAT_00600000 -> g_nTable: already a token" in s for s in skipped))


if __name__ == "__main__":
    unittest.main()
