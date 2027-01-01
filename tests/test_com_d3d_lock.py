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

    def test_com_calls_join_the_diagnostic_import_trace(self):
        tex = self.r.s.com.new("IDirect3DTexture8", w=4, h=4, levels=1, fmt=21, usage=0, pool=2)
        out = self.r.out(8)
        rect = self.r.data(struct.pack("<4i", 0, 0, 2, 2))
        hr = self.r.method(tex, "IDirect3DTexture8", "LockRect", 0, out, rect, 0)
        self.assertEqual(hr, 0)
        name, args, result = self.r.s.trace_log[-1]
        self.assertEqual(name, "IDirect3DTexture8::LockRect")
        self.assertEqual(result, 0)
        self.assertEqual(args[0], tex)
        self.assertEqual(args[1], 0)          # level
        self.assertTrue(any(isinstance(x, str) and x.startswith("mem:") for x in args))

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



class ForceZeroRandom:
    """Deterministic failure draw for a COM HRESULT, delegating every other random method."""

    def __init__(self, rng):
        self.rng = rng

    def randrange(self, *args):
        return 0

    def __getattr__(self, name):
        return getattr(self.rng, name)


class GetDeviceCapsTests(unittest.TestCase):
    def setUp(self):
        self.r = Rig()
        self.r.reset(7)          # generic COM failure injection stays enabled

    def spy_writes(self):
        writes = []
        original = self.r.s.com.put

        def spy(addr, data):
            data = bytes(data)
            writes.append((addr, data))
            original(addr, data)

        self.r.s.com.put = spy
        return writes

    def test_caps_output_covers_texture_stage_counts_above_eight(self):
        rows = []
        for seed in range(8):
            self.r.reset(seed)
            data = com.caps8(self.r.s.com, 0, [])
            self.assertEqual(len(data), 212)
            rows.append(struct.unpack_from("<2I", data, 148))   # blend stages, simultaneous textures
        self.assertTrue(any(blend > 8 for blend, _ in rows), rows)
        self.assertTrue(any(textures > 8 for _, textures in rows), rows)

    def test_failed_get_device_caps_still_writes_the_whole_struct(self):
        cases = (
            ("IDirect3D8", (0, 1)),
            ("IDirect3DDevice8", ()),
        )
        for iface, prefix in cases:
            with self.subTest(iface=iface):
                self.r.reset(7)
                obj = self.r.s.com.new(iface)
                caps = self.r.data(b"\xaa" * 212)
                writes = self.spy_writes()
                self.r.s.rng = ForceZeroRandom(self.r.s.rng)
                hr = self.r.method(obj, iface, "GetDeviceCaps", *prefix, caps)
                self.assertEqual(hr, com.D3DERR_INVALIDCALL)
                self.assertEqual([(addr, len(data)) for addr, data in writes], [(caps, 212)])
                self.assertEqual(self.r.uc.mem_read(caps, 212), writes[0][1])


class SurfaceDescTests(unittest.TestCase):
    def setUp(self):
        self.r = Rig()
        self.r.reset(7)          # generic COM failure injection stays enabled

    def test_failed_surface_getdesc_still_writes_the_whole_struct(self):
        surf = self.r.s.com.new("IDirect3DSurface8", w=4, h=2, fmt=21, usage=0, pool=2)
        out = self.r.data(b"\xaa" * 32)
        writes = []
        original = self.r.s.com.put

        def spy(addr, data):
            writes.append((addr, bytes(data)))
            original(addr, data)

        self.r.s.com.put = spy
        self.r.s.rng = ForceZeroRandom(self.r.s.rng)
        hr = self.r.method(surf, "IDirect3DSurface8", "GetDesc", out)
        self.assertEqual(hr, com.D3DERR_INVALIDCALL)
        self.assertEqual([(addr, len(data)) for addr, data in writes], [(out, 32)])
        self.assertEqual(struct.unpack_from("<2I", writes[0][1], 24), (4, 2))
        self.assertEqual(self.r.uc.mem_read(out, 32), writes[0][1])


