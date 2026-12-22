"""work try prints the first difference only (review 1c); the full verdict goes to a file."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from gp4re import work  # noqa: E402

MM = "mem 0x20000140: original 01 vs reconstruction 8e; ecx: original 0x1 vs reconstruction 0x2"
RES = {"overall": "fail", "attempt": 2, "cap": 8, "addr": "0x00401000", "why": "emu case 0: inputs {} -> " + MM,
       "gates": [{"gate": "emu", "status": "fail", "case": 0, "inputs": {}, "mismatch": MM,
                  "coverage": {"blocks_hit": 1, "blocks_total": 2, "branch_directions_hit": 0,
                               "branch_directions_total": 2, "missing_blocks": ["0x401005"]}}]}


class BriefTests(unittest.TestCase):
    def test_first_difference_only(self):
        out = work.render_verdict(RES, brief=True)
        self.assertIn("mem 0x20000140", out)
        self.assertNotIn("ecx: original", out)
        self.assertIn("+1 more", out)
        self.assertIn("ecx: original", work.render_verdict(RES))

    def test_stack_balance_kept_whole(self):
        first, more = work._first_diff("stack balance: original ESP delta 8 vs reconstruction 4; "
                                       "caller-owned stack memory differs")
        self.assertIn("caller-owned", first)
        self.assertEqual(more, 0)

    def test_inconclusive_why_includes_timeout_hotspots(self):
        res = {"gates": [{"gate": "emu", "status": "inconclusive", "invalid": 2, "cases": 2,
                          "invalid_reasons": {"timeout": 2},
                          "invalid_sites": {"timeout@0x00401020": 2},
                          "invalid_hotspots": {"timeout@0x00401020": "hotspot samples: fn 0x00401020~100%"}}]}
        why = work._why(res)
        self.assertIn("timeout@0x00401020", why)
        self.assertIn("hotspot samples: fn 0x00401020", why)

    def test_brief_keeps_structured_timeout_hotspots_for_the_driver(self):
        payload = {"samples": 8, "functions": [{"addr": "0x00401020", "samples": 8, "pct": 100.0}],
                   "eips": [{"addr": "0x00401020", "samples": 8, "pct": 100.0}]}
        res = {"gates": [{"gate": "emu", "status": "inconclusive", "invalid": 2, "cases": 2,
                          "invalid_sites": {"timeout@0x00401020": 2},
                          "invalid_hotspots": {"timeout@0x00401020": "hotspot samples: fn 0x00401020~100%"},
                          "invalid_hotspot_data": {"timeout@0x00401020": payload}}]}
        emu = work._brief(res)["emu"]
        self.assertEqual(emu["invalid_hotspot_data"]["timeout@0x00401020"], payload)
        self.assertEqual(emu["invalid_sites"], {"timeout@0x00401020": 2})

    def test_build_errors(self):
        log = "a.cpp(3): error C2065: x\nnoise\nb.cpp(9): error C2143: y\n"
        self.assertEqual(work._build_errors(log).count("error"), 2)


if __name__ == "__main__":
    unittest.main()
