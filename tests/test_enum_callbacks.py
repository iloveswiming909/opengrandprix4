"""Enumeration-callback models: the shared CALLBACK_TRAP continuation machinery
(gp4re/stubs.py + gp4re/emu.py + gp4re/com.py), DirectSoundEnumerateA (dsound.dll!#2),
IDirectInput8A::EnumDevices / IDirectInputDevice8A::EnumObjects, the MenuInput Win32
stubs (GetClientRect, ClientToScreen, SetCursorPos, CreateMutexA) and the CRT FILE*
layouts (crt_filex, crt_filex_pair, crt_stream_table_00b476f8, dsstream_005ae660).

The unit tests drive the machinery on a sparse fake Unicorn; the differential tests run
real x86 through the oracle where the original and the reconstruction must agree on the
call log - including every callback return - even when a callback enumerates itself.
"""
from __future__ import annotations

import struct
import unittest
from pathlib import Path
from unittest.mock import patch

from unicorn import x86_const as X

from gp4re import input_layouts
from gp4re.binary import Binary, Section
from gp4re.com import S_OK, Unsupported
from gp4re.com_dx import enum_devices, enum_objects
from gp4re.emu import CaseGen, Impl, STACK_LO, STACK_SIZE, differential
from gp4re.spec import parse
from gp4re.stubs import CALLBACK_PENDING, CALLBACK_TRAP, HEAP_BASE, STUBS, DSERR_NODRIVER, ImportStubs

from test_emu_soundness import INIT, TARGET, images   # tests/ is on sys.path (rootdir conftest-less)

CFG = {"init_calls": [INIT], "max_cases": 8, "time_budget_s": 2,
       "min_block_coverage": 0.0, "min_branch_coverage": 0.0, "ni_cases": 1}


class FakeUc:
    """Sparse flat memory + registers: covers the modelled heap at HEAP_BASE and the
    emulated stack region (a bytearray cannot hold either)."""
    def __init__(self):
        self.pages: dict[int, bytearray] = {}
        self.regs: dict[int, int] = {}

    def mem_read(self, a, n):
        return bytes(self.pages.get((a + i) & ~0xFFF, bytes(0x1000))[(a + i) & 0xFFF] for i in range(n))

    def mem_write(self, a, data):
        for i, b in enumerate(data):
            self.pages.setdefault((a + i) & ~0xFFF, bytearray(0x1000))[(a + i) & 0xFFF] = b

    def reg_read(self, r):
        return self.regs.get(r, 0)

    def reg_write(self, r, v):
        self.regs[r] = v


class SeqRng:
    """Deterministic draw stream: randrange/choice pop the next value (indexing the range or
    the sequence); an exhausted stream yields zeros."""
    def __init__(self, values):
        self.values = list(values)

    def _next(self):
        return self.values.pop(0) if self.values else 0

    def randrange(self, *a):
        lo, hi = (0, a[0]) if len(a) == 1 else (a[0], a[1])
        return lo + self._next() % max(1, hi - lo)

    def randbytes(self, n):
        return bytes(n)

    def choice(self, seq):
        return seq[self._next() % len(seq)]

    def randint(self, lo, hi):
        return lo + self._next() % max(1, hi - lo + 1)

    def getrandbits(self, k):
        return (1 << k) - 1

    def uniform(self, lo, hi):
        return lo


STACK = (STACK_LO, STACK_LO + STACK_SIZE)
ESP0, RET = STACK_LO + 0x10000, 0x00D1CE
CB = 0x00404000


def fresh(seed: int = 1) -> tuple[FakeUc, ImportStubs]:
    uc = FakeUc()
    s = ImportStubs(uc, lambda a, n: None, STACK)
    s.reset(seed)
    uc.regs[X.UC_X86_REG_ESP] = ESP0
    return uc, s


def enum_via_call(s: ImportStubs, name: str, args: tuple[int, ...], ret: int = RET, esp: int = ESP0):
    """Push a stdcall frame and dispatch the model exactly as _on_import does."""
    s.uc.regs[X.UC_X86_REG_ESP] = esp
    s.uc.mem_write(esp, struct.pack(f"<{1 + len(args)}I", ret, *args))
    s.call(name)


