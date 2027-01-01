"""corr= correlated generated inputs (gp4re/spec.py and gp4re/emu.py).

The rules are post-generation constraints over declared inputs: a generated pointer may alias
another generated pointer, conditional scalar state may depend on that pointer's nullness, and
repeated geometric anchor fields may stay near their corresponding generated coordinates.
"""
from __future__ import annotations

import random
import struct
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

from gp4re.binary import Binary, Section
from gp4re.capture import _generate_case
from gp4re.emu import CaseGen, Impl, _apply_correlations, differential
from gp4re.spec import Arg, SpecError, _width, parse

from test_emu_soundness import INIT, TARGET, images   # tests/ is on sys.path

CFG = {"init_calls": [INIT], "max_cases": 8, "time_budget_s": 2,
       "min_block_coverage": 0.50, "min_branch_coverage": 0.50, "ni_cases": 1}


def generate_gfields(spec_text: str, seed: int):
    spec = parse(spec_text)
    g = CaseGen(spec, seed)
    for addr, count, stride, t in spec.gfields:
        for k in range(count):
            kind, v = g.value(Arg(t))
            if kind == "f32":
                data = struct.pack("<f", v)
            elif kind == "f64":
                data = struct.pack("<d", v)
            else:
                data = (v & 0xFFFFFFFF).to_bytes(4, "little")[:_width(t)]
            g.buffers.append((addr + k * stride, data))
    _apply_correlations(g, spec, {})
    return g


class CorrParseTests(unittest.TestCase):
    def test_parse_paths_operations_and_repeats(self):
        spec = parse(
            "cdecl() -> i32; corr={"
            "0x501010:copy[0x501000*+0x10],"
            "0x501014:nonzero_if[0x501010],"
            "arg0+4*+0x88#3/0xa0:near[arg0+4*+0x68#3/0xa0,2.0],"
            "arg0+4*+0x88#3/0xa0:near_fixed[0x501040#3/4*+0,0.5,2.0],"
            "0x501020:copy_always[0x501010,4]"
            "}"
        )
        self.assertEqual([r.op for r in spec.corr], ["copy", "nonzero_if", "near", "near_fixed", "copy_always"])
        self.assertEqual(spec.corr[0].source.steps, ("*", 0x10))
        self.assertEqual(spec.corr[2].target.count, 3)
        self.assertEqual(spec.corr[2].target.stride, 0xA0)
        self.assertEqual(spec.corr[2].target.steps, (4, "*", 0x88, "#"))
        self.assertEqual(spec.corr[2].radius, 2.0)
        self.assertEqual(spec.corr[3].source.steps, ("#", "*", 0))
        self.assertEqual(spec.corr[3].scale, 0.5)

    def test_parse_conditional_constants(self):
        spec = parse(
            "cdecl() -> i32; corr={"
            "0x501024:const_if_zero[0x501020,-1],"
            "0x501028:const_if_nonzero[0x501020,0x1ff,2]"
            "}"
        )
        self.assertEqual([r.op for r in spec.corr], ["const_if_zero", "const_if_nonzero"])
        self.assertEqual((spec.corr[0].value, spec.corr[0].width), (0xFFFFFFFF, 4))
        self.assertEqual((spec.corr[1].value, spec.corr[1].width), (0x1FF, 2))

    def test_parse_rejects_bad_rules(self):
        bad = [
            "corr=0x501010:copy[0x501000]",
            "corr={0x501010:unknown[0x501000]}",
            "corr={0x501010:copy[]}",
            "corr={0x501010:copy[0x501000,3]}",
            "corr={0x501010:near[0x501000]}",
            "corr={0x501010:near_fixed[0x501000,1.0]}",
            "corr={0x501010:const_if_zero[0x501000]}",
            "corr={0x501010:const_if_zero[0x501000,0x100000000]}",
            "corr={0x501010:const_if_nonzero[0x501000,1,3]}",
            "corr={0x501010#2/4:copy[0x501000#3/4]}",
            "corr={0x501010#2/4#2/4:copy[0x501000]}",
            "corr={0x501010+banana:copy[0x501000]}",
        ]
        for text in bad:
            with self.assertRaises(SpecError, msg=text):
                parse(f"cdecl() -> i32; {text}")


