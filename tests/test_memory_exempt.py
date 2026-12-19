import unittest
from unittest import mock

from gp4re import emu


class MemoryExemptTests(unittest.TestCase):
    def test_strided_memory_exempt_ranges_expand(self):
        ranges = {"ranges": [
            {"lo": "0x1004", "hi": "0x1008", "count": 3, "stride": "0x110", "evidence": "test"},
            {"lo": "0x2000", "hi": "0x2004", "evidence": "test"},
            {"lo": "0x3000", "hi": "0x3004"},
        ]}
        with mock.patch.object(emu, "_MEMORY_EXEMPT", None), \
             mock.patch.object(emu.json, "loads", return_value=ranges):
            self.assertEqual(emu._memory_exempt(), [(0x1004, 0x1008), (0x1114, 0x1118),
                                                    (0x1224, 0x1228), (0x2000, 0x2004)])

    def test_mask_exempt_zeroes_each_strided_instance(self):
        page = 0x1000
        data = bytearray(bytes(range(256)) * 16)
        with mock.patch.object(emu, "_MEMORY_EXEMPT", [(0x1004, 0x1008), (0x1114, 0x1118)]):
            masked = emu._mask_exempt(page, bytes(data))
        self.assertEqual(masked[4:8], bytes(4))
        self.assertEqual(masked[0x114:0x118], bytes(4))
        self.assertEqual(masked[:4], bytes(data[:4]))
        self.assertEqual(masked[8:0x114], bytes(data[8:0x114]))


if __name__ == "__main__":
    unittest.main()

class HeapInputBlockTests(unittest.TestCase):
    def test_capture_blocks_outside_the_model_heap_do_not_move_the_allocation_floor(self):
        from gp4re.stubs import HEAP_BASE, ImportStubs

        class FakeUc:
            def mem_read(self, a, n):
                return bytes(n)
            def mem_write(self, a, data):
                pass

        s = ImportStubs(FakeUc(), lambda a, n: None, (0x8000, 0x10000))
        floor = s.floor
        s.input_blocks = {0x12345000: 0x40, HEAP_BASE: 0x20}
        s.reset()
        self.assertEqual(s.blocks[0x12345000], 0x40)
        self.assertEqual(s.heap_next, s._next_block(HEAP_BASE, 0x20))
        self.assertGreaterEqual(s.heap_next, floor)
