"""DirectSoundEnumerateA (dsound.dll!#2, level a: no callbacks) and the IKsPropertySet model
(gp4re/com_dx.py), driven directly on the stub/COM dispatch with a fake CPU. No game files needed.

The invariance test replays a fixed DirectSound sequence (DirectSoundCreate8, CreateSoundBuffer,
QueryInterface to the interfaces modelled before IKsPropertySet, GetCaps, SetFormat, Lock, ...)
over many seeds and compares a digest recorded before the model was added: the new QI refusal
and the enumeration stub must not shift any existing draw.
"""
from __future__ import annotations

import hashlib
import struct
import unittest

from unicorn import x86_const as X

from gp4re import com
from gp4re.com_dx import IIDS, QI_FROM, _guid
from gp4re.stubs import STUBS, ImportStubs

STACK_LO, STACK_HI = 0x00100000, 0x00110000
ESP0 = 0x0010F000
RET = 0x00401234
SCRATCH = 0x00200000          # caller data (GUIDs, structures, out pointers)


class FakeUc:
    """Sparse memory and the registers ComModel/ImportStubs touch."""

    def __init__(self):
        self.pages: dict[int, bytearray] = {}
        self.regs: dict[int, int] = {}

    def _page(self, a):
        return self.pages.setdefault(a >> 12, bytearray(0x1000))

    def mem_read(self, a, n):
        out = bytearray()
        while n:
            pg, off = self._page(a), a & 0xFFF
            k = min(n, 0x1000 - off)
            out += pg[off: off + k]
            a, n = a + k, n - k
        return bytes(out)

    def mem_write(self, a, data):
        data = bytes(data)
        while data:
            pg, off = self._page(a), a & 0xFFF
            k = min(len(data), 0x1000 - off)
            pg[off: off + k] = data[:k]
            a, data = a + k, data[k:]

    def reg_read(self, r):
        return self.regs.get(r, 0)

    def reg_write(self, r, v):
        self.regs[r] = v


def guid_bytes(name: str) -> bytes:
    return next(k for k, v in IIDS.items() if v == name)


IID_KS = guid_bytes("IKsPropertySet") if "IKsPropertySet" in IIDS.values() else None
EAX_LISTENER = _guid(0x0306A6A8, 0xB224, 0x11D2, 0x99, 0xE5, 0x00, 0x00, 0xE8, 0xD8, 0xC7, 0x22)
EAX_BUFFER = _guid(0x0306A6A7, 0xB224, 0x11D2, 0x99, 0xE5, 0x00, 0x00, 0xE8, 0xD8, 0xC7, 0x22)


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

    def data(self, b: bytes) -> int:
        p = self.next
        self.uc.mem_write(p, b)
        self.next = (p + len(b) + 15) & ~15
        return p

    def out(self, n=4) -> int:
        return self.data(bytes(n))

    def u32(self, p) -> int:
        return struct.unpack("<I", self.uc.mem_read(p, 4))[0]

    def _frame(self, words):
        self.uc.mem_write(ESP0, struct.pack(f"<{len(words)}I", *words))
        self.uc.reg_write(X.UC_X86_REG_ESP, ESP0)

    def stub(self, name, *args) -> int:
        self._frame([RET, *args])
        self.s.call(name)
        assert self.uc.reg_read(X.UC_X86_REG_ESP) == ESP0 + 4 + 4 * len(args)
        return self.uc.reg_read(X.UC_X86_REG_EAX)

    def method(self, obj, iface, name, *args) -> int:
        idx = [m.name for m in com.IFACES[iface]].index(name)
        vt = self.u32(obj)
        trap = self.u32(vt + 4 * idx)
        self._frame([RET, obj, *args])
        self.s.com.call(trap)
        assert self.uc.reg_read(X.UC_X86_REG_ESP) == ESP0 + 8 + 4 * len(args)
        return self.uc.reg_read(X.UC_X86_REG_EAX)

    def qi(self, obj, iface, want):
        pp = self.out()
        hr = self.method(obj, iface, "QueryInterface", self.data(guid_bytes(want)), pp)
        return hr, self.u32(pp)


