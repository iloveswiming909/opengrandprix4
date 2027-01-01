"""Per-function dependency fingerprint for incremental regress (phase 0, C7)."""
import json
import sqlite3
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))

from gp4re import db as dbm, liveness, verify  # noqa: E402
from gp4re.modeldeps import StubModels, import_reachability, stub_source  # noqa: E402

ADDR = 0x00401000


class DepFingerprintTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        r = self.root = Path(self.tmp.name)
        for d in ("gp4re", "include/gp4", "specs/layouts", "src/gp4/runtime", "src/gp4/c/0040", "config"):
            (r / d).mkdir(parents=True)
        (r / "gp4re/emu.py").write_text("gate")
        (r / "gp4re/cli.py").write_text("cli")
        (r / "include/gp4/gp4.h").write_text("#include <gp4/inner.h>\n")
        (r / "include/gp4/inner.h").write_text("inner")
        (r / "include/gp4/x87.h").write_text("x87")
        (r / "specs/layouts/rec_00401000.json").write_text('{"fields": [], "layout": "sub_00402000"}')
        (r / "specs/layouts/sub_00402000.json").write_text('{"fields": [1]}')
        (r / "specs/layouts/other_00403000.json").write_text('{}')
        (r / "specs/flag_exempt.json").write_text(json.dumps({"0x00401000": {"flags": ["pf"]}, "0x00409999": {}}))
        self.src = r / "src/gp4/c/0040/00401000.cpp"
        self.src.write_text('#include <gp4/gp4.h>\nGP4_IMPL(0x00401000, F, "cdecl(ptr[8]:layout=rec_00401000) -> void")\n')
        self.con = sqlite3.connect(":memory:")
        self.con.row_factory = sqlite3.Row
        self.con.executescript(dbm.SCHEMA)
        self.con.execute("INSERT INTO functions(addr, end_addr, size) VALUES(?,?,?)", (ADDR, ADDR + 16, 16))

    def tearDown(self):
        self.tmp.cleanup()

    def fp(self):
        return verify.dep_fingerprint(self.con, ADDR, self.src, self.root)

    def changes(self, path, text):
        before = self.fp()
        (self.root / path).write_text(text)
        return before != self.fp()

    def test_inputs_that_matter(self):
        self.assertTrue(self.changes("include/gp4/inner.h", "inner2"))            # transitive header
        self.assertTrue(self.changes("specs/layouts/sub_00402000.json", '{"fields": [2]}'))  # transitive layout
        self.assertTrue(self.changes("gp4re/emu.py", "gate2"))                     # gate module
        self.assertTrue(self.changes("specs/flag_exempt.json",
                                     json.dumps({"0x00401000": {"flags": ["af"]}, "0x00409999": {}})))
        before = self.fp()
        self.con.execute("INSERT INTO edges VALUES(?,?,?)", (ADDR, 0x402000, "call"))   # analysis row
        self.assertNotEqual(before, self.fp())

    def test_inputs_that_do_not(self):
        self.assertFalse(self.changes("include/gp4/x87.h", "x87 v2"))              # not included
        self.assertFalse(self.changes("specs/layouts/other_00403000.json", '{"x": 1}'))  # not named
        self.assertFalse(self.changes("gp4re/cli.py", "cli2"))                     # not a gate module
        self.assertFalse(self.changes("specs/flag_exempt.json",                    # another function's entry
                                      json.dumps({"0x00401000": {"flags": ["pf"]}, "0x00409999": {"x": 1}})))

    def test_liveness_entry_is_per_function(self):
        before = self.fp()
        original = liveness.outputs
        try:
            liveness.outputs = lambda addr: liveness.Outputs(True, 0x123, True, 0x4, 0x123)
            self.assertNotEqual(before, self.fp())
        finally:
            liveness.outputs = original
        self.assertEqual(before, self.fp())

    def write_stubs(self, read_eax=1, create_model=False):
        text = f'''
class ImportStubs:
    def __init__(self):
        self.floor = 0
    def reset(self):
        self.blocks = {{}}
    def handles(self):
        return True
    def call(self):
        pass
    def _alloc(self, size):
        return 0x30000000 + size
    def heap_alloc(self, heap, flags, size):
        return self._alloc(size), ()
    def read_file(self, h, buf, n, p_read, ovl):
        return {read_eax}, ()

STUBS = {{
    "kernel32.dll!HeapAlloc": (3, ImportStubs.heap_alloc),
    "kernel32.dll!ReadFile": (5, ImportStubs.read_file),
}}
'''
        if create_model:
            text = text.replace("    def read_file(self, h, buf, n, p_read, ovl):",
                                "    def create_file(self, name, access, share, sec, creation, flags, template):\n"
                                "        return 0x1000, ()\n"
                                "    def read_file(self, h, buf, n, p_read, ovl):", 1)
            text = text.replace('    "kernel32.dll!ReadFile": (5, ImportStubs.read_file),',
                                '    "kernel32.dll!CreateFileA": (7, ImportStubs.create_file),\n'
                                '    "kernel32.dll!ReadFile": (5, ImportStubs.read_file),', 1)
        (self.root / "gp4re/stubs.py").write_text(text)

    def add_function(self, addr, spec="cdecl() -> void", imports=(), edges=()):
        path = self.root / f"src/gp4/c/0040/{addr:08x}.cpp"
        path.write_text(f'GP4_IMPL(0x{addr:08x}, F, "{spec}")\n')
        self.con.execute("INSERT OR REPLACE INTO functions(addr, end_addr, size) VALUES(?,?,?)", (addr, addr + 8, 8))
        for imp in imports:
            self.con.execute("INSERT OR REPLACE INTO func_imports(addr, import) VALUES(?,?)", (addr, imp))
        for dst in edges:
            self.con.execute("INSERT OR REPLACE INTO edges(src, dst, kind) VALUES(?,?,?)", (addr, dst, "call"))
        return path

    def record_current_fps(self, addrs, paths):
        cache = {}
        for addr in addrs:
            fp = verify.dep_fingerprint(self.con, addr, paths[addr], self.root, cache)
            self.con.execute("INSERT OR REPLACE INTO regress_fp(addr, fp, overall, ts) VALUES(?,?,?,?)",
                             (addr, fp, "pass", 1.0))

    def test_stubs_change_marks_only_reaching_importers(self):
        self.write_stubs()
        reader, indirect, heap_user, plain, creator = 0x00402000, 0x00403000, 0x00404000, 0x00405000, 0x0040a000
        paths = {
            reader: self.add_function(reader, imports=("kernel32.dll!ReadFile",)),
            indirect: self.add_function(indirect, edges=(reader,)),
            heap_user: self.add_function(heap_user, imports=("kernel32.dll!HeapAlloc",)),
            plain: self.add_function(plain),
            creator: self.add_function(creator, imports=("kernel32.dll!CreateFileA",)),
        }
        addrs = [reader, indirect, heap_user, plain, creator]
        self.record_current_fps(addrs, paths)
        self.write_stubs(read_eax=0)
        changed, _ = verify.regress_changed(self.con, addrs, self.root)
        self.assertEqual(set(changed), {reader, indirect})
        self.record_current_fps(addrs, paths)
        self.write_stubs(read_eax=0, create_model=True)
        changed, _ = verify.regress_changed(self.con, addrs, self.root)
        self.assertEqual(set(changed), {creator})

    def test_com_change_marks_only_reaching_com_users(self):
        self.write_stubs()
        (self.root / "gp4re/com.py").write_text("core v1")
        (self.root / "gp4re/com_dx.py").write_text("dx v1")
        (self.root / "gp4re/com_dp.py").write_text("dp v1")
        dx_user, d3d_user, factory, plain = 0x00406000, 0x00407000, 0x00408000, 0x00409000
        paths = {
            dx_user: self.add_function(dx_user, "cdecl(ptr[4]:com=IDirectSound8) -> void"),
            d3d_user: self.add_function(d3d_user, "cdecl(ptr[4]:com=IDirect3DTexture8) -> void"),
            factory: self.add_function(factory, imports=("dinput8.dll!DirectInput8Create",)),
            plain: self.add_function(plain),
        }
        addrs = [dx_user, d3d_user, factory, plain]
        self.record_current_fps(addrs, paths)
        (self.root / "gp4re/com_dx.py").write_text("dx v2")
        changed, _ = verify.regress_changed(self.con, addrs, self.root)
        self.assertEqual(set(changed), {dx_user, factory})
        self.record_current_fps(addrs, paths)
        (self.root / "gp4re/com.py").write_text("core v2")
        changed, _ = verify.regress_changed(self.con, addrs, self.root)
        self.assertEqual(set(changed), {dx_user, d3d_user, factory})
        self.record_current_fps(addrs, paths)
        stubs = (self.root / "gp4re/stubs.py").read_text()
        (self.root / "gp4re/stubs.py").write_text(stubs.replace("0x30000000 + size", "0x30000020 + size", 1))
        changed, _ = verify.regress_changed(self.con, addrs, self.root)
        self.assertEqual(set(changed), {dx_user, d3d_user, factory})


