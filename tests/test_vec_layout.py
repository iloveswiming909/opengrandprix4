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
from gp4re.spec import Arg, parse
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

EXACT_LAYOUT = {
    "size": 0x220,
    "fill": "bytes",
    "fields": [
        {"off": "0x204", "type": "vec", "record": 4, "capacity_off": "0x200",
         "count_off": "0x200", "fill": "bytes"},
    ],
}

PARALLEL_LAYOUT = {
    "size": 0x20,
    "fill": "bytes",
    "fields": [
        {"off": "0xc", "type": "vec", "record": "0x1c", "capacity_off": "0x10",
         "count_off": "0x8", "slots_per_capacity": 8, "fill": "bytes",
         "parallel": [{"off": "0x14", "record": 4}]},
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

    def test_count_capacity_alias_is_the_exact_count_realloc_vector(self):
        """0x00454550/0x004544c0: one dword is both count and capacity; the heap block
        has exactly count*4 bytes before the append reallocates it."""
        rows = generate(EXACT_LAYOUT, "thiscall(ptr[0x220]:layout=v, i32) -> void", seeds=range(100))
        nulls = nonnull = 0
        for obj, block, heap, ptr in rows:
            count_capacity = struct.unpack_from("<I", obj, 0x200)[0]
            if ptr == 0:
                nulls += 1
                self.assertEqual(count_capacity, 0)
            else:
                nonnull += 1
                self.assertEqual(heap.get(ptr), max(count_capacity * 4, 4),
                                 "no spare capacity in the owned block")
                self.assertIsNotNone(block)
        self.assertTrue(nulls and nonnull, "both HeapAlloc-on-null and HeapReAlloc branches occur")

    def test_grouped_parallel_arrays_share_the_capacity_state(self):
        """0x0045e130: count is in entries while capacity counts groups of eight; +0xc
        and +0x14 are separate heap arrays sized from that same grouped capacity."""
        rows = generate(PARALLEL_LAYOUT, "thiscall(ptr[0x20]:layout=v) -> void", seeds=range(100))
        full_nonzero = partial = 0
        for obj, block, heap, ptr in rows:
            cap = struct.unpack_from("<I", obj, 0x10)[0]
            cnt = struct.unpack_from("<I", obj, 0x8)[0]
            other = struct.unpack_from("<I", obj, 0x14)[0]
            slots = cap * 8
            self.assertLessEqual(cnt, slots)
            self.assertEqual(bool(ptr), bool(other), "parallel arrays are present or absent together")
            if ptr:
                self.assertNotEqual(ptr, other)
                self.assertEqual(heap.get(ptr), max(slots * 0x1c, 4))
                self.assertEqual(heap.get(other), max(slots * 4, 4))
                self.assertIsNotNone(block)
            full_nonzero += bool(slots) and cnt == slots
            partial += cnt < slots
        self.assertTrue(full_nonzero and partial, "both the grouped grow and append-in-place cases occur")

    def test_nested_heap_inline_buffer_can_model_a_heap_owned_list(self):
        """0x004acc30's list form needs no new schema: nested nptr fills with @heap
        allocate every node in the modelled process heap and terminate validly."""
        spec = parse(
            "cdecl() -> void; gfields={"
            "0x00a64f50:nptr[0x234]:{0x208:u32[0..4],"
            "0x230:nptr[0x234]:{0x208:u32[0..4],0x230:u32{=0}}@heap}@heap,"
            "0x00a65178*5/0x230:u8[0..1]}"
        )
        node_type = spec.gfields[0][3]
        roots_null = one_node = two_nodes = 0
        for seed in range(100):
            g = CaseGen(spec, seed)
            kind, root = g.value(Arg(node_type))
            self.assertEqual(kind, "int")
            buffers = dict(g.buffers)
            if root == 0:
                roots_null += 1
                continue
            self.assertEqual(g.heap_blocks.get(root), 0x234)
            first = buffers[root]
            self.assertLess(struct.unpack_from("<I", first, 0x208)[0], 5)
            second = struct.unpack_from("<I", first, 0x230)[0]
            if second == 0:
                one_node += 1
                continue
            two_nodes += 1
            self.assertEqual(g.heap_blocks.get(second), 0x234)
            second_bytes = buffers[second]
            self.assertLess(struct.unpack_from("<I", second_bytes, 0x208)[0], 5)
            self.assertEqual(struct.unpack_from("<I", second_bytes, 0x230)[0], 0)
        self.assertTrue(roots_null and one_node and two_nodes,
                        "the empty list and both terminating chain lengths occur")

    def test_validation_errors(self):
        bad = [
            {"off": 0, "type": "vec", "capacity_off": 4},                              # no record
            {"off": 0, "type": "vec", "record": 8},                                    # no capacity_off
            {"off": 0, "type": "vec", "record": 8, "capacity_off": 4, "count": 2},     # repetition
            {"off": 0, "type": "vec", "record": 8, "capacity_off": 4, "free_off": 8},  # free_off out
            {"off": "0x5e", "type": "vec", "record": 8, "capacity_off": 4},            # off outside
            {"off": 0, "type": "vec", "record": 8, "capacity_off": "0x5e"},            # cap outside
            {"off": 0, "type": "vec", "record": 8, "capacity_off": 4,
             "slots_per_capacity": 0},                                                 # bad scale
            {"off": 0, "type": "vec", "record": 8, "capacity_off": 4, "count_off": 4,
             "slots_per_capacity": 8},                                                 # aliased scaled count
            {"off": 0, "type": "vec", "record": 8, "capacity_off": 4,
             "parallel": [{"off": 8}]},                                                # parallel needs record
            {"off": 0, "type": "vec", "record": 8, "capacity_off": 4,
             "parallel": [{"off": "0x5e", "record": 4}]},                              # parallel outside
            {"off": 0, "type": "vec", "record": 8, "capacity_off": 4,
             "parallel": "not-a-list"},                                                # parallel shape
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