def legacy_sequence(r: Rig, seed: int) -> bytes:
    """DirectSound calls that were modelled before IKsPropertySet; the digest of results, outputs and log."""
    r.reset(seed)
    trace = []
    pp = r.out()
    hr = r.stub("dsound.dll!#11", 0, pp, 0)
    ds = r.u32(pp)
    trace.append((hr, ds))
    if ds:
        trace.append(r.method(ds, "IDirectSound8", "SetCooperativeLevel", 0x1234, 3))
        wfx = struct.pack("<HHIIHHH", 1, 1, 11025, 11025, 1, 8, 0)
        desc = r.data(struct.pack("<5I", 0x24, 0x200B6, 10, 0, r.data(wfx)) + bytes(16))
        pb = r.out()
        hr = r.method(ds, "IDirectSound8", "CreateSoundBuffer", desc, pb, 0)
        buf = r.u32(pb)
        trace.append((hr, buf))
        if buf:
            for want in ("IDirectSound3DBuffer", "IDirectSoundBuffer8", "IDirectSound3DListener", "IDirectSoundNotify"):
                trace.append(r.qi(buf, "IDirectSoundBuffer", want))
            caps = r.data(struct.pack("<I", 0x14) + bytes(16))
            trace.append(r.method(buf, "IDirectSoundBuffer", "GetCaps", caps))
            trace.append(r.uc.mem_read(caps, 0x14))
            outs = [r.out() for _ in range(4)]
            trace.append(r.method(buf, "IDirectSoundBuffer", "Lock", 0, 4, *outs, 0))
            trace.append(tuple(r.u32(p) for p in outs))
            b3 = r.qi(buf, "IDirectSoundBuffer", "IDirectSound3DBuffer")[1]
            if b3:
                trace.append(r.qi(b3, "IDirectSound3DBuffer", "IDirectSoundBuffer"))
                params = r.data(struct.pack("<I", 0x40) + bytes(0x3C))
                trace.append(r.method(b3, "IDirectSound3DBuffer", "GetAllParameters", params))
                trace.append(r.uc.mem_read(params, 0x40))
        pdesc = r.data(struct.pack("<5I", 0x24, 0x11, 0, 0, 0) + bytes(16))
        pb = r.out()
        trace.append(r.method(ds, "IDirectSound8", "CreateSoundBuffer", pdesc, pb, 0))
        prim = r.u32(pb)
        if prim:
            trace.append(r.qi(prim, "IDirectSoundBuffer", "IDirectSound3DListener"))
            trace.append(r.method(prim, "IDirectSoundBuffer", "SetFormat",
                                  r.data(struct.pack("<HHIIHHH", 1, 2, 22050, 0x15888, 4, 16, 0))))
        trace.append(r.qi(ds, "IDirectSound8", "IDirectSoundBuffer"))      # refused by table (no draw)
    pp = r.out()
    trace.append(r.stub("dsound.dll!#11", 0, pp, 0))
    trace.append(r.s.rng.getrandbits(64))         # where the main stream ended up
    return repr((trace, r.s.log)).encode()


def legacy_digest(seeds=range(48)) -> str:
    r = Rig()
    h = hashlib.sha1()
    for seed in seeds:
        h.update(legacy_sequence(r, seed))
    return h.hexdigest()


# recorded with the pre-ckpt-7 com_dx.py / stubs.py (before IKsPropertySet and DirectSoundEnumerateA)
LEGACY_DIGEST = "137af37a81429b7758d6b662ee610f336f9c598f"


def make_buffer(r: Rig, seed: int):
    """A sound buffer created through the model (DirectSoundCreate8 + CreateSoundBuffer), or None."""
    r.reset(seed)
    r.s.com.failures = False                      # creation always works here; the KS draws are what is tested
    pp = r.out()
    r.stub("dsound.dll!#11", 0, pp, 0)
    ds = r.u32(pp)
    if not ds:                                    # DirectSoundCreate8's own 1-in-8 DSERR_NODRIVER
        return None
    wfx = struct.pack("<HHIIHHH", 1, 1, 11025, 11025, 1, 8, 0)
    desc = r.data(struct.pack("<5I", 0x24, 0x200B6, 10, 0, r.data(wfx)) + bytes(16))
    pb = r.out()
    r.method(ds, "IDirectSound8", "CreateSoundBuffer", desc, pb, 0)
    r.s.com.failures = True
    return r.u32(pb)


