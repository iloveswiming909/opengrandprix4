"""tools/m3_telemetry.py: the hooks-off vs hooks-on telemetry diff (M3) and the watch list."""
import importlib.util
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
spec = importlib.util.spec_from_file_location("m3_telemetry", ROOT / "tools" / "m3_telemetry.py")
m3 = importlib.util.module_from_spec(spec)
spec.loader.exec_module(m3)

HEAD = "tick,ms,qpc_us,tid,fpucw,fpusw,mxcsr,mark,step,c00_posX,c00_speed\n"


def log(d: Path, name: str, rows: list[str]) -> Path:
    p = d / name
    p.write_text(HEAD + "".join(r + "\n" for r in rows))
    return p


class DiffTests(unittest.TestCase):
    def test_equal_runs_with_different_timing_are_an_empty_diff(self):
        with tempfile.TemporaryDirectory() as d:
            d = Path(d)
            a = log(d, "a.csv", ["1,100,5,7,0x037f,0x0000,0x1f80,0,10,5,3", "2,110,6,7,0x037f,0x0000,0x1f80,0,11,6,3"])
            b = log(d, "b.csv", ["1,900,9,8,0x037f,0x0000,0x1f80,1,10,5,3", "2,990,9,8,0x037f,0x0000,0x1f80,1,11,6,3"])
            self.assertEqual(m3.diff(a, b), 0)

    def test_first_divergence_is_reported_by_sim_step(self):
        with tempfile.TemporaryDirectory() as d:
            d = Path(d)
            # B samples step 10 twice (a repeated tick): only the first sample of a step counts
            a = log(d, "a.csv", ["1,0,0,0,0x037f,0,0,0,10,5,3", "2,0,0,0,0x037f,0,0,0,11,6,3",
                                 "3,0,0,0,0x037f,0,0,0,12,7,3"])
            b = log(d, "b.csv", ["1,0,0,0,0x037f,0,0,0,10,5,3", "2,0,0,0,0x037f,0,0,0,10,9,9",
                                 "3,0,0,0,0x037f,0,0,0,11,6,4", "4,0,0,0,0x037f,0,0,0,12,7,3"])
            self.assertEqual(m3.diff(a, b), 1)

    def test_different_watch_lists_are_refused(self):
        with tempfile.TemporaryDirectory() as d:
            d = Path(d)
            a = log(d, "a.csv", ["1,0,0,0,0,0,0,0,10,5,3"])
            b = d / "b.csv"
            b.write_text("tick,ms,qpc_us,tid,fpucw,fpusw,mxcsr,mark,step,c00_posY\n1,0,0,0,0,0,0,0,10,5\n")
            self.assertEqual(m3.diff(a, b), 2)


class WatchTests(unittest.TestCase):
    def test_default_fields_come_from_the_adopted_header(self):
        names = {n for n, _t, _o in m3.fields(False)}
        self.assertIn("posX", names)
        self.assertIn("engineRPM", names)
        offs = {n: o for n, _t, o in m3.fields(False)}
        self.assertEqual(offs["posX"], 0)
        self.assertEqual(offs["speed"], 0x98)


if __name__ == "__main__":
    unittest.main()
