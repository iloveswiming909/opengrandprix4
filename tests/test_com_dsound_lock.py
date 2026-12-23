"""Pinned COM object state (com=<iface>{k=v}), block-aligned IDirectSoundBuffer::GetCurrentPosition
and the stream-channel layouts for 0x005ae660 / 0x005ae6a0 (docs/laptop/models/directsound-lock.md).

The synthetic x86 pairs run in the real oracle on synthetic images: the original and the
reconstruction call the modelled buffer methods; identical code must pass, a different value
written into the lock region must fail.
"""
from __future__ import annotations

import struct
import unittest
from unittest.mock import patch

from gp4re.com import parse_com_fill
from gp4re.emu import CaseGen, Impl, differential
from gp4re.spec import SpecError, parse

from test_emu_soundness import INIT, TARGET, images   # tests/ is on sys.path (rootdir conftest-less)

# Coverage thresholds are off: the point of these tests is the pinned-state mechanics, not
# branch coverage of a synthetic body (n==0 is a one-in-4096 draw and would make "pass" flaky).
CFG = {"init_calls": [INIT], "max_cases": 8, "time_budget_s": 2,
       "min_block_coverage": 0.0, "min_branch_coverage": 0.0, "ni_cases": 1}

BUF = "ptr[16]:com=IDirectSoundBuffer8{length=0x4000}"
LOCK_SPEC = f"cdecl({BUF}, u32{{=0,4,0x1000,0x3ff8,0x3ffc}}) -> void; comfail=off:Lock+GetCurrentPosition"
CHECK_SPEC = f"cdecl({BUF}) -> u32; comfail=off"


def run(original: bytes, reconstruction: bytes, spec: str) -> dict:
    gp4, dll = images(original, reconstruction)
    with patch("gp4re.config.oracle", side_effect=CFG.__getitem__):
        return differential(gp4, dll, Impl(TARGET, 0x10001000, "synthetic", spec), parse(spec),
                            fpucw=0x037F, cases=4, function_starts={TARGET, INIT})


def ds_stream_update(value: int) -> bytes:
    """0x005ae6a0's Lock pattern: GetCurrentPosition(&play, &write), n = play-wp-4 wrapped to
    0x4000-wp+play-4 when negative; if n: Lock(wp, n, &p1,&n1,&p2,&n2, 0), *(u32*)p1 = value,
    Unlock(p1, n1, p2, n2)."""
    # locals [esp+0x00..]: p1 n1 p2 n2 play write n; args: buf [esp+0x24], wp [esp+0x28]
    write = bytes.fromhex("c700") + struct.pack("<I", value)                    # mov dword [eax], value
    lock = (bytes.fromhex("89442418"                        # mov [esp+0x18],eax  ; n
                          "8b442424 8b08"                   # mov eax,[esp+0x24]; mov ecx,[eax]
                          "6a00"                            # push 0            ; dwFlags
                          "8d542410 52"                     # push &n2
                          "8d542410 52"                     # push &p2
                          "8d542410 52"                     # push &n1
                          "8d542410 52"                     # push &p1
                          "8b54242c 52"                     # push n
                          "8b542440 52"                     # push wp
                          "50"                              # push this
                          "ff512c"                          # call [ecx+0x2c]   ; Lock
                          "8b0424 85c0")                    # mov eax,[esp] (p1); test eax,eax
            + b"\x74" + bytes([len(write)]) + write         # jz over the write when p1 is NULL
            + bytes.fromhex("8b442424 8b08"                 # buf; vtable
                            "8b54240c 52"                   # push n2
                            "8b54240c 52"                   # push p2
                            "8b54240c 52"                   # push n1
                            "8b54240c 52"                   # push p1
                            "8b442434 50"                   # push this
                            "ff514c"))                      # call [ecx+0x4c]   ; Unlock
    wrap = bytes.fromhex("b800400000 2b442428 03442410 83e804")   # n = 0x4000 - wp + play - 4
    return (bytes.fromhex("83ec20 33c0"                     # sub esp,0x20; xor eax,eax
                          "89442400 89442404 89442408"      # p1 = n1 = p2 = 0
                          "8944240c 89442410 89442414"      # n2 = play = write = 0
                          "8b442424 8b08"                   # buf; vtable
                          "8d542414 52"                     # push &write
                          "8d542414 52"                     # push &play (esp moved by the push)
                          "50"                              # push this
                          "ff5110"                          # call [ecx+0x10]   ; GetCurrentPosition
                          "8b442410"                        # mov eax,[esp+0x10]; play
                          "2b442428"                        # sub eax,[esp+0x28]; - wp
                          "83e804")                         # sub eax,4         ; n = play-wp-4
            + b"\x79" + bytes([len(wrap)]) + wrap           # jns over the wrap correction
            + bytes.fromhex("85c0")                         # test eax,eax
            + b"\x74" + bytes([len(lock)]) + lock           # n == 0: early return
            + bytes.fromhex("83c420 c3"))                   # add esp,0x20; ret


