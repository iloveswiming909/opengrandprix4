"""IDirect3DTexture8::LockRect oracle model edge cases."""
from __future__ import annotations

import struct
import unittest

from unicorn import x86_const as X

from gp4re import com
from gp4re.stubs import ImportStubs

STACK_LO, STACK_HI = 0x00100000, 0x00110000
ESP0 = 0x0010F000
RET = 0x00401234
SCRATCH = 0x00200000


class FakeUc:
    def __init__(self):
        self.pages = {}
        self.regs = {}

    def _page(self, a):
        return self.pages.setdefault(a >> 12, bytearray(0x1000))

    def mem_read(self, a, n):
        out = bytearray()
        while n:
            pg, off = self._page(a), a & 0xFFF
            k = min(n, 0x1000 - off)
            out += pg[off:off + k]
            a, n = a + k, n - k
        return bytes(out)

    def mem_write(self, a, data):
        data = bytes(data)
        while data:
            pg, off = self._page(a), a & 0xFFF
            k = min(len(data), 0x1000 - off)
            pg[off:off + k] = data[:k]
            a, data = a + k, data[k:]

    def reg_read(self, r):
        return self.regs.get(r, 0)

    def reg_write(self, r, v):
        self.regs[r] = v


class Rig:
    def __init__(self):
        self.uc = FakeUc()
        self.s = ImportStubs(self.uc, lambda a, n: None, (STACK_LO, STACK_HI))
        for addr, data in com.vtable_image():
            self.uc.mem_write(addr, data)
        self.next = SCRATCH

    def reset(self, seed):
        self.s.reset(seed)
        self.next = SCRATCH

    def data(self, b):
        p = self.next
        self.uc.mem_write(p, bytes(b))
        self.next = (p + len(b) + 15) & ~15
        return p

    def out(self, n=4):
        return self.data(bytes(n))

    def u32(self, p):
        return struct.unpack("<I", self.uc.mem_read(p, 4))[0]

    def frame(self, words):
        self.uc.mem_write(ESP0, struct.pack(f"<{len(words)}I", *words))
        self.uc.reg_write(X.UC_X86_REG_ESP, ESP0)

    def method(self, obj, iface, name, *args):
        idx = [m.name for m in com.IFACES[iface]].index(name)
        trap = self.u32(self.u32(obj) + 4 * idx)
        self.frame([RET, obj, *args])
        self.s.com.call(trap)
        return self.uc.reg_read(X.UC_X86_REG_EAX)


class TextureLockTests(unittest.TestCase):
    def setUp(self):
        self.r = Rig()
        self.r.reset(7)
        self.r.s.com.failures = False

    def test_out_of_surface_rect_gets_a_writable_pbits(self):
        tex = self.r.s.com.new("IDirect3DTexture8", w=4, h=4, levels=1, fmt=21, usage=0, pool=2)
        out = self.r.out(8)
        rect = self.r.data(struct.pack("<4i", 100, 1000, 132, 1004))
        hr = self.r.method(tex, "IDirect3DTexture8", "LockRect", 0, out, rect, 0)
        self.assertEqual(hr, 0)
        pitch, pbits = struct.unpack("<iI", self.r.uc.mem_read(out, 8))
        self.assertGreaterEqual(pitch, 32 * 4)
        self.r.uc.mem_write(pbits, b"\xff" * min(pitch * 4, 512))

    def test_malformed_rect_is_still_invalid(self):
        tex = self.r.s.com.new("IDirect3DTexture8", w=4, h=4, levels=1, fmt=21, usage=0, pool=2)
        out = self.r.out(8)
        rect = self.r.data(struct.pack("<4i", 3, 1, 3, 2))
        hr = self.r.method(tex, "IDirect3DTexture8", "LockRect", 0, out, rect, 0)
        self.assertEqual(hr, com.D3DERR_INVALIDCALL)

    def test_seeded_texture_dimensions_stay_small(self):
        for seed in range(24):
            self.r.reset(seed)
            obj = self.r.data(bytes(16))
            self.r.uc.mem_write(obj, struct.pack("<I", com.vtable("IDirect3DTexture8")))
            st = self.r.s.com.state(obj)
            self.assertLessEqual(max(st["w"], st["h"]), 16)


if __name__ == "__main__":
    unittest.main()
