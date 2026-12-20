"""The vec layout field (gp4re/emu.py _apply_fields): a correlated dynamic-array state.

The scan/grow vector idiom (grow by HeapReAlloc when no free slot remains) cannot be probed
with independent random fields: a null entries pointer with a nonzero capacity faults the scan,
and a pointer the run did not allocate makes HeapReAlloc external (0x0044ef50, 0x00450b20).
The vec field draws capacity, count, index and the heap block as one coherent tuple.
"""
import json
import struct
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import gp4re.emu as emu_mod
from gp4re.emu import CaseGen
from gp4re.spec import parse
from gp4re.stubs import HEAP_BASE, HEAP_SIZE

LAYOUT = {
    "size": 0x60,
    "fill": "bytes",
    "fields": [
        {"off": "0x28", "type": "vec", "record": "0x54", "capacity_off": "0x40",
         "count_off": "0xc", "index_off": "0x34", "fill": "bytes"},
    ],
}

SCAN_LAYOUT = {
    "size": 0x20,
    "fill": "bytes",
    "fields": [
        {"off": "0x8", "type": "vec", "record": "0xc", "capacity_off": "0x0",
         "index_off": "0xc", "free_off": 4, "fill": "bytes"},
    ],
}


def generate(layout, spec_text="thiscall(ptr[0x60]:layout=v, i32) -> void", seeds=range(60)):
    """(object bytes, heap block bytes-or-None, heap_blocks) per seed, for the first spec arg."""
    out = []
    with tempfile.TemporaryDirectory() as d:
        (Path(d) / "v.json").write_text(json.dumps(layout))
        with patch.object(emu_mod, "LAYOUT_DIR", Path(d)):
            spec = parse(spec_text)
            for seed in seeds:
                g = CaseGen(spec, seed)
                _, p = g.value(spec.args[0])
                buffers = dict(g.buffers)
                obj = buffers[p]
                ptr = struct.unpack_from("<I", obj, layout["fields"][0]["off"] if isinstance(
                    layout["fields"][0]["off"], int) else int(layout["fields"][0]["off"], 0))[0]
                out.append((obj, buffers.get(ptr) if ptr else None, dict(g.heap_blocks), ptr))
    return out


class VecCorrelationTests(unittest.TestCase):
    def test_capacity_count_index_and_pointer_are_coherent(self):
        rows = generate(LAYOUT)
        caps, nulls, nonnull = set(), 0, 0
        for obj, block, heap, ptr in rows:
            cap = struct.unpack_from("<I", obj, 0x40)[0]
            cnt, idx = struct.unpack_from("<I", obj, 0xc)[0], struct.unpack_from("<I", obj, 0x34)[0]
            self.assertLessEqual(cnt, cap)
            self.assertIn(cap, (0, 1, 2, 3, 4, 5, 6, 8, 0x10))
            caps.add(cap)
            if ptr == 0:
                nulls += 1
                self.assertEqual(cap, 0, "a null vector pointer needs a zero capacity")
            else:
                nonnull += 1
                self.assertTrue(HEAP_BASE <= ptr < HEAP_BASE + HEAP_SIZE)
                self.assertEqual(heap.get(ptr), max(cap * 0x54, 4), "heap block sized by capacity")
                self.assertIsNotNone(block)
            if idx != 0xFFFFFFFF:
                self.assertLess(idx, cap)
        self.assertTrue(nulls and nonnull, "both the null and the heap-block vector occur")
        self.assertIn(0, caps)
        self.assertTrue(any(c > 2 for c in caps))

    def test_count_hits_both_the_grow_and_the_reuse_case(self):
        full, partial = 0, 0
        for obj, block, heap, ptr in generate(LAYOUT):
            cap, cnt = struct.unpack_from("<I", obj, 0x40)[0], struct.unpack_from("<I", obj, 0xc)[0]
            if cap:
                full += cnt == cap
                partial += cnt < cap
        self.assertTrue(full and partial, "count == capacity (grow) and count < capacity (reuse) both occur")

    def test_index_is_minus_one_or_in_range_over_seeds(self):
        neg, inrange = 0, 0
        for obj, block, heap, ptr in generate(LAYOUT):
            cap, idx = struct.unpack_from("<I", obj, 0x40)[0], struct.unpack_from("<I", obj, 0x34)[0]
            neg += idx == 0xFFFFFFFF
            inrange += idx < cap
            if cap == 0:
                self.assertEqual(idx, 0xFFFFFFFF)
        self.assertTrue(neg and inrange)

    def test_free_scan_markers_end_the_scan_at_count(self):
        rows = generate(SCAN_LAYOUT, "thiscall(ptr[0x20]:layout=v) -> void", seeds=range(80))
        scanned_full, scanned_partial = 0, 0
        for obj, block, heap, ptr in rows:
            cap = struct.unpack_from("<I", obj, 0)[0]
            if not ptr or not cap:
                continue
            self.assertEqual(heap.get(ptr), cap * 0xc)
            cnt = 0
            while cnt < cap and struct.unpack_from("<I", block, cnt * 0xc + 4)[0] != 0:
                cnt += 1
            scanned_full += cnt == cap      # no free slot: the function grows the vector
            scanned_partial += cnt < cap    # a free slot at cnt: reuse without growing
            for k in range(cnt, cap):
                self.assertEqual(struct.unpack_from("<I", block, k * 0xc + 4)[0], 0,
                                 "records past count must scan as free")
        self.assertTrue(scanned_full and scanned_partial)

    def test_validation_errors(self):
        bad = [
            {"off": 0, "type": "vec", "capacity_off": 4},                              # no record
            {"off": 0, "type": "vec", "record": 8},                                    # no capacity_off
            {"off": 0, "type": "vec", "record": 8, "capacity_off": 4, "count": 2},     # repetition
            {"off": 0, "type": "vec", "record": 8, "capacity_off": 4, "free_off": 8},  # free_off out
            {"off": "0x5e", "type": "vec", "record": 8, "capacity_off": 4},            # off outside
            {"off": 0, "type": "vec", "record": 8, "capacity_off": "0x5e"},            # cap outside
        ]
        for field in bad:
            with self.assertRaises(ValueError, msg=json.dumps(field)):
                generate({"size": 0x60, "fields": [field]}, seeds=(1,))