class CorrGenerationTests(unittest.TestCase):
    NESTED = (
        "cdecl() -> i32; gfields={"
        "0x501000:ptr[0x30]:{0x10:nptr[0x20]:bytes},"
        "0x501010:nptr[0x20]:bytes,"
        "0x501014:u32{=0,1}"
        "}; corr={0x501010:copy[0x501000*+0x10],0x501014:nonzero_if[0x501010]}"
    )

    @staticmethod
    def nested_values(g):
        fixed = {a: d for a, d in g.buffers if 0x501000 <= a < 0x502000}
        buffers = dict(g.buffers)
        outer_p = struct.unpack("<I", fixed[0x501000])[0]
        nested_p = struct.unpack_from("<I", buffers[outer_p], 0x10)[0]
        current = struct.unpack("<I", fixed[0x501010])[0]
        lock = struct.unpack("<I", fixed[0x501014])[0]
        return nested_p, current, lock

    def test_generated_pointer_alias_and_conditional_lock_flag(self):
        equal = differ = locked = unlocked = 0
        for seed in range(160):
            nested, current, lock = self.nested_values(generate_gfields(self.NESTED, seed))
            equal += nested == current
            differ += nested != current
            if current == 0:
                self.assertEqual(lock, 0, "a null buffer cannot carry a nonzero lock flag")
            elif lock:
                locked += 1
            else:
                unlocked += 1
        self.assertGreater(equal, 20)
        self.assertGreater(differ, 20)
        self.assertGreater(locked, 5)
        self.assertGreater(unlocked, 5)

    def test_copy_always_aliases_the_nested_pointer_in_every_case(self):
        spec_text = self.NESTED.replace("copy[", "copy_always[", 1)
        for seed in range(30):
            nested, current, _ = self.nested_values(generate_gfields(spec_text, seed))
            self.assertEqual(nested, current)

    def test_synthetic_capture_generation_applies_the_same_rules(self):
        spec_text = self.NESTED.replace("copy[", "copy_always[", 1)
        spec = parse(spec_text)
        gp4, _ = images(b"\xc3", b"\xc3")
        for seed in range(8):
            case = _generate_case(spec, CaseGen(spec, seed), gp4, [])
            nested, current, _ = self.nested_values(SimpleNamespace(buffers=case["buffers"]))
            self.assertEqual(nested, current)

    def test_repeated_near_correlates_geometric_anchors_per_record(self):
        spec_text = (
            "cdecl(ptr[0x10]:{4:ptr[0x1e0]:{"
            "0x68*3/0xa0:f32,0x88*3/0xa0:f32}}) -> void; "
            "corr={arg0+4*+0x88#3/0xa0:near[arg0+4*+0x68#3/0xa0,2.0]}"
        )
        spec = parse(spec_text)
        exact = shifted = 0
        for seed in range(80):
            g = CaseGen(spec, seed)
            _, p = g.value(spec.args[0])
            _apply_correlations(g, spec, {"arg0": p})
            buffers = dict(g.buffers)
            array_p = struct.unpack_from("<I", buffers[p], 4)[0]
            array = buffers[array_p]
            for k in range(3):
                base = struct.unpack_from("<f", array, k * 0xA0 + 0x68)[0]
                anchor = struct.unpack_from("<f", array, k * 0xA0 + 0x88)[0]
                delta = anchor - base
                self.assertLessEqual(abs(delta), 2.0 + abs(base) * 2**-23 + 1e-7)
                exact += anchor == base
                shifted += anchor != base
        self.assertGreater(exact, 5)
        self.assertGreater(shifted, 20)

    def test_conditional_constants_follow_the_source_zero_state(self):
        spec_text = (
            "cdecl() -> i32; gfields={0x501020:u32{=0,1},0x501024:u32{=0,1},0x501028:u32{=0,1}}; "
            "corr={0x501024:const_if_zero[0x501020,-1],"
            "0x501028:const_if_nonzero[0x501020,7]}"
        )
        zero = nonzero = 0
        for seed in range(80):
            g = generate_gfields(spec_text, seed)
            fixed = dict(g.buffers)
            source, minus_one, seven = (struct.unpack("<I", fixed[a])[0] for a in (0x501020, 0x501024, 0x501028))
            if source == 0:
                zero += 1
                self.assertEqual(minus_one, 0xFFFFFFFF)
                self.assertNotEqual(seven, 7)
            else:
                nonzero += 1
                self.assertNotEqual(minus_one, 0xFFFFFFFF)
                self.assertEqual(seven, 7)
        self.assertGreater(zero, 10)
        self.assertGreater(nonzero, 10)

    def test_conditional_constant_width_is_also_the_source_width(self):
        spec_text = (
            "cdecl() -> i32; gfields={0x501020:u8{=0,1},0x501021:u8{=0},0x501022:u8{=0}}; "
            "corr={0x501021:const_if_nonzero[0x501020,7,1],"
            "0x501022:const_if_zero[0x501020,9,1]}"
        )
        zero = nonzero = 0
        for seed in range(80):
            fixed = dict(generate_gfields(spec_text, seed).buffers)
            source = fixed[0x501020][0]
            if source:
                nonzero += 1
                self.assertEqual(fixed[0x501021][0], 7)
                self.assertEqual(fixed[0x501022][0], 0)
            else:
                zero += 1
                self.assertEqual(fixed[0x501021][0], 0)
                self.assertEqual(fixed[0x501022][0], 9)
        self.assertGreater(zero, 10)
        self.assertGreater(nonzero, 10)

    def test_rule_order_is_significant(self):
        # The lock rule reads 0x501010 after copy_always has overwritten it, so a non-null
        # aliased buffer is validly either locked or unlocked in this distribution.
        spec_text = self.NESTED.replace("copy[", "copy_always[", 1)
        states = set()
        for seed in range(80):
            nested, current, lock = self.nested_values(generate_gfields(spec_text, seed))
            states.add((current != 0, lock != 0))
        self.assertIn((True, True), states)
        self.assertIn((True, False), states)

    def test_repeat_before_dereference_and_near_fixed_position(self):
        spec_text = (
            "cdecl(ptr[0x10]:{4:ptr[0x1e0]:{0x88*3/0xa0:f32}}) -> void; "
            "gfields={0x501040*3/4:ptr[0x20]:bytes}; "
            "corr={arg0+4*+0x88#3/0xa0:near_fixed[0x501040#3/4*+0,0.5,2.0]}"
        )
        spec = parse(spec_text)
        for seed in range(40):
            g = CaseGen(spec, seed)
            _, p = g.value(spec.args[0])
            for addr, count, stride, t in spec.gfields:
                for k in range(count):
                    kind, v = g.value(Arg(t))
                    data = (v & 0xFFFFFFFF).to_bytes(4, "little")[:_width(t)]
                    g.buffers.append((addr + k * stride, data))
            _apply_correlations(g, spec, {"arg0": p})
            buffers = dict(g.buffers)
            fixed = {a: d for a, d in g.buffers if 0x501040 <= a < 0x501050}
            array_p = struct.unpack_from("<I", buffers[p], 4)[0]
            array = buffers[array_p]
            for k in range(3):
                channel_p = struct.unpack("<I", fixed[0x501040 + 4 * k])[0]
                fixed_point = struct.unpack_from("<i", buffers[channel_p], 0)[0]
                expected = fixed_point * 0.5
                anchor = struct.unpack_from("<f", array, k * 0xA0 + 0x88)[0]
                rounding = abs(expected) * 2**-24 + 1e-6
                self.assertLessEqual(abs(anchor - expected), 2.0 + rounding)

    def test_null_intermediate_pointer_skips_only_that_correlation(self):
        spec = parse("cdecl() -> i32; corr={0x501060:copy_always[0x501040*+0]}")
        g = SimpleNamespace(rng=random.Random(0), buffers=[
            (0x501040, (0).to_bytes(4, "little")),
            (0x501060, b"abcd"),
        ])
        _apply_correlations(g, spec, {})
        self.assertEqual(dict(g.buffers)[0x501060], b"abcd")
        g.buffers[0] = (0x501040, (0xDEADBEEF).to_bytes(4, "little"))
        with self.assertRaises(ValueError):
            _apply_correlations(g, spec, {})