class ModelDepsTests(unittest.TestCase):
    def test_real_stub_slices_follow_method_dependencies(self):
        text = stub_source(lambda name: (ROOT / "gp4re" / name).read_text(encoding="utf-8"))
        base = StubModels(text)
        self.assertIn("kernel32.dll!ReadFile", base.units)
        self.assertIn("kernel32.dll!HeapAlloc", base.units)

        read_edit = "chunk = bytes(f.data[f.pos:f.pos + n])"
        self.assertEqual(text.count(read_edit), 1)
        read_changed = StubModels(text.replace(read_edit, "chunk =  bytes(f.data[f.pos:f.pos + n])", 1))
        self.assertNotEqual(base.units["kernel32.dll!ReadFile"], read_changed.units["kernel32.dll!ReadFile"])
        self.assertEqual(base.units["kernel32.dll!HeapAlloc"], read_changed.units["kernel32.dll!HeapAlloc"])

        alloc_edit = "return (p + max(size, 1) + 0x17) & ~0xF"
        self.assertEqual(text.count(alloc_edit), 1)
        alloc_changed = StubModels(text.replace(alloc_edit, alloc_edit.replace("0x17", "0x1f"), 1))
        self.assertNotEqual(base.units["kernel32.dll!HeapAlloc"], alloc_changed.units["kernel32.dll!HeapAlloc"])
        self.assertEqual(base.units["kernel32.dll!ReadFile"], alloc_changed.units["kernel32.dll!ReadFile"])
        self.assertNotEqual(base.com_support, alloc_changed.com_support)

        callback_edit = 'self.log.append((f"{frame[\'tag\']}:cb_ret", cb_ret))'
        self.assertEqual(text.count(callback_edit), 1)
        callback_changed = StubModels(text.replace(callback_edit, callback_edit.replace("cb_ret", "cb_ret, 0"), 1))
        self.assertNotEqual(base.units["dsound.dll!#2"], callback_changed.units["dsound.dll!#2"])
        self.assertEqual(base.units["kernel32.dll!HeapAlloc"], callback_changed.units["kernel32.dll!HeapAlloc"])

        time_edit = "era = z // 146_097"
        self.assertEqual(text.count(time_edit), 1)
        time_changed = StubModels(text.replace(time_edit, "era = z // 146097", 1))
        self.assertNotEqual(base.units["kernel32.dll!FileTimeToSystemTime"],
                            time_changed.units["kernel32.dll!FileTimeToSystemTime"])
        self.assertEqual(base.units["kernel32.dll!FileTimeToLocalFileTime"],
                         time_changed.units["kernel32.dll!FileTimeToLocalFileTime"])
        self.assertIn("user32.dll!PeekMessageA", base.units)
        self.assertNotIn(base.whole, base.units.values())

        timer_edit = "return self._pick(0, 0x10, 0x21), (delay,"          # a model of the mixin winstubs.py
        self.assertEqual(text.count(timer_edit), 1)
        timer_changed = StubModels(text.replace(timer_edit, timer_edit.replace("0x21", "0x22"), 1))
        self.assertEqual([k for k in base.units if base.units[k] != timer_changed.units[k]], ["winmm.dll!timeSetEvent"])

        stream_edit = "0x71D0CA11"                                        # the random stream those models share
        self.assertEqual(text.count(stream_edit), 1)
        stream_changed = StubModels(text.replace(stream_edit, "0x71D0CA12", 1))
        self.assertNotEqual(base.units["winmm.dll!timeSetEvent"], stream_changed.units["winmm.dll!timeSetEvent"])
        self.assertEqual(base.units["kernel32.dll!HeapAlloc"], stream_changed.units["kernel32.dll!HeapAlloc"])

    def test_import_reachability_union_crosses_cycles(self):
        reach = import_reachability({1: {2}, 2: {1, 3}, 3: set()}, {3: {"kernel32.dll!ReadFile"}})
        self.assertEqual(reach[1], frozenset({"kernel32.dll!ReadFile"}))
        self.assertEqual(reach[2], frozenset({"kernel32.dll!ReadFile"}))
        reach = import_reachability({1: {2, 4}, 2: {3}, 3: {2}, 4: set()},
                                    {3: {"a"}, 4: {"b"}})
        self.assertEqual(reach[1], frozenset({"a", "b"}))


if __name__ == "__main__":
    unittest.main()