class CallbackFrameTests(unittest.TestCase):
    def test_dispatch_writes_a_stdcall_frame(self):
        uc, s = fresh()
        s._cur_ret, s._cur_esp = RET, ESP0 + 12
        r = s.start_callback_enum(RET, ESP0 + 12, CB, [(0xAAAA, 0xBBBB)], 0, "tag")
        self.assertIs(r, CALLBACK_PENDING)
        esp = uc.regs[X.UC_X86_REG_ESP]
        self.assertEqual(esp, ESP0 - 12)                 # frame_base - 4 * (1 + 2 args)
        self.assertEqual(struct.unpack("<3I", uc.mem_read(esp, 12)), (CALLBACK_TRAP, 0xAAAA, 0xBBBB))
        self.assertEqual(uc.regs[X.UC_X86_REG_EIP], CB)

    def test_no_callback_or_no_items_returns_immediately(self):
        uc, s = fresh()
        for cb, items in ((0, [(1,)]), (CB, [])):
            uc.regs[X.UC_X86_REG_ESP] = ESP0
            r = s.start_callback_enum(RET, ESP0 + 12, cb, items, 0x2A, "tag")
            self.assertIs(r, CALLBACK_PENDING)
            self.assertFalse(s._cb_stack)
            self.assertEqual(uc.regs[X.UC_X86_REG_EAX], 0x2A)
            self.assertEqual(uc.regs[X.UC_X86_REG_ESP], ESP0 + 12)
            self.assertEqual(uc.regs[X.UC_X86_REG_EIP], RET)

    def test_continue_dispatches_until_items_run_out(self):
        uc, s = fresh()
        s.start_callback_enum(RET, ESP0 + 12, CB, [(1,), (2,), (3,)], 0x55, "tag")
        for i in (1, 2):
            uc.regs[X.UC_X86_REG_EAX] = 1                    # TRUE: keep enumerating
            s.continue_callback()
            self.assertEqual(uc.regs[X.UC_X86_REG_EIP], CB)
            arg = struct.unpack("<I", uc.mem_read(uc.regs[X.UC_X86_REG_ESP] + 4, 4))[0]
            self.assertEqual(arg, i + 1)
        self.assertEqual(len(s._cb_stack), 1)
        uc.regs[X.UC_X86_REG_EAX] = 1                        # last item consumed: still pops
        s.continue_callback()
        self.assertFalse(s._cb_stack)
        self.assertEqual((uc.regs[X.UC_X86_REG_EAX], uc.regs[X.UC_X86_REG_ESP],
                          uc.regs[X.UC_X86_REG_EIP]), (0x55, ESP0 + 12, RET))
        self.assertEqual([e for e in s.log if e[0] == "tag:cb_ret"], [("tag:cb_ret", 1)] * 3)

    def test_zero_return_stops_the_enumeration_early(self):
        uc, s = fresh()
        s.start_callback_enum(RET, ESP0 + 12, CB, [(1,), (2,), (3,)], 0x55, "tag")
        uc.regs[X.UC_X86_REG_EAX] = 0                        # DIENUM_STOP
        s.continue_callback()
        self.assertFalse(s._cb_stack)
        self.assertEqual(uc.regs[X.UC_X86_REG_EIP], RET)

    def test_nested_enumerations_complete_inside_out(self):
        uc, s = fresh()
        s.start_callback_enum(RET, ESP0 + 12, CB, [(1,), (2,)], 0x55, "outer")
        inner_esp = uc.regs[X.UC_X86_REG_ESP]                # inside the callback now
        s.start_callback_enum(0xCAFE, inner_esp + 8, CB + 0x10, [(7,)], 0x66, "inner")
        self.assertEqual(len(s._cb_stack), 2)
        uc.regs[X.UC_X86_REG_EAX] = 1
        s.continue_callback()                                # inner done: back into the callback
        self.assertEqual(len(s._cb_stack), 1)
        self.assertEqual((uc.regs[X.UC_X86_REG_EAX], uc.regs[X.UC_X86_REG_EIP]), (0x66, 0xCAFE))
        uc.regs[X.UC_X86_REG_EAX] = 1
        s.continue_callback()                                # outer's second item
        self.assertEqual(uc.regs[X.UC_X86_REG_EIP], CB)
        uc.regs[X.UC_X86_REG_EAX] = 1
        s.continue_callback()
        self.assertFalse(s._cb_stack)
        self.assertEqual(uc.regs[X.UC_X86_REG_EIP], RET)

    def test_return_to_trap_without_a_frame_is_external(self):
        uc, s = fresh()
        with self.assertRaises(Unsupported):
            s.continue_callback()