class KsPropertySetTests(unittest.TestCase):
    def setUp(self):
        self.r = Rig()

    def test_interface_tables(self):
        self.assertIn("IKsPropertySet", com.IFACES)
        self.assertEqual([m.name for m in com.IFACES["IKsPropertySet"]],
                         ["QueryInterface", "AddRef", "Release", "Get", "Set", "QuerySupport"])
        self.assertEqual([m.n for m in com.IFACES["IKsPropertySet"][3:]], [7, 6, 3])
        for src in ("IDirectSoundBuffer", "IDirectSoundBuffer8", "IDirectSound3DBuffer", "IKsPropertySet"):
            self.assertIn("IKsPropertySet", QI_FROM[src])
        self.assertNotIn("IKsPropertySet", QI_FROM["IDirectSound8"])
        # earlier interfaces keep their vtable addresses (appended last)
        self.assertEqual(com.NAMES[-1], "IKsPropertySet")
        self.assertEqual(com.vtable("IDirectSoundNotify"), com.COM_VTABLES + 18 * com.STRIDE)

    def test_spec_accepts_com_ks(self):
        from gp4re.spec import parse
        parse("thiscall(ptr[0x290]:{0x284:nptr[16]:com=IKsPropertySet}) -> i32")

    def test_qi_from_buffer_and_3d_buffer_sometimes_refused(self):
        outcomes = {}
        for seed in range(64):
            r = self.r
            buf = make_buffer(r, seed)
            if buf is None:
                continue
            hr, b3 = r.qi(buf, "IDirectSoundBuffer", "IDirectSound3DBuffer")
            self.assertEqual(hr, 0)
            hr, ks = r.qi(b3, "IDirectSound3DBuffer", "IKsPropertySet")
            if hr == 0:
                self.assertEqual(r.s.com.iface_of(ks), "IKsPropertySet")
                self.assertEqual(r.qi(ks, "IKsPropertySet", "IKsPropertySet"), (0, ks))       # itself
                self.assertEqual(r.qi(buf, "IDirectSoundBuffer", "IKsPropertySet")[0], 0)  # same object decides
            else:
                self.assertEqual((hr, ks), (0x80004002, 0))
                self.assertEqual(r.qi(buf, "IDirectSoundBuffer", "IKsPropertySet"), (0x80004002, 0))
            outcomes[hr] = outcomes.get(hr, 0) + 1
        self.assertEqual(set(outcomes), {0, 0x80004002})
        self.assertTrue(4 <= outcomes[0x80004002] <= 30, outcomes)       # about one in four

    def test_qi_refusal_off_with_comfail_off(self):
        for seed in range(32):
            buf = make_buffer(self.r, seed)
            if buf is None:
                continue
            self.r.s.com.failures = False
            self.assertEqual(self.r.qi(buf, "IDirectSoundBuffer", "IKsPropertySet")[0], 0)

    def test_query_support_writes_support(self):
        r = self.r
        seen, hrs = set(), set()
        for seed in range(96):
            r.reset(seed)
            ks = r.data(struct.pack("<I", com.vtable("IKsPropertySet")) + bytes(12))
            sup = r.out()
            hr = r.method(ks, "IKsPropertySet", "QuerySupport", r.data(EAX_LISTENER), 1, sup)
            hrs.add(hr)
            if hr == 0:
                seen.add(r.u32(sup))
            else:
                self.assertEqual(r.u32(sup), 0)          # a failed call leaves it untouched
            self.assertEqual(r.s.log[-1][:2], ("IKsPropertySet::QuerySupport", ks))
        self.assertTrue(seen <= {0, 1, 2, 3, 7})
        self.assertIn(True, {(v & 3) == 3 for v in seen})
        self.assertIn(False, {(v & 3) == 3 for v in seen})
        self.assertIn(7, seen)
        self.assertTrue(hrs & {0x80004001, 0x80070057})

    def set_log(self, seed, guid, prop, value, instance=0):
        r = self.r
        r.reset(seed)
        ks = r.data(struct.pack("<I", com.vtable("IKsPropertySet")) + bytes(12))
        val = r.data(struct.pack("<i", value))
        hr = r.method(ks, "IKsPropertySet", "Set", r.data(guid), prop, instance, 0, val, 4)
        return hr, r.s.log[-1]

    def test_set_log_compares_guid_id_value(self):
        hr, base = self.set_log(1, EAX_LISTENER, 0xd, -1000)
        self.assertEqual(base[0], "IKsPropertySet::Set")
        # (name, this, set, id, pInstance, cbInstance, pData, cbData, #set, #instance, #data)
        self.assertEqual(base[9], "null")                         # NULL instance, size 0
        self.assertEqual(self.set_log(1, EAX_LISTENER, 0xd, -1000)[1], base)
        self.assertNotEqual(self.set_log(1, EAX_BUFFER, 0xd, -1000)[1], base)
        self.assertNotEqual(self.set_log(1, EAX_LISTENER, 0xc, -1000)[1], base)
        self.assertNotEqual(self.set_log(1, EAX_LISTENER, 0xd, -999)[1], base)
        hrs = {self.set_log(s, EAX_LISTENER, 1, 0)[0] for s in range(64)}
        self.assertIn(0, hrs)
        self.assertTrue(hrs - {0})                                 # S_OK and failures both occur

    def test_set_instance_hash_null_or_empty(self):
        r = self.r
        _, log = self.set_log(2, EAX_LISTENER, 1, 5, instance=SCRATCH + 0x800)
        self.assertEqual(log[9], "mem:" + hashlib.sha1(b"").hexdigest()[:16])                # non-NULL instance of 0 bytes hashes empty

    def test_get_seeds_data(self):
        r = self.r
        for seed in range(16):
            r.reset(seed)
            ks = r.data(struct.pack("<I", com.vtable("IKsPropertySet")) + bytes(12))
            data, got = r.out(8), r.out()
            hr = r.method(ks, "IKsPropertySet", "Get", r.data(EAX_LISTENER), 1, 0, 0, data, 8, got)
            if hr == 0:
                self.assertEqual(r.u32(got), 8)


