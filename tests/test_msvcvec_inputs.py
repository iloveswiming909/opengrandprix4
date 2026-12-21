"""MSVC vector-state inputs: the object triple and the scalar insertion cursor are one group."""
import struct
import unittest

from gp4re.capture import _generate_case
from gp4re.emu import CaseGen, _input_value
from gp4re.spec import SpecError, parse
from gp4re.stubs import HEAP_BASE, HEAP_SIZE

SPEC_TEXT = (
    "thiscall(ptr[0x10]:msvcvec[record=0xc,first=4,last=8,end=0xc,size=0..8,spare=0..4],"
    "vecpos[arg0],i32[0..12],ptr[0x10]:bytes) -> void"
)


def generated(spec_text=SPEC_TEXT, seeds=range(200)):
    spec = parse(spec_text)
    rows = []
    for seed in seeds:
        g = CaseGen(spec, seed)
        roots, values = {}, []
        for k, arg in enumerate(spec.args):
            kind, value = _input_value(g, arg, roots)
            values.append((kind, value))
            roots[f"arg{k}"] = (value & 0xFFFFFFFF) if kind == "int" else 0
        rows.append((g, values))
    return rows


class MsvcVectorInputTests(unittest.TestCase):
    def test_first_last_end_and_pos_are_coherent(self):
        for g, values in generated():
            object_ptr, pos = values[0][1], values[1][1]
            buffers = dict(g.buffers)
            obj = buffers[object_ptr]
            first, last, end = struct.unpack_from("<III", obj, 4)
            if first == 0:
                self.assertEqual((last, end, pos), (0, 0, 0))
                continue
            self.assertTrue(HEAP_BASE <= first < HEAP_BASE + HEAP_SIZE)
            self.assertLessEqual(first, last)
            self.assertLessEqual(last, end)
            self.assertEqual((last - first) % 0xC, 0)
            self.assertEqual((end - first) % 0xC, 0)
            capacity = (end - first) // 0xC
            self.assertEqual(g.heap_blocks.get(first), capacity * 0xC)
            self.assertIn(first, buffers, "the backing store is generated input memory")
            self.assertLessEqual(first, pos)
            self.assertLessEqual(pos, last)
            self.assertEqual((pos - first) % 0xC, 0)

    def test_distribution_reaches_empty_full_spare_and_cursor_positions(self):
        null_empty = allocated_empty = full_nonempty = spare_nonempty = 0
        at_first = at_last = interior = 0
        for g, values in generated():
            object_ptr, pos = values[0][1], values[1][1]
            obj = dict(g.buffers)[object_ptr]
            first, last, end = struct.unpack_from("<III", obj, 4)
            if first == 0:
                null_empty += 1
                continue
            count = (last - first) // 0xC
            if count == 0:
                allocated_empty += 1
            elif last == end:
                full_nonempty += 1
            else:
                spare_nonempty += 1
            at_first += pos == first
            at_last += pos == last
            interior += first < pos < last
        self.assertTrue(null_empty, "First=Last=End=pos=0 occurs")
        self.assertTrue(allocated_empty, "allocated empty vectors occur")
        self.assertTrue(full_nonempty, "full vectors reach the growth path")
        self.assertTrue(spare_nonempty, "vectors with spare capacity reach insertion in place")
        self.assertTrue(at_first and at_last and interior,
                        "pos covers the first element, one-past-last and interior positions")

    def test_zero_element_fill_is_honoured(self):
        spec_text = SPEC_TEXT.replace("spare=0..4]", "spare=0..4,elements=zero]")
        for g, values in generated(spec_text, seeds=range(20)):
            obj = dict(g.buffers)[values[0][1]]
            first = struct.unpack_from("<I", obj, 4)[0]
            if first:
                self.assertEqual(dict(g.buffers)[first], bytes(g.heap_blocks[first]))

    def test_capture_synthetic_generator_uses_the_same_scalar_pos(self):
        spec = parse(SPEC_TEXT)
        for seed in range(20):
            case = _generate_case(spec, CaseGen(spec, seed), None, None)
            object_ptr = case["regs"]["ecx"]
            pos, _count, _record = struct.unpack_from("<III", case["stack"], 0)
            obj = dict(case["buffers"])[object_ptr]
            first, last, _end = struct.unpack_from("<III", obj, 4)
            if first == 0:
                self.assertEqual(pos, 0)
            else:
                self.assertLessEqual(first, pos)
                self.assertLessEqual(pos, last)
                self.assertEqual((pos - first) % 0xC, 0)

    def test_vecpos_validation(self):
        bad = [
            "cdecl(vecpos[arg0]) -> void",
            "cdecl(ptr[0x10]:bytes, vecpos[arg0]) -> void",
            "cdecl(nptr[0x10]:msvcvec[record=0xc,first=4,last=8,end=0xc,size=0..1,spare=0..1], vecpos[arg0]) -> void",
            "cdecl(ptr[0x10]+4:msvcvec[record=0xc,first=4,last=8,end=0xc,size=0..1,spare=0..1], vecpos[arg0]) -> void",
        ]
        for text in bad:
            with self.assertRaises(SpecError, msg=text):
                parse(text)

    def test_msvcvec_fill_validation(self):
        bad_fills = [
            "msvcvec[record=0xc,first=4,last=8,end=0xc,size=0..1]",
            "msvcvec[record=0xc,first=4,last=8,end=0xc,size=0..1,spare=0..1,unknown=1]",
            "msvcvec[record=0,first=4,last=8,end=0xc,size=0..1,spare=0..1]",
            "msvcvec[record=0xc,first=4,last=4,end=0xc,size=0..1,spare=0..1]",
            "msvcvec[record=0xc,first=4,last=8,end=0xc,size=2..1,spare=0..1]",
            "msvcvec[record=0xc,first=4,last=8,end=0xc,size=0..1,spare=0..1,elements=layout=x]",
        ]
        for fill in bad_fills:
            with self.assertRaises(SpecError, msg=fill):
                parse(f"cdecl(ptr[0x10]:{fill}) -> void")
        with self.assertRaises(SpecError, msg="vector end outside the object"):
            parse("cdecl(ptr[0xc]:msvcvec[record=0xc,first=4,last=8,end=0xc,size=0..1,spare=0..1]) -> void")

    def test_regs_convention_can_tie_pos_to_a_vector_object_register(self):
        spec = parse(
            "regs(ecx:ptr[0x10]:msvcvec[record=0xc,first=4,last=8,end=0xc,size=0..2,spare=0..2],"
            "edx:vecpos[ecx]) -> ()"
        )
        self.assertEqual(spec.args[1].t.vec_record, 0xC)
        for seed in range(20):
            g = CaseGen(spec, seed)
            roots = {}
            _kind, object_ptr = _input_value(g, spec.args[0], roots)
            roots["ecx"] = object_ptr
            _kind, pos = _input_value(g, spec.args[1], roots)
            obj = dict(g.buffers)[object_ptr]
            first, last, _end = struct.unpack_from("<III", obj, 4)
            if first == 0:
                self.assertEqual(pos, 0)
            else:
                self.assertLessEqual(first, pos)
                self.assertLessEqual(pos, last)


if __name__ == "__main__":
    unittest.main()