if __name__ == "__main__":
    unittest.main()


class VecOracleTests(unittest.TestCase):
    """End to end in the differential oracle: the vec pointer is a heap-owned block, so the
    growth call HeapReAlloc(heap, 0, entries, newsize) never ends external."""

    @staticmethod
    def realloc_code() -> bytes:
        # eax = arg0 object; edx = [eax+0x28] (the vec pointer); if non-null:
        # HeapReAlloc(GetProcessHeap(), 0, edx, 0x300); null vectors skip the call
        return bytes.fromhex(
            "ff1500005100"      # call [GetProcessHeap]
            "8bc8"              # mov ecx, eax
            "8b442404"          # mov eax, [esp+4]
            "8b5028"            # mov edx, [eax+0x28]
            "85d2"              # test edx, edx
            "740f"              # je skip (+0x0f)
            "6800030000"        # push 0x300
            "52"                # push edx
            "6a00"              # push 0
            "51"                # push ecx
            "ff1504005100"      # call [HeapReAlloc]
            "c3"                # skip: ret
        )

    def test_realloc_of_the_vec_pointer_is_valid(self):
        from test_emu_soundness import images, INIT, TARGET
        from gp4re.emu import Impl, differential
        from gp4re.config import oracle

        spec_text = "cdecl(ptr[0x60]:layout=v) -> u32"
        imports = {0x510000: "kernel32.dll!GetProcessHeap", 0x510004: "kernel32.dll!HeapReAlloc"}
        cfg = {"init_calls": [INIT], "max_cases": 8, "time_budget_s": 2,
               "min_block_coverage": 0.50, "min_branch_coverage": 0.50, "ni_cases": 1}
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "v.json").write_text(json.dumps(LAYOUT))
            with patch.object(emu_mod, "LAYOUT_DIR", Path(d)):
                gp4, dll = images(self.realloc_code(), self.realloc_code())
                gp4.imports = dict(imports)
                with patch("gp4re.config.oracle", side_effect=cfg.__getitem__):
                    res = differential(gp4, dll, Impl(TARGET, 0x10001000, "synthetic", spec_text),
                                       parse(spec_text), fpucw=0x037F, cases=6, function_starts={TARGET, INIT})
        self.assertEqual(res["status"], "pass", res)
        external = [r for r in (res.get("invalid_reasons") or {}) if "external" in r]
        self.assertEqual(external, [], res)
        self.assertIn("HeapReAlloc", res.get("import_models", {}), res)
