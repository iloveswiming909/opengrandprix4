"""gp4re.work community notes (gp4-decomp, task step 4): shown when the notes file has the address, else nothing."""
import json
import tempfile
import unittest
from pathlib import Path

from gp4re import work


class CommunityNote(unittest.TestCase):
    def test_with_and_without_file(self):
        with tempfile.TemporaryDirectory() as t:
            f = Path(t) / "notes.jsonl"
            f.write_text(json.dumps({"addr": "0x00401d80", "name": "RotMatD_CalcSinCos_EDX", "conf": 92,
                                     "file": "src/asm/x.asm", "text": "Record EDX: FSINCOS.\n" + "x" * 2000}) + "\n")
            note = work.community_note(0x401D80, f)
            lines = work.community_lines(note)
            self.assertEqual(lines[0], "   community note (gp4-decomp by deoka31, MIT, [92 %]; "
                                       "a lead, not evidence of behaviour):")
            self.assertEqual(lines[1], "     Record EDX: FSINCOS.")
            self.assertLessEqual(sum(len(x.strip()) for x in lines[1:]), 1200)
            self.assertIsNone(work.community_note(0x401000, f))
            self.assertEqual(work.community_lines(None), [])
            self.assertIsNone(work.community_note(0x401D80, Path(t) / "missing.jsonl"))


if __name__ == "__main__":
    unittest.main()