def caps_positions_ok() -> bytes:
    """return 0 iff GetCaps reports dwBufferBytes == 0x4000 and both GetCurrentPosition cursors
    are 4-aligned and below 0x4000 (pinned length + wfx nBlockAlign invariants); 1 otherwise."""
    code = bytearray()
    jcc = []

    def emit(hexbytes: str):
        code.extend(bytes.fromhex(hexbytes))

    def jump(op: str):
        emit(op)
        jcc.append(len(code))
        code.append(0)

    emit("83ec30")                                        # sub esp,0x30: caps [esp..0x13], play +0x18, write +0x1c
    emit("c7042414000000")                                # mov dword [esp], 20        ; DSCAPS.dwSize
    emit("c744241800000000 c744241c00000000")             # play = write = 0
    emit("8b442434 8b08 8d1424 52 50 ff510c")             # GetCaps(&caps)             ; buf at [esp+0x34]
    emit("817c240800400000")                              # cmp dword [esp+8], 0x4000  ; dwBufferBytes
    jump("75")                                            # jne bad
    emit("8b442434 8b08 8d54241c 52 8d54241c 52 50 ff5110")   # GetCurrentPosition(&play, &write)
    for off in (0x18, 0x1c):
        emit(f"8b4424{off:02x}")                          # mov eax,[esp+off]
        emit("a903000000")                                # test eax,3
        jump("75")                                        # jnz bad: not block-aligned
        emit("3d00400000")                                # cmp eax,0x4000
        jump("73")                                        # jae bad: outside the buffer
    emit("33c0 83c430 c3")                                # return 0
    for p in jcc:
        code[p] = len(code) - (p + 1)
    emit("b801000000 83c430 c3")                          # bad: return 1
    return bytes(code)


class ParseComFillTests(unittest.TestCase):
    def test_plain(self):
        self.assertEqual(parse_com_fill("com=IDirectSoundBuffer8"), ("IDirectSoundBuffer8", {}))

    def test_pins(self):
        self.assertEqual(parse_com_fill("com=IDirectSoundBuffer8{length=0x4000}"),
                         ("IDirectSoundBuffer8", {"length": 0x4000}))
        self.assertEqual(parse_com_fill("com=IDirectSoundBuffer8{length=0x4000,flags=24,primary=1}"),
                         ("IDirectSoundBuffer8", {"length": 0x4000, "flags": 24, "primary": 1}))
        self.assertEqual(parse_com_fill("com=IDirect3DTexture8{fmt=23|24}"),
                         ("IDirect3DTexture8", {"fmt": (23, 24)}))

    def test_choice_pin_is_resolved_per_case(self):
        spec = parse("cdecl(ptr[16]:com=IDirect3DTexture8{w=256,h=256,levels=1,fmt=23|24}) -> void")
        seen = set()
        for seed in range(8):
            g = CaseGen(spec, 0x1000 + seed)
            kind, obj = g.value(spec.args[0])
            self.assertEqual(kind, "int")
            pin = g.com_pins[obj]
            self.assertEqual((pin["w"], pin["h"], pin["levels"]), (256, 256, 1))
            self.assertIn(pin["fmt"], (23, 24))
            seen.add(pin["fmt"])
        self.assertEqual(seen, {23, 24})

    def test_bad_syntax(self):
        for bad in ("IDirectSoundBuffer8", "com=", "com=IDirectSoundBuffer8{}",
                    "com=IDirectSoundBuffer8{length}", "com=IDirectSoundBuffer8{=4}",
                    "com=IDirectSoundBuffer8{1a=4}", "com=IDirectSoundBuffer8{length=zz}",
                    "com=IDirectSoundBuffer8{length=0x4000", "com=IDirectSoundBuffer8{length=0x4000}}"):
            with self.assertRaises(ValueError, msg=bad):
                parse_com_fill(bad)

    def test_unknown_interface(self):
        with self.assertRaises(ValueError):
            parse_com_fill("com=IDirectPlay8Peer{length=4}")
        with self.assertRaises(ValueError):
            parse_com_fill("com=IDirectPlay8Peer")