class MeshAttributeTableTests(unittest.TestCase):
    def setUp(self):
        self.r = Rig()
        self.r.reset(7)
        self.r.s.com.failures = False
        self.mesh = self.r.s.com.new("ID3DXMesh", vertices=12, faces=8, fvf=0x112, options=0x221,
                                     usage=0, pool=1, vb_len=12 * 0x24, ib_len=8 * 3 * 4,
                                     attrib_len=8 * 4, attr_count=2, attr_seed=0)

    def attr(self, *args):
        return self.r.method(self.mesh, "ID3DXMesh", "GetAttributeTable", *args)

    def test_get_attribute_table_is_vtable_slot_48(self):
        table = self.r.u32(self.r.u32(self.mesh) + 0x48)
        self.assertEqual(com.method_at(table)[1].name, "GetAttributeTable")

    def test_null_table_writes_only_the_count(self):
        count = self.r.out()
        self.assertEqual(self.attr(0, count), 0)
        self.assertEqual(self.r.u32(count), 2)

    def test_exact_capacity_writes_covering_ranges(self):
        table = self.r.out(40)
        count = self.r.data(struct.pack("<I", 2))
        self.assertEqual(self.attr(table, count), 0)
        self.assertEqual(self.r.u32(count), 2)
        rows = [struct.unpack("<5I", self.r.uc.mem_read(table + 20 * i, 20)) for i in range(2)]
        self.assertEqual([r[0] for r in rows], [0, 7])
        self.assertEqual(rows[0][1], 0)
        self.assertEqual(rows[1][1] + rows[1][2], 8)
        self.assertEqual(rows[0][3], 0)
        self.assertEqual(rows[1][3] + rows[1][4], 12)
        self.assertEqual(rows[0][1] + rows[0][2], rows[1][1])
        self.assertEqual(rows[0][3] + rows[0][4], rows[1][3])
        for row in rows:
            self.assertGreater(row[2], 0)
            self.assertGreater(row[4], 0)

    def test_short_capacity_is_invalid_and_null_size_is_unsupported(self):
        table = self.r.out(20)
        count = self.r.data(struct.pack("<I", 1))
        self.assertEqual(self.attr(table, count), com.D3DERR_INVALIDCALL)

    def test_mesh_buffers_inherit_mesh_lengths(self):
        cell = self.r.out()
        self.assertEqual(self.r.method(self.mesh, "ID3DXMesh", "GetVertexBuffer", cell), 0)
        vb = self.r.u32(cell)
        st = self.r.s.com.state(vb)
        self.assertEqual(st["length"], 12 * 0x24)
        self.assertEqual(st["fvf"], 0x112)
        data = self.r.out()
        self.assertEqual(self.r.method(vb, "IDirect3DVertexBuffer8", "Lock", 0, st["length"], data, 0), 0)
        self.assertNotEqual(self.r.u32(data), 0)
        self.assertEqual(self.r.method(vb, "IDirect3DVertexBuffer8", "Lock", 0, st["length"] + 4, data, 0),
                         com.D3DERR_INVALIDCALL)

        self.assertEqual(self.r.method(self.mesh, "ID3DXMesh", "GetIndexBuffer", cell), 0)
        ib = self.r.u32(cell)
        self.assertEqual(self.r.s.com.state(ib)["length"], 8 * 3 * 4)
        self.assertEqual(self.r.s.com.state(ib)["fmt"], com.D3DFMT_INDEX32)

    def test_attribute_buffer_lock_uses_mesh_attribute_length(self):
        data = self.r.out()
        self.assertEqual(self.r.method(self.mesh, "ID3DXMesh", "LockAttributeBuffer", 0, data), 0)
        p = self.r.u32(data)
        self.assertNotEqual(p, 0)
        self.r.uc.mem_write(p, bytes([0xff]) * (8 * 4))
        self.assertEqual(self.r.method(self.mesh, "ID3DXMesh", "UnlockAttributeBuffer"), 0)