class EnumerateTests(unittest.TestCase):
    def test_registered(self):
        self.assertEqual(STUBS["dsound.dll!#2"][0], 2)

    def test_logs_and_both_results(self):
        r = Rig()
        results = []
        for seed in range(64):
            r.reset(seed)
            hr = r.stub("dsound.dll!#2", 0x005AC920, 0)
            self.assertEqual(r.s.log[-1], ("#2", 0x005AC920, 0))
            results.append(hr)
            r.stub("dsound.dll!#2", 0x004D4FD0, ESP0 - 0x40)      # a stack context is normalised
            self.assertEqual(r.s.log[-1], ("#2", 0x004D4FD0, "stack"))
        self.assertEqual(set(results), {0, 0x88780078})
        self.assertTrue(2 <= results.count(0x88780078) <= 20, results.count(0x88780078))

    def test_does_not_shift_the_main_stream(self):
        r = Rig()
        r.reset(5)
        a = r.s.rng.getrandbits(64)
        r.reset(5)
        r.stub("dsound.dll!#2", 0x005AC920, 0)
        self.assertEqual(r.s.rng.getrandbits(64), a)

    def test_same_seed_same_result(self):
        r = Rig()
        r.reset(9)
        first = [r.stub("dsound.dll!#2", 1, 0) for _ in range(4)]
        r.reset(9)
        self.assertEqual([r.stub("dsound.dll!#2", 1, 0) for _ in range(4)], first)


class InvarianceTests(unittest.TestCase):
    def test_existing_directsound_draws_unchanged(self):
        self.assertEqual(legacy_digest(), LEGACY_DIGEST)


if __name__ == "__main__":
    unittest.main()
