"""gp4re/readability.adoption_lists: the type of an adoption row is its `class` column, else the file stem."""
import tempfile
import unittest
from pathlib import Path

from gp4re import readability

HEAD_CLASS = "file\tfunction\tclass\tkind\toffsets\tfields\tmismatches\tdeclares_struct\n"
HEAD_BASE = "file\tfunction\tbase\tkind\toffsets\tfields\tmismatches\tdeclares_struct\n"


class AdoptionClass(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        (self.root / "adoption-R5.tsv").write_text(
            HEAD_CLASS
            + "a.cpp\t0x005a7ab0\tSlotTable\tmember\t\t\t\tyes\n"
            + "b.cpp\t0x005b9640\tFontManager\tmember\t\t\t\tyes\n"
            + "c.cpp\t0x005b0000\t\tmember\t\t\t\tno\n", encoding="utf-8")       # empty class: the stem
        (self.root / "adoption-CarDynamicData.tsv").write_text(
            HEAD_BASE + "d.cpp\t0x00401f8e\tsrc (esi)\tmember\t\t\t\tno\n", encoding="utf-8")
        readability.adoption_lists.cache_clear()

    def tearDown(self):
        readability.adoption_lists.cache_clear()
        self.tmp.cleanup()

    def test_class_column_names_the_type(self):
        out = readability.adoption_lists(self.root)
        self.assertEqual(out[0x005A7AB0], {"SlotTable"})
        self.assertEqual(out[0x005B9640], {"FontManager"})

    def test_empty_class_falls_back_to_stem(self):
        self.assertEqual(readability.adoption_lists(self.root)[0x005B0000], {"R5"})

    def test_file_without_class_column_uses_stem(self):
        # the third column is `base` (a register name), never a type
        self.assertEqual(readability.adoption_lists(self.root)[0x00401F8E], {"CarDynamicData"})


@unittest.skipUnless((readability.ADOPTION / "adoption-R5.tsv").exists()
                     and (readability.TYPES_DIR / "FontManager.h").exists(), "needs the real adoption lists")
class RealFiles(unittest.TestCase):
    def test_fontmanager_functions_are_tied(self):
        readability.adoption_lists.cache_clear()
        out = readability.adoption_lists()
        self.assertIn("FontManager", out.get(0x005B9640, set()))
        self.assertIn("FontManager", readability.adopted())


if __name__ == "__main__":
    unittest.main()