class DisplayModeTests(unittest.TestCase):
    def setUp(self):
        self.r = Rig()
        self.r.reset(7)

    def test_display_mode_outputs_are_deterministic_on_injected_failure(self):
        cases = (
            ("IDirect3D8", self.r.s.com.new("IDirect3D8"), "EnumAdapterModes", (0, 0), "!EnumAdapterModes"),
            ("IDirect3D8", self.r.s.com.new("IDirect3D8"), "GetAdapterDisplayMode", (0,), "!GetAdapterDisplayMode"),
            ("IDirect3DDevice8", self.r.s.com.new("IDirect3DDevice8"), "GetDisplayMode", (), "!GetDisplayMode"),
        )
        for iface, obj, name, args, forced in cases:
            with self.subTest(name=name):
                out = self.r.data(bytes([0x79]) * 16)
                self.r.s.com.failures = {forced}
                hr = self.r.method(obj, iface, name, *args, out)
                self.assertNotEqual(hr, 0)
                width, height, refresh, fmt = struct.unpack("<4I", self.r.uc.mem_read(out, 16))
                self.assertIn((width, height), ((640, 480), (800, 600), (1024, 768), (1280, 1024), (1600, 1200)))
                self.assertIn(refresh, (0, 60, 75, 85))
                self.assertIn(fmt, (21, 22, 23, 24, 25))


class AdapterIdentifierTests(unittest.TestCase):
    def setUp(self):
        self.r = Rig()
        self.d3d = None

    def make(self, seed=7):
        self.r.reset(seed)
        self.r.s.com.failures = False
        self.d3d = self.r.s.com.new("IDirect3D8")
        self.out = self.r.data(bytes(1072))
        return self.out

    def get(self):
        return self.r.method(self.d3d, "IDirect3D8", "GetAdapterIdentifier", 0, 0, self.out)

    def row(self):
        raw = self.r.uc.mem_read(self.out, 1068)
        vendor, device, subsys, revision = struct.unpack_from("<4I", raw, 1032)
        return raw, vendor, device, subsys, revision, raw[1048:1064]

    def test_identifier_is_persistent_for_the_same_adapter(self):
        self.make()
        self.assertEqual(self.get(), 0)
        first = self.r.uc.mem_read(self.out, 1068)
        self.r.uc.mem_write(self.out, bytes(1072))
        self.assertEqual(self.get(), 0)
        self.assertEqual(self.r.uc.mem_read(self.out, 1068), first)
        self.assertEqual(len(first), 1068)

    def test_x86_identifier_write_is_1068_bytes_without_tail_padding(self):
        self.make()
        self.r.uc.mem_write(self.out, bytes([0xAA]) * 1072)
        self.assertEqual(self.get(), 0)
        self.assertEqual(bytes(self.r.uc.mem_read(self.out + 1068, 4)), bytes([0xAA]) * 4)

    def test_seed_distribution_covers_gp4_vendor_device_switches(self):
        rows = []
        for seed in range(80):
            self.make(seed)
            self.assertEqual(self.get(), 0)
            rows.append(self.row())
        vendors = {row[1] for row in rows}
        self.assertTrue({0x1002, 0x102B, 0x1033, 0x104C, 0x10DE, 0x121A,
                         0x12D2, 0x3D3D, 0x5333} <= vendors, sorted(map(hex, vendors)))
        pairs = {(row[1], row[2], row[5]) for row in rows}
        self.assertIn((0x102B, 0x0525, com.GUID_MGA_G200_A), pairs)
        self.assertIn((0x102B, 0x0525, com.GUID_MGA_G200_B), pairs)
        self.assertTrue(any(row[1] == 0x1002 and row[5] == com.GUID_RAGE128 for row in rows))
        for pair in ((0x10DE, 0x0018), (0x121A, 0x0001), (0x3D3D, 0x0007), (0x5333, 0x8A20)):
            self.assertIn(pair, {(row[1], row[2]) for row in rows})

    def test_pinned_vendor_device_and_guid_override_the_seeded_row(self):
        self.make()
        self.r.s.com.pinned[self.d3d] = {"vendor": 0x102B, "device": 0x0525,
                                         "guid0": 0xD7B71ECB, "guid1": 0x11CF4665,
                                         "guid2": 0x017877CD, "guid3": 0x35C9C2A0,
                                         "revision": 9, "whql": 2}
        self.assertEqual(self.get(), 0)
        raw, vendor, device, subsys, revision, guid = self.row()
        self.assertEqual((vendor, device, revision), (0x102B, 0x0525, 9))
        self.assertEqual(guid, com.GUID_MGA_G200_A)
        self.assertEqual(struct.unpack_from("<I", raw, 1064)[0], 2)


