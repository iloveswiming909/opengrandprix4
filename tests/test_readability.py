"""gp4re/readability.py (phase 3 lint) and gp4re/clusters.py (claim order)."""
import sqlite3
import unittest

from gp4re import clusters, readability
from gp4re.paths import REPO

DB = REPO / "state" / "gp4re.sqlite"


def con():
    c = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    return c


class Split(unittest.TestCase):
    def test_merged_table_is_cut_at_referenced_start(self):
        raw = {0x1000: [1, 2, 3, 4, 5]}
        out = clusters.split_tables(raw, {0x1008})
        self.assertEqual(out, {0x1000: [1, 2], 0x1008: [3, 4, 5]})

    def test_struct_members(self):
        body = "uint8_t Unknown00[4]; uint16_t Count04; uint16_t Cap06; uint32_t* Values08;"
        self.assertEqual(readability.struct_members(body), [(4, 2, "Count04"), (6, 2, "Cap06"), (8, 4, "Values08")])


@unittest.skipUnless(DB.exists() and (REPO / "include/gp4/types/SlotTable.h").exists(), "needs the ledger and adopted types")
class Lint(unittest.TestCase):
    ADDR = 0x005A7B60          # SlotTable slot 5 (cluster of vtable 0x005f9a10)

    def src(self, name, struct=""):
        return (f"#include <gp4/gp4.h>\n{struct}\n// FUNCTION: GP4 0x{self.ADDR:08x}\n"
                f"int __fastcall {name}(void* self) {{ return 0; }}\n"
                f'GP4_IMPL(0x{self.ADDR:08x}, {name}, "thiscall(ptr[0x10]:bytes) -> i32")\n')

    def test_impl_name(self):
        c = con()
        row = c.execute("SELECT name FROM names WHERE addr=?", (self.ADDR,)).fetchone()
        want = row[0] if row and not row[0].startswith("FUN_") else f"FUN_{self.ADDR:08x}"
        self.assertEqual([p for p in readability.check(c, self.ADDR, self.src(want)) if "GP4_IMPL" in p], [])
        self.assertTrue(any("GP4_IMPL" in p for p in readability.check(c, self.ADDR, self.src("Wrong_Name"))))

    def test_unknown_struct_covered_by_shared_type(self):
        c = con()
        row = c.execute("SELECT name FROM names WHERE addr=?", (self.ADDR,)).fetchone()
        name = row[0] if row and not row[0].startswith("FUN_") else f"FUN_{self.ADDR:08x}"
        own = f"struct Unknown_{self.ADDR:08x} {{ uint32_t Vptr00; uint16_t Count04; uint16_t Cap06; }};"
        self.assertTrue(any("redeclares SlotTable" in p for p in readability.check(c, self.ADDR, self.src(name, own))))
        other = "struct Unknown_00625abc { uint32_t Vptr00; uint16_t Count04; uint16_t Cap06; };"
        self.assertFalse(any("redeclares" in p for p in readability.check(c, self.ADDR, self.src(name, other))))

    def test_other_argument_record_is_not_this(self):
        # a second argument's per-file record may reuse offsets of the tied type: not flagged
        body = "struct Unknown_005bd9c0_Rec { uint8_t pad[0x174]; void* a; int32_t b; uint8_t c[4]; uint32_t d; };\n"
        src = (body + "int32_t __fastcall FUN_005bd9c0(Class_005fa138* self, void*, Unknown_005bd9c0_Rec* r) "
               "{ return 0; }\n" 'GP4_IMPL(0x005bd9c0, FUN_005bd9c0, "thiscall(ptr[0x600]:bytes, ptr[0x200]:bytes) -> i32")\n')
        self.assertEqual([p for p in readability.check(con(), 0x005bd9c0, src) if "redeclares" in p], [])
        bad = src.replace("Class_005fa138* self", "Unknown_005bd9c0_Rec* self")
        self.assertTrue([p for p in readability.check(con(), 0x005bd9c0, bad) if "redeclares" in p])

    def test_gp4_field_on_shared_type(self):
        # a named field of the adopted type fails; a padding offset (0x190) stays GP4_FIELD
        src = ("#include <gp4/types/Class_005fa138.h>\n"
               "uint32_t __fastcall FUN_005bd350(Class_005fa138* self, void*) {\n"
               "    GP4_FIELD(uint32_t, self, 0x14c) = 0;\n"
               "    GP4_FIELD(uint32_t, self, 0x190) = 0;\n"
               "    return 0; }\n"
               'GP4_IMPL(0x005bd350, FUN_005bd350, "thiscall(ptr[0x5e0]:bytes) -> u32")\n')
        probs = readability.check(con(), 0x005bd350, src)
        self.assertEqual(len(probs), 1, probs)
        self.assertIn("+0x14c", probs[0])

    def test_naming(self):
        c = con()
        row = c.execute("SELECT name FROM names WHERE addr=?", (self.ADDR,)).fetchone()
        name = row[0] if row and not row[0].startswith("FUN_") else f"FUN_{self.ADDR:08x}"
        probs = readability.check(c, self.ADDR, self.src(name, "struct lower_case { int x; }; int __Reserved;"))
        self.assertTrue(any("lower_case" in p for p in probs))
        self.assertTrue(any("__Reserved" in p for p in probs))
        probs = readability.check(c, self.ADDR, self.src(name, "struct SlotTable { int x; };"))
        self.assertTrue(any("redefines the adopted type" in p for p in probs))

    def test_cluster_order(self):
        c = con()
        cl = clusters.build(c)
        self.assertEqual(cl["of"].get(self.ADDR), 0x005F9A10)
        rows = [{"addr": 0x00401000, "priority": 0, "size": 4, "pending": 0},
                {"addr": self.ADDR, "priority": 0, "size": 400, "pending": 1}]
        self.assertEqual(clusters.order(c, rows)[0]["addr"], self.ADDR)   # a cluster before plain code


if __name__ == "__main__":
    unittest.main()