class DsoundEnumerateStubTests(unittest.TestCase):
    def test_registered(self):
        self.assertEqual(STUBS["dsound.dll!#2"], (2, ImportStubs.direct_sound_enumerate))

    def test_primary_only(self):
        uc, s = fresh()
        s.rng = SeqRng([7, 1])                               # no failure, the primary device alone
        enum_via_call(s, "dsound.dll!#2", (CB, 0xC7C7))
        self.assertEqual(len(s._cb_stack), 1)
        frame = s._cb_stack[0]
        self.assertEqual(len(frame["items"]), 1)             # the primary driver alone
        guid, desc, module, ctx = frame["items"][0]
        self.assertEqual(guid, 0)
        self.assertEqual(ctx, 0xC7C7)
        self.assertEqual(uc.mem_read(desc, 21), b"Primary Sound Driver\0")
        self.assertEqual(uc.mem_read(module, 1), b"\0")
        self.assertFalse(s.dsound_usable)

    def test_extra_devices_get_guid_and_module(self):
        uc, s = fresh()
        s.rng = SeqRng([7, 3])                               # primary + two devices
        enum_via_call(s, "dsound.dll!#2", (CB, 0xC7C7))
        frame = s._cb_stack[0]
        self.assertEqual(len(frame["items"]), 3)
        for i, (guid, desc, module, ctx) in enumerate(frame["items"][1:], 1):
            self.assertGreaterEqual(guid, HEAP_BASE)         # a stub-heap GUID, stays mapped
            self.assertEqual(uc.mem_read(desc, 15), f"Sound Device {i}\0".encode())
            self.assertEqual(uc.mem_read(module, 11), f"dsdrv{i}.dll\0".encode())
        self.assertTrue(s.dsound_usable)

    def test_no_driver_fails_without_callbacks(self):
        uc, s = fresh()
        s.rng = SeqRng([0])                                  # the 1-in-8 failure draw
        enum_via_call(s, "dsound.dll!#2", (CB, 0xC7C7))
        self.assertFalse(s._cb_stack)
        self.assertEqual(uc.regs[X.UC_X86_REG_EAX], DSERR_NODRIVER)
        self.assertEqual(uc.regs[X.UC_X86_REG_EIP], RET)
        self.assertEqual(s.log, [("#2", CB, 0xC7C7)])
        self.assertFalse(s.dsound_usable)

    def test_usable_pin_forces_a_real_device(self):
        uc, s = fresh()
        s.env_pin = "dsound:usable"
        s.rng = SeqRng([0])                                  # primary + one device even on the failure draw
        enum_via_call(s, "dsound.dll!#2", (CB, 0xC7C7))
        frame = s._cb_stack[0]
        self.assertEqual(len(frame["items"]), 2)
        self.assertTrue(s.dsound_usable)
        self.assertEqual(uc.mem_read(frame["items"][1][1], 15), b"Sound Device 1\0")
        self.assertEqual(parse("cdecl() -> void; env=dsound:usable").env, "dsound:usable")

    def test_wide_tick_pin_combines_with_dsound_and_broadens_the_clock(self):
        uc, s = fresh()
        s.env_pin = "dsound:usable+tick:wide"
        s.seed = 4
        s.rng = SeqRng([0])
        before = s.clock
        self.assertEqual((s.tick()[0] - before) & 0xFFFFFFFF, 4000)
        self.assertEqual(parse("cdecl() -> void; env=dsound:usable+tick:wide").env,
                         "dsound:usable+tick:wide")
        self.assertEqual(parse("cdecl() -> void; env=tick:wide+dsound:usable").env,
                         "tick:wide+dsound:usable")

    def test_null_callback_is_an_immediate_success(self):
        uc, s = fresh()
        s.rng = SeqRng([7, 3])
        enum_via_call(s, "dsound.dll!#2", (0, 0xC7C7))
        self.assertFalse(s._cb_stack)
        self.assertEqual((uc.regs[X.UC_X86_REG_EAX], uc.regs[X.UC_X86_REG_EIP]), (0, RET))

    def test_pending_call_leaves_the_frame_for_the_guest(self):
        uc, s = fresh()
        s.rng = SeqRng([7, 3])
        enum_via_call(s, "dsound.dll!#2", (CB, 0xC7C7))
        self.assertEqual(s.log[0], ("#2", CB, 0xC7C7))       # logged once, before any callback
        self.assertEqual(uc.regs[X.UC_X86_REG_EIP], CB)
        esp = uc.regs[X.UC_X86_REG_ESP]
        self.assertEqual(struct.unpack("<I", uc.mem_read(esp, 4))[0], CALLBACK_TRAP)
        for _ in range(3):                                   # run the enumeration to the end
            uc.regs[X.UC_X86_REG_EAX] = 1
            s.continue_callback()
        self.assertEqual(s.log[-3:], [("dsound.dll!#2:cb_ret", 1)] * 3)
        self.assertEqual((uc.regs[X.UC_X86_REG_EAX], uc.regs[X.UC_X86_REG_EIP],
                          uc.regs[X.UC_X86_REG_ESP]), (0, RET, ESP0 + 12))


