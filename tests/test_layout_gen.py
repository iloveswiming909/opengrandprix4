"""Header -> layout generator (gp4re/layout_gen.py): round trip over every existing layout, and
a hand-written header with real members, arrays, a nullable pointer and a real vtable."""
import json
import tempfile
import unittest
from pathlib import Path

from gp4re import layout_gen as lg

LAYOUTS = Path(__file__).resolve().parent.parent / "specs" / "layouts"
# not valid JSON in the repo (an invalid \ escape in its _evidence): it cannot load anywhere
BROKEN: set = set()      # drives_0081ea08 fixed 2026-12-10


class RoundTrip(unittest.TestCase):
    def test_every_layout_round_trips(self):
        n, bad = 0, []
        for p in sorted(LAYOUTS.glob("*.json")):
            if p.stem in BROKEN:
                continue
            lay = json.loads(p.read_text(encoding="utf-8"))
            back = lg.parse_header(lg.emit(p.stem, lay))
            if back != {p.stem: lay}:
                bad.append(p.stem)
            n += 1
        self.assertGreater(n, 1500)
        self.assertEqual(bad, [], f"{len(bad)} layouts do not round-trip, first {bad[:5]}")

    def test_member_form_is_used_for_plain_structs(self):
        lay = {"_evidence": "e", "size": 16, "fields": [{"off": 0, "type": "f64", "lo": -1, "hi": 1},
                                                         {"off": 12, "type": "ptr", "size": 64, "fill": "f32"}]}
        text = lg.emit("t", lay)
        self.assertIn("/* +0x0000 */ double f_0000; // gp4: lo=-1 hi=1", text)
        self.assertIn("uint8_t _pad_0008[0x4];", text)
        self.assertEqual(lg.parse_header(text), {"t": lay})


HEADER = """#pragma once
#include <gp4/layout.h>
// gp4 layout: carstate_test
// gp4 evidence: test header
struct CarState {  // gp4 size: 0x40
    double heading;          // gp4: lo=-3.15 hi=3.15
    int32_t gear;            // gp4: lo=0 hi=7
    struct Wheel* wheels;    // gp4: size=64 fill="f32" nullable=true
    /* +0x0010 */ uint32_t vtbl;   // gp4: vtable=0x5f0444
    int16_t temps[4];        // gp4: lo=0 hi=300
    // gp4 field: off=32 type="u32" count=2 stride=8 values=[1,2]
};
// gp4 layout: globals_test
// gp4 evidence: g
GP4_LAYOUT_GLOBAL(uint32_t, 0x833f7c); // gp4: lo=0 hi=4
GP4_LAYOUT_GLOBAL(uint8_t, 0x00833cd5);
"""


class SdkStructs(unittest.TestCase):
    def test_d3d8_value_structs_parse_multi_declarators(self):
        structs = lg.sdk_structs()
        viewport = {m["name"]: m for m in structs["D3DVIEWPORT8"]["members"]}
        self.assertEqual(structs["D3DVIEWPORT8"]["size"], 24)
        self.assertEqual([(n, viewport[n]["off"]) for n in ("X", "Y", "Width", "Height", "MinZ", "MaxZ")],
                         [("X", 0), ("Y", 4), ("Width", 8), ("Height", 12), ("MinZ", 16), ("MaxZ", 20)])
        caps = {m["name"]: m for m in structs["D3DCAPS8"]["members"]}
        self.assertEqual(structs["D3DCAPS8"]["size"], 212)
        self.assertEqual(caps["PrimitiveMiscCaps"]["off"], 32)
        self.assertEqual(caps["MaxVertexW"]["off"], 112)
        self.assertEqual(caps["MaxPixelShaderValue"]["off"], 208)
        present = {m["name"]: m for m in structs["D3DPRESENT_PARAMETERS"]["members"]}
        self.assertEqual(present["hDeviceWindow"]["ctype"], "void *")
        self.assertEqual(present["FullScreen_PresentationInterval"]["off"], 48)

    def test_embedded_d3d8_struct_inlines_in_adopted_layout(self):
        text = """#pragma pack(push, 1)
struct Outer {
    uint8_t pad_000[0x1c];
    D3DVIEWPORT8 viewport_01c;
    uint32_t tail;
};
#pragma pack(pop)
static_assert(offsetof(Outer, viewport_01c) == 0x1c, "viewport");
static_assert(offsetof(Outer, tail) == 0x34, "tail");
static_assert(sizeof(Outer) == 0x38, "sizeof Outer");
"""
        known = lg.sdk_structs()
        known.update(lg.parse_structs(text))
        fields = {(f["off"], f["type"]) for f in lg.struct_fields(known, "Outer")}
        self.assertIn((0x1c, "u32"), fields)       # X
        self.assertIn((0x20, "u32"), fields)       # Y
        self.assertIn((0x28, "u32"), fields)       # Width
        self.assertIn((0x30, "f32"), fields)       # MinZ
        self.assertIn((0x34, "u32"), fields)       # the member after the viewport

    def test_unknown_size_is_omitted_not_null(self):
        text = """struct LowerBound {
    uint32_t field_00;
};
static_assert(offsetof(LowerBound, field_00) == 0x0, "field");
"""
        lay = lg.struct_layouts(text, lg.parse_structs(text))["type_LowerBound"]
        self.assertNotIn("size", lay)


class FromHeader(unittest.TestCase):
    def test_hand_written_header(self):
        got = lg.parse_header(HEADER)
        self.assertEqual(got["carstate_test"], {
            "_evidence": "test header", "size": "0x40" if False else 64, "fields": [
                {"off": 0, "type": "f64", "lo": -3.15, "hi": 3.15},
                {"off": 8, "type": "i32", "lo": 0, "hi": 7},
                {"off": 12, "type": "ptr", "size": 64, "fill": "f32", "nullable": True},
                {"off": 16, "type": "u32", "values": ["0x005f0444"]},
                {"off": 20, "type": "i16", "count": 4, "stride": 2, "lo": 0, "hi": 300},
                {"off": 32, "type": "u32", "count": 2, "stride": 8, "values": [1, 2]}]})
        self.assertEqual(got["globals_test"]["globals"], [
            {"addr": "0x00833f7c", "type": "u32", "lo": 0, "hi": 4}, {"addr": "0x00833cd5", "type": "u8"}])

    def test_gen_writes_and_checks(self):
        with tempfile.TemporaryDirectory() as d:
            types, out = Path(d) / "types", Path(d) / "layouts"
            types.mkdir()
            out.mkdir()
            (types / "CarState.h").write_text(HEADER, encoding="utf-8")
            self.assertEqual(len(lg.gen(types_dir=types, layout_dir=out)), 2)
            self.assertEqual(lg.gen(check=True, types_dir=types, layout_dir=out), [])
            from gp4re import input_layouts  # the written file is one the emulator's loader accepts
            self.assertEqual(json.loads((out / "globals_test.json").read_text())["globals"][0]["lo"], 0)


if __name__ == "__main__":
    unittest.main()