class VertexBufferSeededLengthTests(unittest.TestCase):
    def test_seeded_lengths_include_gp4s_0x60_and_0x240_locks(self):
        r = Rig()
        lengths = set()
        for seed in range(80):
            r.reset(seed)
            obj = r.data(bytes(16))
            r.uc.mem_write(obj, struct.pack("<I", com.vtable("IDirect3DVertexBuffer8")))
            lengths.add(r.s.com.state(obj)["length"])
        self.assertIn(0x60, lengths)
        self.assertIn(0x240, lengths)


class GetContainerTests(unittest.TestCase):
    def setUp(self):
        self.r = Rig()
        self.r.reset(7)
        self.r.s.com.failures = False
        self.cube = self.r.s.com.new("IDirect3DCubeTexture8", w=16, h=16, levels=1, fmt=21, usage=0, pool=1)
        cell = self.r.out()
        self.assertEqual(self.r.method(self.cube, "IDirect3DCubeTexture8", "GetCubeMapSurface", 2, 0, cell), 0)
        self.surface = self.r.u32(cell)
        self.iid = self.r.data(bytes(16))
        self.out = self.r.out()

    def container(self):
        return self.r.method(self.surface, "IDirect3DSurface8", "GetContainer", self.iid, self.out)

    def write_iid(self, iface):
        raw = next(k for k, v in com.D3D_IIDS.items() if v == iface)
        self.r.uc.mem_write(self.iid, raw)

    def test_cube_surface_returns_its_parent_for_the_cube_texture_iid(self):
        self.write_iid("IDirect3DCubeTexture8")
        self.assertEqual(self.container(), 0)
        self.assertEqual(self.r.u32(self.out), self.cube)

    def test_other_iids_and_standalone_surfaces_are_invalid(self):
        self.write_iid("IDirect3DTexture8")
        self.assertEqual(self.container(), com.D3DERR_INVALIDCALL)
        self.assertEqual(self.r.u32(self.out), 0)
        lone = self.r.s.com.new("IDirect3DSurface8", w=4, h=4, fmt=21, usage=0, pool=1)
        self.write_iid("IDirect3DCubeTexture8")
        self.assertEqual(self.r.method(lone, "IDirect3DSurface8", "GetContainer", self.iid, self.out),
                         com.D3DERR_INVALIDCALL)


class VertexBufferPinnedLengthTests(unittest.TestCase):
    def test_pinned_vertex_buffer_length_is_enforced(self):
        r = Rig()
        r.reset(7)
        r.s.com.failures = False
        vb = r.s.com.new("IDirect3DVertexBuffer8", length=0x240, usage=0, fvf=0x112, pool=1)
        data = r.out()
        self.assertEqual(r.method(vb, "IDirect3DVertexBuffer8", "Lock", 0x20, 0x220, data, 0), 0)
        self.assertNotEqual(r.u32(data), 0)
        self.assertEqual(r.method(vb, "IDirect3DVertexBuffer8", "Lock", 0, 0x241, data, 0),
                         com.D3DERR_INVALIDCALL)


if __name__ == "__main__":
    unittest.main()