class ComEnumTests(unittest.TestCase):
    """The com_dx enumeration effects on a model-owned ComModel (no guest run)."""

    def setUp(self):
        self.uc, self.s = fresh()
        self.m = self.s.com
        self.m._cur_call = (RET, ESP0 + 8 + 4 * 4)

    def test_enum_devices_records_and_frame(self):
        self.s.rng = SeqRng([3])
        r = enum_devices(self.m, 0x6000, (4, CB, 0xC7C7, 1), True)
        self.assertIs(r, CALLBACK_PENDING)
        frame = self.s._cb_stack[0]
        self.assertEqual(len(frame["items"]), 3)
        self.assertEqual(frame["tag"], "IDirectInput8A::EnumDevices")
        for p, ref in frame["items"]:
            self.assertEqual(ref, 0xC7C7)
            self.assertGreaterEqual(p, HEAP_BASE)
            self.assertEqual(struct.unpack("<I", self.uc.mem_read(p, 4))[0], 0x244)
            self.assertTrue(any(self.uc.mem_read(p + 4, 0x240)))   # a seeded device instance

    def test_enum_objects_records_and_frame(self):
        self.s.rng = SeqRng([2])
        r = enum_objects(self.m, 0x6000, (CB, 0xC7C7, 3), True)
        self.assertIs(r, CALLBACK_PENDING)
        frame = self.s._cb_stack[0]
        self.assertEqual(frame["tag"], "IDirectInputDevice8A::EnumObjects")
        self.assertEqual(len(frame["items"]), 2)
        for p, ref in frame["items"]:
            self.assertEqual(ref, 0xC7C7)
            self.assertEqual(struct.unpack("<I", self.uc.mem_read(p, 4))[0], 0x13c)
            self.assertTrue(any(self.uc.mem_read(p + 4, 0x138)))

    def test_injected_failure_runs_no_callback(self):
        for eff, a in ((enum_devices, (4, CB, 0xC7C7, 1)), (enum_objects, (CB, 0xC7C7, 3))):
            self.assertIsNone(eff(self.m, 0x6000, a, False))
        self.assertFalse(self.s._cb_stack)

    def test_zero_items_is_an_immediate_s_ok(self):
        self.s.rng = SeqRng([0])
        r = enum_devices(self.m, 0x6000, (4, CB, 0xC7C7, 1), True)
        self.assertIs(r, CALLBACK_PENDING)                    # dispatcher still skips its writes
        self.assertFalse(self.s._cb_stack)
        self.assertEqual((self.uc.regs[X.UC_X86_REG_EAX], self.uc.regs[X.UC_X86_REG_EIP]),
                         (S_OK, RET))

    def test_records_survive_the_enumeration(self):
        self.s.rng = SeqRng([2])
        enum_objects(self.m, 0x6000, (CB, 0xC7C7, 3), True)
        ptrs = [p for p, _ in self.s._cb_stack[0]["items"]]
        for _ in range(2):
            self.uc.regs[X.UC_X86_REG_EAX] = 1
            self.s.continue_callback()
        for p in ptrs:                                        # still mapped after completion
            self.assertEqual(struct.unpack("<I", self.uc.mem_read(p, 4))[0], 0x13c)


