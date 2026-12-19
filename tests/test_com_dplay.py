"""DirectPlay/DirectPlayLobby COM model for 0x005074e0 (gp4re/com_dp.py)."""
from __future__ import annotations

import struct
import unittest

from unicorn import x86_const as X

from gp4re import com
from gp4re.com_dp import (CLSID_DIRECTPLAY, CLSID_DIRECTPLAYLOBBY, DPAID_MODEM, DPAID_TOTALSIZE,
                          DPERR_BUFFERTOOSMALL, DPERR_INVALIDPARAM, IID_DIRECTPLAY4A,
                          IID_DIRECTPLAYLOBBY3A)
from gp4re.stubs import CALLBACK_TRAP, STUBS, ImportStubs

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

    def stub(self, name, *args):
        self.frame([RET, *args])
        self.s.call(name)
        return self.uc.reg_read(X.UC_X86_REG_EAX)

    def method(self, obj, iface, name, *args):
        idx = [m.name for m in com.IFACES[iface]].index(name)
        trap = self.u32(self.u32(obj) + 4 * idx)
        self.frame([RET, obj, *args])
        self.s.com.call(trap)
        return self.uc.reg_read(X.UC_X86_REG_EAX)


def chunks(blob):
    pos = 0
    while pos < len(blob):
        n = struct.unpack_from("<I", blob, pos + 16)[0]
        yield blob[pos:pos + 16], blob[pos + 20:pos + 20 + n]
        pos += 20 + n


def make_player_address(r, seed):
    r.reset(seed)
    r.s.com.failures = False
    dp = r.s.com.new("IDirectPlay4A")
    assert r.method(dp, "IDirectPlay4A", "InitializeConnection", 1, 0) == 0
    sizep = r.out()
    hr = r.method(dp, "IDirectPlay4A", "GetPlayerAddress", 0, 0, sizep)
    assert hr == DPERR_BUFFERTOOSMALL
    needed = r.u32(sizep)
    buf = r.data(bytes(needed))
    sizep2 = r.data(struct.pack("<I", needed))
    hr = r.method(dp, "IDirectPlay4A", "GetPlayerAddress", 0, buf, sizep2)
    assert hr == 0
    return dp, buf, needed, r.uc.mem_read(buf, needed)


class DirectPlayModelTests(unittest.TestCase):
    def setUp(self):
        self.r = Rig()

    def test_vtable_slots_and_stub(self):
        self.assertEqual(len(com.IFACES["IDirectPlay4A"]), 53)
        self.assertEqual(com.IFACES["IDirectPlay4A"][18].name, "GetPlayerAddress")
        self.assertEqual(com.IFACES["IDirectPlay4A"][38].name, "InitializeConnection")
        self.assertEqual(len(com.IFACES["IDirectPlayLobby3A"]), 19)
        self.assertEqual(com.IFACES["IDirectPlayLobby3A"][5].name, "EnumAddress")
        self.assertIn("ole32.dll!CoCreateInstance", STUBS)
        self.assertEqual(com.NAMES.index("IKsPropertySet"), 19)

    def test_co_create_instance_makes_both_classes(self):
        made = {}
        for seed in range(48):
            self.r.reset(seed)
            pp = self.r.out()
            hr = self.r.stub("ole32.dll!CoCreateInstance", self.r.data(CLSID_DIRECTPLAY), 0, 1,
                             self.r.data(IID_DIRECTPLAY4A), pp)
            made[hr] = self.r.u32(pp)
            if hr == 0:
                self.assertEqual(self.r.s.com.iface_of(made[hr]), "IDirectPlay4A")
                break
        else:
            self.fail("no successful DirectPlay creation in 48 seeds")
        self.r.reset(1)
        pp = self.r.out()
        hr = self.r.stub("ole32.dll!CoCreateInstance", self.r.data(CLSID_DIRECTPLAYLOBBY), 0, 1,
                         self.r.data(IID_DIRECTPLAYLOBBY3A), pp)
        if hr == 0:
            self.assertEqual(self.r.s.com.iface_of(self.r.u32(pp)), "IDirectPlayLobby3A")
        else:
            self.assertEqual((hr, self.r.u32(pp)), (0x8007000E, 0))

    def test_get_player_address_size_then_data_and_persistent_blob(self):
        _dp, buf, needed, blob = make_player_address(self.r, 3)
        self.assertGreater(needed, 40)
        self.assertEqual(blob[:16], DPAID_TOTALSIZE)
        self.assertEqual(struct.unpack_from("<I", blob, 16)[0], 4)
        self.assertEqual(struct.unpack_from("<I", blob, 20)[0], needed)
        total = sum(1 for g, _d in chunks(blob) if g == DPAID_MODEM)
        counts = set()
        for seed in range(48):
            _dp2, _buf2, _n2, blob2 = make_player_address(self.r, seed)
            counts.add(sum(1 for g, _d in chunks(blob2) if g == DPAID_MODEM))
        self.assertIn(0, counts)
        self.assertIn(4, counts | {total})
        self.assertTrue(any(v >= 5 for v in counts))

    def test_enum_address_dispatches_compound_chunks_to_the_callback(self):
        _dp, _buf, needed, blob = make_player_address(self.r, 4)
        addr = self.r.data(blob)
        lobby = self.r.s.com.new("IDirectPlayLobby3A")
        cb, context = 0x005075F0, 0x1234
        idx = [m.name for m in com.IFACES["IDirectPlayLobby3A"]].index("EnumAddress")
        trap = self.r.u32(self.r.u32(lobby) + 4 * idx)
        self.r.frame([RET, lobby, cb, addr, needed, context])
        self.r.s.com.call(trap)
        self.assertEqual(self.r.uc.reg_read(X.UC_X86_REG_EIP), cb)
        esp = self.r.uc.reg_read(X.UC_X86_REG_ESP)
        words = struct.unpack("<5I", self.r.uc.mem_read(esp, 20))
        self.assertEqual(words[0], CALLBACK_TRAP)
        self.assertEqual(words[4], context)
        self.assertEqual(self.r.uc.mem_read(words[1], 16), DPAID_TOTALSIZE)
        self.assertEqual(words[2], 4)
        self.assertEqual(self.r.u32(words[3]), needed)
        self.r.uc.reg_write(X.UC_X86_REG_EAX, 0)
        self.r.s.continue_callback()
        self.assertEqual(self.r.uc.reg_read(X.UC_X86_REG_EIP), RET)
        self.assertEqual(self.r.uc.reg_read(X.UC_X86_REG_ESP), ESP0 + 8 + 16)

    def test_enum_address_rejects_a_truncated_chunk(self):
        self.r.reset(1)
        lobby = self.r.s.com.new("IDirectPlayLobby3A")
        hr = self.r.method(lobby, "IDirectPlayLobby3A", "EnumAddress", 0x5075F0,
                           self.r.data(b"abc"), 3, 0)
        self.assertEqual(hr, DPERR_INVALIDPARAM)


if __name__ == "__main__":
    unittest.main()