class CorrOracleTests(unittest.TestCase):
    DATA = 0x501000

    def images(self, original: bytes, reconstruction: bytes):
        gp4, dll = images(original, reconstruction)
        code = Section(".text", TARGET, 0xFF000, 0xFF000, 0x60000020, 0, True)
        data = Section(".data", self.DATA, 0x27000, 0x27000, 0xC0000040, 0, True)
        return Binary(Path("synthetic-gp4.exe"), b"", gp4.base, TARGET, gp4.image, [code, data]), dll

    def run_pair(self, original: bytes, reconstruction: bytes, spec: str) -> dict:
        gp4, dll = self.images(original, reconstruction)
        with patch("gp4re.config.oracle", side_effect=CFG.__getitem__):
            return differential(gp4, dll, Impl(TARGET, 0x10001000, "synthetic", spec), parse(spec),
                                fpucw=0x037F, cases=4, function_starts={TARGET, INIT})

    @staticmethod
    def equality_code() -> bytes:
        # eax = [[0x501000]+0x10]; compare eax with [0x501010]; return 1 when equal.
        return bytes.fromhex(
            "a100105000"          # mov eax,[0x501000]
            "8b4010"              # mov eax,[eax+0x10]
            "3b0510105000"        # cmp eax,[0x501010]
            "0f94c0"              # sete al
            "0fb6c0"              # movzx eax,al
            "c3"                  # ret
        )

    def test_corr_spec_runs_end_to_end_in_the_oracle(self):
        spec_text = (
            "cdecl() -> i32; gfields={"
            "0x501000:ptr[0x30]:{0x10:ptr[0x20]:bytes},0x501010:ptr[0x20]:bytes}"
            "; corr={0x501010:copy_always[0x501000*+0x10]}"
        )
        res = self.run_pair(self.equality_code(), self.equality_code(), spec_text)
        self.assertEqual(res["status"], "pass", res)

    def test_unresolved_correlation_is_an_input_spec_error(self):
        spec_text = (
            "cdecl() -> i32; gfields={0x501010:u32}; "
            "corr={0x502000:copy[0x501010]}"
        )
        res = self.run_pair(self.equality_code(), self.equality_code(), spec_text)
        self.assertEqual(res["status"], "inconclusive")
        self.assertIn("invalid input correlation", res["reason"])
        self.assertIn("outside the generated inputs", res["reason"])


if __name__ == "__main__":
    unittest.main()