class MenuInputStubTests(unittest.TestCase):
    def setUp(self):
        self.uc, self.s = fresh()
        self.s.rng = SeqRng([])

    def test_registered(self):
        for name, n in (("user32.dll!GetClientRect", 2), ("user32.dll!ClientToScreen", 2),
                        ("user32.dll!SetCursorPos", 2), ("kernel32.dll!CreateMutexA", 3)):
            self.assertEqual(STUBS[name][0], n, name)

    def test_get_client_rect(self):
        self.s.rng = SeqRng([2, 1])                           # w choice idx, h choice idx
        eax, logged = self.s.get_client_rect(0xBEEF, 0x4000)
        self.assertEqual(eax, 1)
        self.assertEqual(struct.unpack("<4i", self.uc.mem_read(0x4000, 16)), (0, 0, 1024, 600))
        self.assertEqual(logged, (0xBEEF, 0x4000))
        self.assertEqual(self.s.get_client_rect(0xBEEF, 0), (0, (0xBEEF, 0)))

    def test_client_to_screen_adds_a_seeded_offset(self):
        self.s.rng = SeqRng([150, 70])
        self.uc.mem_write(0x4000, struct.pack("<2i", 3, 4))
        eax, logged = self.s.client_to_screen(0xBEEF, 0x4000)
        self.assertEqual(eax, 1)
        self.assertEqual(struct.unpack("<2i", self.uc.mem_read(0x4000, 8)), (153, 74))
        self.assertEqual(logged, (0xBEEF, 3, 4))              # the pre-call point
        self.assertEqual(self.s.client_to_screen(0xBEEF, 0), (0, (0xBEEF, 0, 0)))

    def test_set_cursor_pos(self):
        self.assertEqual(self.s.set_cursor_pos(300, 200), (1, (300, 200)))

    def test_create_mutex_names_and_last_error(self):
        self.uc.mem_write(0x100, b"GP4-mutex\0")
        h1, logged = self.s.create_mutex(0, 0, 0x100)
        self.assertEqual((h1, self.s.last_error), (0x4000, 0))
        self.assertEqual(logged, (0, 0, "GP4-mutex"))
        h2, _ = self.s.create_mutex(0, 0, 0x100)              # same name: ERROR_ALREADY_EXISTS
        self.assertEqual((h2, self.s.last_error), (0x4004, 183))
        self.uc.mem_write(0x200, b"other\0")
        h3, _ = self.s.create_mutex(0x40, 1, 0x200)
        self.assertEqual((h3, self.s.last_error), (0x4008, 0))
        h4, logged = self.s.create_mutex(0, 0, 0)             # unnamed mutexes never collide
        self.assertEqual((h4, self.s.last_error), (0x400C, 0))
        self.assertEqual(logged, (0, 0, ""))
        self.assertEqual(self.s.get_last_error()[0], 0)


# ---------------------------------------------------------------- real-Unicorn pairs
DS_IAT = {0x510000: "dsound.dll!#2"}
CB_OK, CB_STOP, CB_READ = 0x401100, 0x401120, 0x401140
# BOOL __stdcall cb(guid, desc, module, ctx): TRUE continues, FALSE stops
CALLBACKS = {CB_OK: bytes.fromhex("b801000000 c21000"),          # mov eax,1; ret 0x10
             CB_STOP: bytes.fromhex("33c0 c21000"),              # xor eax,eax; ret 0x10
             CB_READ: bytes.fromhex("8b442408 8b08 8bc1 c21000")}  # read [desc] back, TRUE


def ds_enum(cb: int, ctx: int = 0x2A) -> bytes:
    # push ctx; push cb; call [DirectSoundEnumerateA]; ret
    return bytes([0x6A, ctx, 0x68]) + struct.pack("<I", cb) + bytes.fromhex("ff1500005100 c3")


def run_pair(original: bytes, reconstruction: bytes, spec: str, imports=None, data=None) -> dict:
    gp4, dll = images(original, reconstruction, data)
    if imports:
        gp4.imports = dict(imports)
    with patch("gp4re.config.oracle", side_effect=CFG.__getitem__):
        return differential(gp4, dll, Impl(TARGET, 0x10001000, "synthetic", spec), parse(spec),
                            fpucw=0x037F, cases=4, function_starts={TARGET, INIT})