class SpecFillTests(unittest.TestCase):
    def test_pinned_fill_parses(self):
        parse(f"cdecl({BUF}) -> void")

    def test_pinned_fill_inside_inline_buffer(self):
        parse("cdecl(ptr[64]:{0:ptr[16]:com=IDirectSoundBuffer8{length=0x4000}}) -> void")

    def test_bad_pin_is_a_spec_error(self):
        with self.assertRaises(SpecError):
            parse("cdecl(ptr[16]:com=IDirectSoundBuffer8{length=zz}) -> void")
        with self.assertRaises(SpecError):
            parse("cdecl(ptr[16]:com=IDirectPlay8Peer{length=4}) -> void")


class DsoundLockEmuTests(unittest.TestCase):
    def test_identical_code_passes(self):
        res = run(ds_stream_update(0x11), ds_stream_update(0x11), LOCK_SPEC)
        self.assertEqual(res["status"], "pass", res)
        self.assertEqual(res["invalid"], 0, res)

    def test_different_lock_write_fails(self):
        res = run(ds_stream_update(0x11), ds_stream_update(0x22), LOCK_SPEC)
        self.assertEqual(res["status"], "fail", res)
        self.assertIn("mismatch", res)

    def test_pinned_caps_and_aligned_positions(self):
        # the reconstruction makes the same two calls (identical call log) but returns 0
        # unconditionally: a pass means every generated case had dwBufferBytes == 0x4000
        # and 4-aligned cursors below it
        recon = bytes.fromhex("83ec30"
                              "c7042414000000"                            # mov dword [esp], 20
                              "c744241800000000 c744241c00000000"         # play = write = 0
                              "8b442434 8b08 8d1424 52 50 ff510c"         # GetCaps(&caps)
                              "8b442434 8b08 8d54241c 52 8d54241c 52 50 ff5110"   # GetCurrentPosition
                              "33c0 83c430 c3")                           # return 0
        res = run(caps_positions_ok(), recon, CHECK_SPEC)
        self.assertEqual(res["status"], "pass", res)


class DsStreamLayoutTests(unittest.TestCase):
    def pointee(self, g, buf, off):
        a = struct.unpack_from("<I", buf, off)[0]
        return a, next(d for b, d in g.buffers if b == a)

    def test_channel_layout(self):
        g = CaseGen(parse("cdecl() -> void"), 0x5AE)
        buf = g.layout("dsstream_005ae660", 0x260)
        self.assertGreaterEqual(len(buf), 0x260)
        pair, pair_data = self.pointee(g, buf, 0x25c)
        self.assertTrue(pair)
        ptrs = struct.unpack("<2I", pair_data[:8])
        live = [p for p in ptrs if p]
        self.assertTrue(live)
        for p in live:                       # every non-null stream buffer pins length = 0x4000
            self.assertEqual(g.com_pins.get(p), {"length": 0x4000})
        self.assertEqual(len(g.com_pins), len(live))
        _, wp = self.pointee(g, buf, 0x24)
        for v in struct.unpack("<2I", wp[:8]):          # writePos[i]: 4-aligned, below the size
            self.assertEqual(v % 4, 0)
            self.assertLess(v, 0x4000)
        _, size = self.pointee(g, buf, 0x28)
        self.assertEqual(struct.unpack("<2I", size[:8]), (0x4000, 0x4000))   # size[i] == length


if __name__ == "__main__":
    unittest.main()
