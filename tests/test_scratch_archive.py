"""`work try` archives build/scratch/<addr>/cand.cpp as the next free vN.cpp (phase 0, C5)."""
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))

from gp4re import work  # noqa: E402


class ArchiveTests(unittest.TestCase):
    def test_next_free_version(self):
        with tempfile.TemporaryDirectory() as d:
            d = Path(d)
            cand = d / work.CAND
            cand.write_text("one")
            self.assertEqual(work.archive_candidate(cand).name, "v1.cpp")
            (d / "v7.cpp").write_text("old")          # gaps and old files: max + 1, nothing overwritten
            (d / "vold.cpp").write_text("x")
            cand.write_text("two")
            out = work.archive_candidate(cand)
            self.assertEqual(out.name, "v8.cpp")
            self.assertEqual(out.read_text(), "two")
            self.assertEqual((d / "v1.cpp").read_text(), "one")
            self.assertEqual((d / "v7.cpp").read_text(), "old")


if __name__ == "__main__":
    unittest.main()