class DsoundEnumEmuTests(unittest.TestCase):
    SPEC = "cdecl() -> u32; comfail=off"

    def test_identical_enumeration_passes(self):
        r = run_pair(ds_enum(CB_OK), ds_enum(CB_OK), self.SPEC, DS_IAT, CALLBACKS)
        self.assertEqual(r["status"], "pass", r)

    def test_callback_reads_the_record(self):
        # the callback dereferences the enumerated pointer: it must be mapped and identical
        r = run_pair(ds_enum(CB_READ), ds_enum(CB_READ), self.SPEC, DS_IAT, CALLBACKS)
        self.assertEqual(r["status"], "pass", r)

    def test_a_different_callback_is_a_mismatch(self):
        r = run_pair(ds_enum(CB_OK), ds_enum(CB_STOP), self.SPEC, DS_IAT, CALLBACKS)
        self.assertEqual(r["status"], "fail", r)
        self.assertIn("import call", r["mismatch"])

    def test_null_callback_passes(self):
        r = run_pair(ds_enum(0), ds_enum(0), self.SPEC, DS_IAT, CALLBACKS)
        self.assertEqual(r["status"], "pass", r)


CB_OK8, CB_NEST = 0x401100, 0x401130   # 2-argument callbacks (ret 8)


def _enum_devices_body() -> bytes:
    # mov eax,[esp+4]; mov ecx,[eax]; push 1; push 0; push CB_OK8; push 4; push eax; call [ecx+0x10]; ret
    return bytes.fromhex("8b442404 8b08 6a01 6a0068") + struct.pack("<I", CB_OK8) + bytes.fromhex("6a0450 ff5110 c3")


def _enum_devices_nested() -> bytes:
    # EnumDevices(..., CB_NEST, pvRef=device, 1): the callback runs EnumObjects on the device
    return bytes.fromhex("8b442404 8b542408 8b08 6a01 52 68") + struct.pack("<I", CB_NEST) \
        + bytes.fromhex("6a0450 ff5110 c3")


def _enum_objects_body() -> bytes:
    # mov eax,[esp+4]; mov ecx,[eax]; push 3; push 0; push CB_OK8; push eax; call [ecx+0x10]; ret
    return bytes.fromhex("8b442404 8b08 6a03 6a0068") + struct.pack("<I", CB_OK8) + bytes.fromhex("50 ff5110 c3")


DINPUT_CALLBACKS = {
    CB_OK8: bytes.fromhex("b801000000 c20800"),                   # mov eax,1; ret 8
    # nested: cb(inst, pvRef): EnumObjects(this=pvRef, CB_OK8, 0, 3); mov eax,1; ret 8
    CB_NEST: bytes.fromhex("8b442408 8b08 6a03 6a0068") + struct.pack("<I", CB_OK8)
             + bytes.fromhex("50 ff5110 b801000000 c20800"),
}


class ComEnumEmuTests(unittest.TestCase):
    DIN = "cdecl(ptr[16]:com=IDirectInput8A) -> u32; comfail=off"
    DIDEV = "cdecl(ptr[16]:com=IDirectInputDevice8A) -> u32; comfail=off"
    BOTH = "cdecl(ptr[16]:com=IDirectInput8A, ptr[16]:com=IDirectInputDevice8A) -> u32; comfail=off"

    def test_enum_devices_identical_passes(self):
        r = run_pair(_enum_devices_body(), _enum_devices_body(), self.DIN, None, DINPUT_CALLBACKS)
        self.assertEqual(r["status"], "pass", r)

    def test_enum_objects_identical_passes(self):
        r = run_pair(_enum_objects_body(), _enum_objects_body(), self.DIDEV, None, DINPUT_CALLBACKS)
        self.assertEqual(r["status"], "pass", r)

    def test_nested_enum_objects_inside_enum_devices(self):
        r = run_pair(_enum_devices_nested(), _enum_devices_nested(), self.BOTH, None, DINPUT_CALLBACKS)
        self.assertEqual(r["status"], "pass", r)

    def test_different_enum_flags_fail(self):
        # dwFlags 3 vs 1: the call logs must differ even though the callbacks behave alike
        recon = bytes.fromhex("8b442404 8b542408 8b08 6a03 52 68") + struct.pack("<I", CB_NEST) \
            + bytes.fromhex("6a0450 ff5110 c3")
        r = run_pair(_enum_devices_nested(), recon, self.BOTH, None, DINPUT_CALLBACKS)
        self.assertEqual(r["status"], "fail", r)


# ---------------------------------------------------------------- layouts
class FileLayoutTests(unittest.TestCase):
    def pointee(self, g, buf, off):
        a = struct.unpack_from("<I", buf, off)[0]
        return a, next((d for b, d in g.buffers if b == a), None)

    def check_filex(self, data: bytes):
        self.assertEqual(len(data), 0x60)
        self.assertIn(struct.unpack_from("<i", data, 0x4)[0], (0, 2, 8))
        self.assertIn(struct.unpack_from("<I", data, 0xc)[0], (0x1, 0x9))
        self.assertIn(struct.unpack_from("<i", data, 0x10)[0], (0, 1, 2))
        self.assertEqual(struct.unpack_from("<i", data, 0x18)[0], 0x1000)

    def test_crt_filex(self):
        for seed in range(8):
            g = CaseGen(parse("cdecl() -> void"), 0xF11E + seed)
            buf = g.layout("crt_filex", 0x60)
            self.check_filex(bytes(buf))
            for off in (0x0, 0x8):                    # _ptr and _base: always allocated
                p, _ = self.pointee(g, bytes(buf), off)
                self.assertTrue(p)
            p, _ = self.pointee(g, bytes(buf), 0x20)  # _lock: nptr, may be 0

    def test_crt_filex_nul_has_a_zero_within_cnt_after_the_header_reads(self):
        for seed in range(8):
            g = CaseGen(parse("cdecl() -> void"), 0xF11E + seed)
            buf = bytes(g.layout("crt_filex_nul", 0x60))
            self.assertGreaterEqual(struct.unpack_from("<i", buf, 0x4)[0], 151)
            p, data = self.pointee(g, buf, 0x0)
            self.assertTrue(p)
            self.assertNotEqual(data[149], 0)
            self.assertEqual(data[150], 0)

    def test_crt_filex_pair(self):
        for seed in range(4):
            g = CaseGen(parse("cdecl() -> void"), 0xF11E + seed)
            pair = bytes(g.layout("crt_filex_pair", 8))
            self.assertEqual(len(pair), 8)
            for off in (0, 4):
                p, data = self.pointee(g, pair, off)
                self.assertTrue(p)
                self.check_filex(data)

    def test_crt_stream_table_globals(self):
        image = bytearray(0x10000)
        sections = [Section(".data", 0x00B40000, 0x10000, 0x10000, 0xC0000040, 0, True)]
        binary = Binary(Path("synthetic.exe"), b"", 0x00B40000, 0x00B40000, image, sections)
        for seed in range(4):
            g = CaseGen(parse("cdecl() -> void"), 0x57 + seed)
            values = dict(input_layouts.global_buffers(g, "crt_stream_table_00b476f8", binary))
            for k in range(8):
                addr = 0x00B476F8 + 4 * k
                self.assertIn(addr, values)
                p = struct.unpack("<I", values[addr])[0]
                data = next((d for b, d in g.buffers if b == p), None)
                self.assertIsNotNone(data)
                self.check_filex(data)
            self.assertIn(struct.unpack("<I", values[0x00B4771C])[0], (0, 1))

    def test_crt_stream_table_nul_enables_a_large_in_memory_stream(self):
        image = bytearray(0x10000)
        sections = [Section(".data", 0x00B40000, 0x10000, 0x10000, 0xC0000040, 0, True)]
        binary = Binary(Path("synthetic.exe"), b"", 0x00B40000, 0x00B40000, image, sections)
        g = CaseGen(parse("cdecl() -> void"), 0x57)
        values = dict(input_layouts.global_buffers(g, "crt_stream_table_nul_00b476f8", binary))
        self.assertEqual(struct.unpack("<I", values[0x00B4771C])[0], 1)
        p = struct.unpack("<I", values[0x00B476F8])[0]
        data = next((d for b, d in g.buffers if b == p), None)
        self.assertIsNotNone(data)
        buf_p, buf = self.pointee(g, data, 0x0)
        self.assertTrue(buf_p)
        self.assertNotEqual(buf[149], 0)
        self.assertEqual(buf[150], 0)

    def test_dsstream_field_1c_is_the_filex_pair(self):
        g = CaseGen(parse("cdecl() -> void"), 0x5AE)
        buf = bytes(g.layout("dsstream_005ae660", 0x260))
        pair, pair_data = self.pointee(g, buf, 0x1C)
        self.assertTrue(pair)
        self.assertEqual(len(pair_data), 8)
        for off in (0, 4):
            p, data = self.pointee(g, pair_data, off)
            self.assertTrue(p)
            self.check_filex(data)


if __name__ == "__main__":
    unittest.main()
