"""Small, real-Unicorn counterexamples for the acceptance oracle.

Synthetic images contain no game assets and require neither MSVC nor analysis
state. Each failure exercises executable x86 rather than mocking the oracle.
"""
from __future__ import annotations

import struct
import random
import unittest
from pathlib import Path
from unittest.mock import patch

from gp4re.binary import Binary, Section
from gp4re.emu import (CaseGen, Impl, Machine, PAGE, STACK_LO, _float_equal, caller_stack_difference,
                       compare_pages, differential)
from gp4re.spec import SpecError, parse


BASE, TARGET, INIT, DLL, IMPL = 0x400000, 0x401000, 0x527453, 0x10000000, 0x10001000
DATA = 0x528000


def images(original: bytes, reconstruction: bytes, data: dict[int, bytes] | None = None):
    game = bytearray(0x129000)
    game[TARGET - BASE: TARGET - BASE + len(original)] = original
    game[INIT - BASE] = 0xC3
    for addr, raw in (data or {}).items():
        game[addr - BASE: addr - BASE + len(raw)] = raw
    recon = bytearray(0x3000)
    recon[IMPL - DLL: IMPL - DLL + len(reconstruction)] = reconstruction
    code = Section(".text", TARGET, 0x127000, 0x127000, 0x60000020, 0, True)
    data_sec = Section(".data", DATA, 0x1000, 0x1000, 0xC0000040, 0, True)
    dcode = Section(".text", IMPL, 0x2000, 0x2000, 0x60000020, 0, True)
    return (Binary(Path("synthetic-gp4.exe"), b"", BASE, TARGET, game, [code, data_sec]),
            Binary(Path("synthetic-recon.dll"), b"", DLL, IMPL, recon, [dcode]))


class OracleSoundnessTests(unittest.TestCase):
    def run_pair(self, original, reconstruction, spec, *, data=None, settings=None, heavy=None,
                 starts=None, original_only=False):
        cfg = {"init_calls": [INIT], "max_cases": 4, "time_budget_s": 2,
               "min_block_coverage": 0.90, "min_branch_coverage": 0.70, "ni_cases": 1}
        cfg.update(settings or {})
        gp4, dll = images(original, reconstruction, data)
        rec = Impl(TARGET, IMPL, "synthetic", spec)
        with patch("gp4re.config.oracle", side_effect=cfg.__getitem__), \
                patch("gp4re.emu._heavy", return_value=heavy):
            return differential(gp4, dll, rec, parse(spec), fpucw=0x037F, cases=2,
                                function_starts=starts or {TARGET, INIT}, original_only=original_only)

    def run_with_imports(self, original, reconstruction, spec, imports):
        cfg = {"init_calls": [INIT], "max_cases": 4, "time_budget_s": 2,
               "min_block_coverage": 0.90, "min_branch_coverage": 0.70, "ni_cases": 1}
        gp4, dll = images(original, reconstruction)
        gp4.imports = dict(imports)
        rec = Impl(TARGET, IMPL, "synthetic", spec)
        with patch("gp4re.config.oracle", side_effect=cfg.__getitem__):
            return differential(gp4, dll, rec, parse(spec), fpucw=0x037F, cases=2,
                                function_starts={TARGET, INIT})

    HEAP_IAT = {0x510000: "kernel32.dll!GetProcessHeap", 0x510004: "kernel32.dll!HeapAlloc",
                0x510008: "kernel32.dll!OutputDebugStringA", 0x51000C: "kernel32.dll!Sleep"}

    @staticmethod
    def alloc_code(size: int, flags: int, tail: bytes) -> bytes:
        # call [GetProcessHeap]; push size; push flags; push eax; call [HeapAlloc]; <tail>
        return (bytes.fromhex("ff1500005100") + bytes([0x6A, size, 0x6A, flags, 0x50]) +
                bytes.fromhex("ff1504005100") + tail)

    def test_modelled_heap_alloc_runs_and_is_reported(self):
        code = self.alloc_code(0x10, 8, bytes.fromhex("c7002a000000c3"))   # mov dword [eax],42; ret
        r = self.run_with_imports(code, code, "cdecl() -> u32", self.HEAP_IAT)
        self.assertEqual(r["status"], "pass", r)
        self.assertEqual(set(r["import_models"]), {"GetProcessHeap", "HeapAlloc"})

    def test_heap_validate_answers_for_the_whole_heap_only(self):
        # push p; push 0; call [GetProcessHeap]; push eax; call [HeapValidate]; ret
        code = lambda p: (b"\x68" + struct.pack("<I", p) + bytes.fromhex("6a00" "ff1500005100" "50" "ff1510005100" "c3"))
        iat = dict(self.HEAP_IAT) | {0x510010: "kernel32.dll!HeapValidate"}
        r = self.run_with_imports(code(0), code(0), "cdecl() -> u32", iat)
        self.assertEqual(r["status"], "pass", r)
        r = self.run_with_imports(code(0x20001000), code(0x20001000), "cdecl() -> u32", iat)
        self.assertNotEqual(r["status"], "pass", r)

    def test_uninitialised_heap_bytes_are_identical_for_both_runs(self):
        code = self.alloc_code(0x10, 0, bytes.fromhex("8b00c3"))           # mov eax,[eax]; ret
        r = self.run_with_imports(code, code, "cdecl() -> u32", self.HEAP_IAT)
        self.assertEqual(r["status"], "pass", r)

    def test_unvaried_runtime_state_and_constants_leave_no_warning(self):
        # mov eax,[DATA]; ret -- one fixed data input no spec varies.
        code = bytes([0xA1]) + struct.pack("<I", DATA) + bytes([0xC3])
        data = {DATA: struct.pack("<I", 42)}
        base = self.run_pair(code, code, "cdecl() -> u32", data=data)
        self.assertEqual(base["status"], "pass", base)
        self.assertEqual(base["unvaried_inputs"], [[hex(DATA), 4]], base)
        self.assertTrue(any("unvaried data inputs" in w for w in base["warnings"]), base)

        import gp4re.emu as emu_mod
        with patch.object(emu_mod, "_RUNTIME_STATE", [(DATA, DATA + 4)]):
            runtime = self.run_pair(code, code, "cdecl() -> u32", data=data)
        self.assertEqual(runtime["status"], "pass", runtime)
        self.assertEqual(runtime["unvaried_inputs"], [], runtime)
        self.assertFalse(any("unvaried data inputs" in w for w in runtime["warnings"]), runtime)

        with patch.object(emu_mod, "_RUNTIME_STATE", []), patch.object(emu_mod, "_CONSTANTS", [(DATA, DATA + 4)]):
            constant = self.run_pair(code, code, "cdecl() -> u32", data=data)
        self.assertEqual(constant["status"], "pass", constant)
        self.assertEqual(constant["unvaried_inputs"], [], constant)
        self.assertFalse(any("unvaried data inputs" in w for w in constant["warnings"]), constant)

    def test_crt_rand_srand_intercept_runs_the_msvc_lcg(self):
        from gp4re.emu import CRT_RAND, CRT_SRAND

        def emit_call(code, target):
            pos = TARGET + len(code)
            return code + bytes([0xE8]) + struct.pack("<i", target - (pos + 5))

        # push 1; call srand; add esp,4; call rand; mov ebx,eax; call rand; ret
        code = bytearray(bytes([0x6A, 0x01]))
        code = bytearray(emit_call(code, CRT_SRAND))
        code += bytes.fromhex("83c404")
        code = bytearray(emit_call(code, CRT_RAND))
        code += bytes.fromhex("8bd8")
        code = bytearray(emit_call(code, CRT_RAND))
        code += bytes([0xC3])

        game = bytearray(0x1E0000)
        game[TARGET - BASE:TARGET - BASE + len(code)] = code
        text = Section(".text", TARGET, 0x1C8000, 0x1C8000, 0x60000020, 0, True)
        data_sec = Section(".data", DATA, 0x1000, 0x1000, 0xC0000040, 0, True)
        gp4 = Binary(Path("synthetic-gp4-crt.exe"), b"", BASE, TARGET, game, [text, data_sec])
        machine = Machine(gp4, None)
        r = machine.call(TARGET, regs={}, stack=b"", st_in=[], n_st_out=0,
                         capture_flags=False, maxinsn=1000)
        self.assertEqual(r.status, "ok", r.detail)
        state1 = (1 * 214013 + 2531011) & 0xFFFFFFFF
        state2 = (state1 * 214013 + 2531011) & 0xFFFFFFFF
        self.assertEqual(r.regs["ebx"], (state1 >> 16) & 0x7FFF)   # first rand: 41 for seed 1
        self.assertEqual(r.regs["eax"], (state2 >> 16) & 0x7FFF)
        self.assertEqual(r.regs["ecx"], state2)
        self.assertEqual(machine.stubs.crt_rand_state, state2)

        again = machine.call(TARGET, regs={}, stack=b"", st_in=[], n_st_out=0,
                             capture_flags=False, maxinsn=1000)
        self.assertEqual((again.regs["eax"], again.regs["ebx"]), (r.regs["eax"], r.regs["ebx"]),
                         "each case starts from the same seeded CRT state")

    def test_runtime_state_file_entries_load_with_evidence(self):
        import gp4re.emu as emu_mod
        with patch.object(emu_mod, "_RUNTIME_STATE", None):
            for addr in (0x009E8580, 0x009E8754, 0x009EE120, 0x00B477B0,
                         0x00B47830, 0x00B47C20, 0x00B47C40):
                self.assertTrue(emu_mod._is_runtime_state(addr), hex(addr))
            self.assertFalse(emu_mod._is_runtime_state(0x00B477B8))

    def test_heap_owned_spec_pointer_can_be_reallocated(self):
        # GetProcessHeap; ecx=heap; eax=arg0; HeapReAlloc(heap, 0, eax, 0x30); ret
        code = bytes.fromhex("ff1500005100" "8bc8" "8b442404" "6a30" "50" "6a00" "51"
                             "ff150c005100" "c3")
        imports = {0x510000: "kernel32.dll!GetProcessHeap", 0x51000C: "kernel32.dll!HeapReAlloc"}
        r = self.run_with_imports(code, code, "cdecl(ptr[0x20]:bytes@heap) -> u32", imports)
        self.assertEqual(r["status"], "pass", r)
        self.assertEqual(set(r["import_models"]), {"GetProcessHeap", "HeapReAlloc"})

    def test_heap_owned_pointer_generation_and_layout_form(self):
        from gp4re.stubs import HEAP_BASE
        spec = parse("cdecl(ptr[0x20]:bytes@heap) -> void")
        self.assertTrue(spec.args[0].t.heap)
        g = CaseGen(spec, 11)
        _, p = g.value(spec.args[0])
        self.assertGreaterEqual(p, HEAP_BASE)
        self.assertEqual(g.heap_blocks[p], 0x20)

        import json, tempfile
        import gp4re.emu as emu_mod
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "owned.json").write_text(json.dumps({"size": 8, "fields": [
                {"off": 0, "type": "ptr", "size": 0x18, "fill": "zero", "heap": True}]}))
            with patch.object(emu_mod, "LAYOUT_DIR", Path(d)):
                g = CaseGen(parse("cdecl() -> void"), 12)
                outer = g.alloc(g.fill(8, "layout=owned"))
        q = struct.unpack("<I", dict(g.buffers)[outer][:4])[0]
        self.assertEqual(g.heap_blocks[q], 0x18)

    def test_different_import_arguments_fail_even_with_equal_effects(self):
        original = self.alloc_code(0x10, 8, bytes.fromhex("c7002a000000c3"))
        recon = self.alloc_code(0x20, 8, bytes.fromhex("c7002a000000c3"))   # same pointer, same write
        r = self.run_with_imports(original, recon, "cdecl() -> u32", self.HEAP_IAT)
        self.assertEqual(r["status"], "fail", r)
        self.assertIn("import call #1", r["mismatch"])

    def test_debug_string_content_is_compared(self):
        def code(ch):   # push esp-relative string "<ch>\0": push imm32; push esp; call [OutputDebugStringA]; pop eax; ret
            return bytes([0x68, ch, 0, 0, 0, 0x54]) + bytes.fromhex("ff1508005100") + bytes.fromhex("58c3")
        same = self.run_with_imports(code(0x41), code(0x41), "cdecl() -> void", self.HEAP_IAT)
        self.assertEqual(same["status"], "pass", same)
        diff = self.run_with_imports(code(0x41), code(0x42), "cdecl() -> void", self.HEAP_IAT)
        self.assertEqual(diff["status"], "fail", diff)
        self.assertIn("OutputDebugStringA", diff["mismatch"])

    def test_an_extra_import_call_fails(self):
        original = bytes.fromhex("c3")
        recon = bytes.fromhex("6a00ff150c005100c3")   # push 0; call [Sleep]; ret
        r = self.run_with_imports(original, recon, "cdecl() -> void", self.HEAP_IAT)
        self.assertEqual(r["status"], "fail", r)
        self.assertIn("only the reconstruction", r["mismatch"])

    def test_file_models_are_a_consistent_seeded_file_system(self):
        from gp4re.stubs import ImportStubs, INVALID_HANDLE

        class FakeUc:   # flat memory at 0x1000..0x9000 for the model methods
            def __init__(self):
                self.mem = bytearray(0x8000)
            def mem_read(self, a, n):
                return self.mem[a - 0x1000:a - 0x1000 + n]
            def mem_write(self, a, data):
                self.mem[a - 0x1000:a - 0x1000 + len(data)] = data

        def session(seed):
            uc = FakeUc()
            uc.mem_write(0x1000, b"race.dat\0")
            s = ImportStubs(uc, lambda a, n: None, (0x7000, 0x9000))
            for k in range(40):          # find a seed offset where the open succeeds
                s.reset(seed + k)
                h, _ = s.create_file(0x1000, 0x80000000, 1, 0, 3, 0x80, 0)
                if h != INVALID_HANDLE:
                    break
            size, _ = s.get_file_size(h, 0)
            ok, _ = s.read_file(h, 0x2000, 0x10, 0x1f00, 0)
            got = struct.unpack("<I", bytes(uc.mem_read(0x1f00, 4)))[0]
            pos, _ = s.set_file_pointer(h, 0xFFFFFFFC, 0, 2)          # 4 bytes before the end
            closed, _ = s.close_handle(h)
            again, _ = s.read_file(h, 0x2000, 4, 0x1f00, 0)          # closed handle: fails
            return size, ok, got, pos, closed, again, bytes(uc.mem_read(0x2000, got)), list(s.log)

        a, b = session(7), session(7)
        self.assertEqual(a, b)                                           # deterministic per seed
        size, ok, got, pos, closed, again, data, _ = a
        self.assertEqual((ok, closed, again), (1, 1, 0))
        self.assertEqual(got, min(0x10, size))
        self.assertEqual(pos, size - 4 if size >= 4 else INVALID_HANDLE)

    def test_read_file_valid_handle_has_a_seeded_failure_mode(self):
        from gp4re.stubs import ERROR_IO_DEVICE, ImportStubs, _File

        class FakeUc:
            def __init__(self):
                self.mem = {}
            def mem_read(self, a, n):
                return bytes(self.mem.get(a + i, 0) for i in range(n))
            def mem_write(self, a, data):
                for i, b in enumerate(data):
                    self.mem[a + i] = b

        outcomes = []
        for seed in range(32):
            uc = FakeUc()
            s = ImportStubs(uc, lambda a, n: None, (0x7000, 0x9000))
            s.reset(seed)
            s.files[0x1000] = _File(b"abcdef")
            uc.mem_write(0x1f00, b"\xff\xff\xff\xff")
            uc.mem_write(0x2000, b"XXXX")
            ok, _ = s.read_file(0x1000, 0x2000, 4, 0x1f00, 0)
            outcomes.append((ok, struct.unpack("<I", bytes(uc.mem_read(0x1f00, 4)))[0],
                             bytes(uc.mem_read(0x2000, 4)), s.files[0x1000].pos, s.last_error))
        self.assertTrue(any(x[0] == 1 for x in outcomes))
        self.assertTrue(any(x[0] == 0 for x in outcomes))
        fail = next(x for x in outcomes if x[0] == 0)
        self.assertEqual(fail[1:], (0, b"XXXX", 0, ERROR_IO_DEVICE))
        ok = next(x for x in outcomes if x[0] == 1)
        self.assertEqual(ok[1:], (4, b"abcd", 4, 0))

    def test_read_file_failure_draws_do_not_change_other_stub_streams(self):
        from gp4re.stubs import ImportStubs, _File

        class FakeUc:
            def mem_read(self, a, n):
                return bytes(n)
            def mem_write(self, a, data):
                pass

        def clock_after_read(with_read):
            s = ImportStubs(FakeUc(), lambda a, n: None, (0x7000, 0x9000))
            s.reset(9)
            if with_read:
                s.files[0x1000] = _File(b"abcdef")
                s.read_file(0x1000, 0x2000, 4, 0, 0)
            return s.tick()[0]

        self.assertEqual(clock_after_read(False), clock_after_read(True))

    def test_preopened_handles_are_seeded_files_and_others_are_invalid(self):
        from gp4re.stubs import ImportStubs, INVALID_HANDLE

        class FakeUc:
            def __init__(self):
                self.mem = bytearray(0x100)
            def mem_read(self, a, n):
                return self.mem[a:a + n]
            def mem_write(self, a, d):
                self.mem[a:a + len(d)] = d

        s = ImportStubs(FakeUc(), lambda a, n: None, (0x80, 0x100))
        size, _ = s.get_file_size(0x3000, 0)            # opened by a caller before this run
        self.assertNotEqual(size, INVALID_HANDLE)
        self.assertEqual(s.close_handle(0x3000)[0], 1)
        self.assertEqual(s.get_file_size(0x3000, 0)[0], INVALID_HANDLE)   # closed stays closed
        self.assertEqual(s.get_file_size(0x5000, 0)[0], INVALID_HANDLE)   # never opened anywhere

    def test_written_file_content_is_logged(self):
        from gp4re.stubs import ImportStubs

        class FakeUc:
            def __init__(self, data):
                self.mem = bytearray(0x100); self.mem[:len(data)] = data
            def mem_read(self, a, n):
                return self.mem[a:a + n]
            def mem_write(self, a, d):
                self.mem[a:a + len(d)] = d

        logs = []
        for content in (b"lap1", b"lap2"):
            s = ImportStubs(FakeUc(content), lambda a, n: None, (0x80, 0x100))
            s.files[0x1000] = __import__("gp4re.stubs", fromlist=["_File"])._File(b"")
            logs.append(s.write_file(0x1000, 0, 4, 0x40, 0)[1])
        self.assertNotEqual(logs[0], logs[1])

    MOVE_IAT = {0x510000: "kernel32.dll!MoveFileA"}

    @staticmethod
    def move_file_code(dst_char: int) -> bytes:
        # build "a\0" and "<dst>\0" on the stack, then MoveFileA("a", dst) through the IAT;
        # stdcall: the stub pops its two arguments, the two string dwords are the caller's
        return (bytes([0x68, dst_char, 0, 0, 0, 0x68, 0x61, 0, 0, 0])
                + bytes.fromhex("8bc4 8d4c2404 51 50 ff1500005100 83c408 c3"))

    def test_move_file_paths_are_compared(self):
        same = self.run_with_imports(self.move_file_code(0x62), self.move_file_code(0x62),
                                     "cdecl() -> void", self.MOVE_IAT)
        self.assertNotEqual(same["status"], "fail", same)
        diff = self.run_with_imports(self.move_file_code(0x62), self.move_file_code(0x63),
                                     "cdecl() -> void", self.MOVE_IAT)
        self.assertEqual(diff["status"], "fail", diff)
        self.assertIn("MoveFileA", diff["mismatch"])

    def test_move_file_is_seeded_and_deterministic(self):
        from gp4re.stubs import ImportStubs

        class FakeUc:
            def __init__(self):
                self.mem = bytearray(0x100)
            def mem_read(self, a, n):
                return self.mem[a:a + n]
            def mem_write(self, a, d):
                self.mem[a:a + len(d)] = d

        def session(seed):
            uc = FakeUc()
            uc.mem_write(0x20, b"f1system.txt\0")
            uc.mem_write(0x40, b"f1system.bak\0")
            s = ImportStubs(uc, lambda a, n: None, (0x80, 0x100))
            s.reset(seed)
            return s.move_file(0x20, 0x40)

        outcomes = [session(seed) for seed in range(24)]
        self.assertEqual(outcomes, [session(seed) for seed in range(24)])     # deterministic per seed
        oks, logged = zip(*outcomes)
        self.assertIn(1, oks)
        self.assertIn(0, oks)
        self.assertEqual(set(logged), {("f1system.txt", "f1system.bak")})     # both paths in every log

    def test_machine_call_wall_timeout_bounds_a_hanging_run(self):
        # jmp $ (the wild-pointer corruption class: without a wall timeout one case can sit in
        # emu_start until the multi-million-instruction cap, long past the gate's wall budget).
        import time
        game, _ = images(bytes.fromhex("ebfe"), bytes.fromhex("c3"))
        machine = Machine(game, None, fpucw=0x037F)
        machine.reset()
        emu_start = machine.uc.emu_start
        timeouts = []
        def timed_emu_start(*args, **kwargs):
            timeouts.append(kwargs.get("timeout"))
            return emu_start(*args, **kwargs)
        machine.uc.emu_start = timed_emu_start
        start = time.perf_counter()
        result = machine.call(TARGET, regs={}, stack=b"", st_in=[], n_st_out=0,
                              capture_flags=False, maxinsn=100_000_000, timeout_ms=5)
        elapsed = time.perf_counter() - start
        self.assertEqual(result.status, "timeout")
        self.assertEqual(timeouts, [5000])
        self.assertGreaterEqual(elapsed, 0.005)
        self.assertLess(elapsed, 1.0)

    def test_skipping_plain_instructions_changes_no_result(self):
        # _on_code returns early for instructions this run has found to need nothing. A loop whose late rounds
        # branch, store and fill by rep: the result must be the one of a machine that never skips.
        class Never(set):
            def add(self, x):
                pass
        loop = bytes.fromhex("56 57 31c0 b9 0a000000"          # push esi; push edi; xor eax,eax; mov ecx,10
                             "01c8 83f9 03 75 0c"              # L: add eax,ecx; cmp ecx,3; jne N
                             "a3 00805200 c605 04805200 07"    # mov [0x528000],eax; mov byte [0x528004],7
                             "49 75 ec"                        # N: dec ecx; jne L
                             "51 bf 10805200 b9 04000000 f3ab 59 5f 5e c3".replace(" ", ""))
        wrong = loop.replace(b"\x04\x80\x52\x00\x07", b"\x04\x80\x52\x00\x08")
        for ours, status in ((loop, "pass"), (wrong, "fail")):
            fast = self.run_pair(loop, ours, "cdecl() -> u32")
            with patch.object(Machine, "_on_code", autospec=True, side_effect=self._never_skip(Machine._on_code, Never)):
                slow = self.run_pair(loop, ours, "cdecl() -> u32")
            self.assertEqual(fast["status"], status, fast)
            drop = lambda r: {k: v for k, v in r.items() if "seconds" not in k and "time" not in k}
            self.assertEqual(drop(fast), drop(slow))

    @staticmethod
    def _never_skip(on_code, empty):
        def run(machine, *args):
            machine.plain_insns = empty()
            return on_code(machine, *args)
        return run

    def test_a_modelled_call_knows_the_captured_stack(self):
        # replay runs on the captured stack: a buffer there is compared by its bytes, as on the gate's own stack
        from gp4re import calleemodel
        callee = 0x401100
        def code(frame):      # sub esp,frame; mov dword [esp],5; push esp; call callee; add esp,frame+4; ret
            out = bytes([0x83, 0xEC, frame]) + bytes.fromhex("c7042405000000 54".replace(" ", ""))
            out += b"\xE8" + struct.pack("<i", callee - (TARGET + len(out) + 5))
            return out + bytes([0x83, 0xC4, frame + 4, 0xC3])
        seen = []
        for frame in (8, 24):
            machine = Machine(images(code(frame), b"\xC3")[0], None, fpucw=0x037F)
            machine.reset()
            machine.callee_models = {callee: calleemodel.Model(callee, {"evidence": "test", "args": ["ptr:4"]})}
            machine._map(0x00190000, bytes(0x10000))
            r = machine.call(TARGET, regs={}, stack=b"", st_in=[], n_st_out=0, capture_flags=False, maxinsn=100,
                             esp_at=0x0019F004, stack_top=0x001A0000)
            self.assertEqual(r.status, "ok", r.detail)
            seen.append([x[:3] for x in machine.stubs.log if x[0] == "model"])
        self.assertEqual(seen[0][0][2][0], "stack")
        self.assertEqual(*seen)

    def test_timeout_reports_hotspot_function(self):
        callee = TARGET + 0x20
        call = bytes([0xE8]) + struct.pack("<i", callee - (TARGET + 5))
        code = bytearray(0x30)
        code[:len(call)] = call
        code[len(call)] = 0xC3
        code[callee - TARGET:callee - TARGET + 2] = bytes.fromhex("ebfe")
        r = self.run_pair(bytes(code), bytes.fromhex("c3"), "cdecl() -> void; maxinsn=300",
                          starts={TARGET, INIT, callee}, original_only=True)
        self.assertEqual(r["invalid_reasons"], {"timeout": r["cases"]}, r)
        site = next(k for k in r["invalid_sites"] if k.startswith("timeout@"))
        hot = r["invalid_hotspots"][site]
        self.assertIn("hotspot samples", hot)
        self.assertIn(f"0x{callee:08x}", hot)
        self.assertIn("fn ", hot)
        data = r["invalid_hotspot_data"][site]
        fn = data["functions"][0]
        self.assertEqual(fn["addr"], f"{callee:#010x}")
        self.assertGreaterEqual(fn["samples"], 2)       # aggregated over both invalid cases, not one case's last sample
        self.assertEqual(data["samples"], sum(row["samples"] for row in data["eips"]))
        self.assertGreaterEqual(data["samples"], fn["samples"])

    def test_rep_movsb_keeps_the_flags_of_the_preceding_add(self):
        # mov ecx,1; mov eax,0xf; add eax,1 (AF=1); rep movsb; ret - rep movs never writes flags,
        # but Unicorn with hooks installed used to lose AF/CF across it.
        from gp4re.emu import SCRATCH
        game, _ = images(bytes.fromhex("b901000000b80f00000083c001f3a4c3"), b"\xc3")
        machine = Machine(game, None, fpucw=0x037F)
        machine.reset()
        result = machine.call(TARGET, regs={"esi": SCRATCH, "edi": SCRATCH + 0x100}, stack=b"", st_in=[],
                              n_st_out=0, capture_flags=True, maxinsn=100)
        self.assertEqual(result.status, "ok")
        self.assertEqual(result.flags & 0x8D5, 0x010)   # AF set, CF/PF/ZF/SF/OF clear (0x10 = 0x0f + 1)

    def test_rep_string_acceleration_keeps_copy_fill_load_semantics(self):
        from gp4re.emu import SCRATCH

        game, _ = images(bytes.fromhex("b904000000f3a5c3"), b"\xc3")
        machine = Machine(game, None, fpucw=0x037F)
        machine.reset()
        machine.uc.mem_write(SCRATCH, bytes(range(16)))
        result = machine.call(TARGET, regs={"esi": SCRATCH, "edi": SCRATCH + 0x100}, stack=b"", st_in=[],
                              n_st_out=0, capture_flags=True, maxinsn=100)
        self.assertEqual(result.status, "ok")
        self.assertEqual(bytes(machine.uc.mem_read(SCRATCH + 0x100, 16)), bytes(range(16)))
        self.assertEqual(result.regs["ecx"], 0)
        self.assertEqual(result.regs["esi"], SCRATCH + 16)
        self.assertEqual(result.regs["edi"], SCRATCH + 0x110)

        game, _ = images(bytes.fromhex("b908000000fdf3a4c3"), b"\xc3")
        machine = Machine(game, None, fpucw=0x037F)
        machine.reset()
        machine.uc.mem_write(SCRATCH, bytes(range(16)))
        result = machine.call(TARGET, regs={"esi": SCRATCH + 7, "edi": SCRATCH + 0x107}, stack=b"", st_in=[],
                              n_st_out=0, capture_flags=True, maxinsn=100)
        self.assertEqual(result.status, "ok")
        self.assertEqual(bytes(machine.uc.mem_read(SCRATCH + 0x100, 8)), bytes(range(8)))
        self.assertEqual(result.regs["esi"], SCRATCH - 1)
        self.assertEqual(result.regs["edi"], SCRATCH + 0xff)

        game, _ = images(bytes.fromhex("b908000000f3a4c3"), b"\xc3")
        machine = Machine(game, None, fpucw=0x037F)
        machine.reset()
        machine.uc.mem_write(SCRATCH, bytes(range(16)))
        result = machine.call(TARGET, regs={"esi": SCRATCH, "edi": SCRATCH + 1}, stack=b"", st_in=[],
                              n_st_out=0, capture_flags=True, maxinsn=100)
        self.assertEqual(result.status, "ok")
        self.assertEqual(bytes(machine.uc.mem_read(SCRATCH, 9)), bytes([0]) * 9)

        game, _ = images(bytes.fromhex("b90300000066f3abc3"), b"\xc3")
        machine = Machine(game, None, fpucw=0x037F)
        machine.reset()
        result = machine.call(TARGET, regs={"eax": 0x12345678, "edi": SCRATCH + 0x200}, stack=b"", st_in=[],
                              n_st_out=0, capture_flags=True, maxinsn=100)
        self.assertEqual(result.status, "ok")
        self.assertEqual(bytes(machine.uc.mem_read(SCRATCH + 0x200, 6)), bytes.fromhex("785678567856"))
        self.assertEqual(result.regs["edi"], SCRATCH + 0x206)

        game, _ = images(bytes.fromhex("b903000000f3acc3"), b"\xc3")
        machine = Machine(game, None, fpucw=0x037F)
        machine.reset()
        machine.uc.mem_write(SCRATCH, bytes([0x11, 0x22, 0x33]))
        result = machine.call(TARGET, regs={"eax": 0x44556677, "esi": SCRATCH}, stack=b"", st_in=[],
                              n_st_out=0, capture_flags=True, maxinsn=100)
        self.assertEqual(result.status, "ok")
        self.assertEqual(result.regs["eax"], 0x44556633)
        self.assertEqual(result.regs["esi"], SCRATCH + 3)

    def test_original_operand_code_refs_are_function_starts_only(self):
        from gp4re.shape import original_code_refs
        # mov esi,0x402000; add esi,0x403000; mov edi,0x401800; ret
        gp4, _ = images(bytes.fromhex("be0020400081c600304000bf00184000c3"), b"\xc3")
        refs = original_code_refs(gp4, TARGET, {TARGET, 0x402000, 0x403000})
        self.assertEqual(refs, {0x402000})   # arithmetic operands and non-starts are numbers

    def test_add_table_switch_case_bodies_are_in_the_coverage_cfg(self):
        from gp4re.emu import target_coverage
        # cmp eax,2; jb +5; mov eax,1; shl eax,2; add eax,TABLE; jmp [eax]; TABLE: case0, case1;
        # case0: mov ecx,1; ret   case1: mov ecx,2; ret
        table, case0, case1 = TARGET + 20, TARGET + 28, TARGET + 34
        code = (bytes.fromhex("83f8027205b801000000c1e002") + b"\x05" + struct.pack("<I", table)
                + b"\xff\x20" + struct.pack("<II", case0, case1)
                + bytes.fromhex("b901000000c3b902000000c3"))
        gp4, _ = images(code, b"\xc3")
        cov = target_coverage(gp4, TARGET, {TARGET})
        self.assertTrue({case0, case1} <= set(cov.blocks), sorted(map(hex, cov.blocks)))
        self.assertNotIn(table, cov.blocks)

    def test_emu_skip_still_compares_cases_that_never_reach_the_api(self):
        # original: mov eax,42; ret   reconstruction: ret  -- no import is ever called, so the
        # runtime-only exception must not hide the eax mismatch
        r = self.run_pair(bytes.fromhex("b82a000000c3"), b"\xc3", "regs() -> (eax); emu=skip:win32 PeekMessageA")
        self.assertEqual(r["status"], "fail", r)
        same = self.run_pair(bytes.fromhex("b82a000000c3"), bytes.fromhex("8b442404c7002a000000c3"),
                             "regs() -> (eax); emu=skip:win32 PeekMessageA")
        self.assertEqual(same["status"], "skipped", same)
        self.assertIn("unnecessary", same.get("note", ""))

    def test_omitted_register_output_cannot_accept_noop(self):
        r = self.run_pair(bytes.fromhex("b82a000000c3"), b"\xc3", "regs() -> ()")
        self.assertEqual(r["status"], "fail", r)
        self.assertIn("eax:", r["mismatch"])

    def test_reconstruction_cannot_clobber_undeclared_preserved_register(self):
        # mov eax,[esp+4]; mov dword ptr[eax+4],42; ret -- overwrite r.ebx
        r = self.run_pair(b"\xc3", bytes.fromhex("8b442404c740042a000000c3"), "regs() -> ()")
        self.assertEqual(r["status"], "fail", r)
        self.assertIn("ebx:", r["mismatch"])

    def test_missing_input_cannot_be_replaced_with_canary_constant(self):
        r = self.run_pair(bytes.fromhex("89f8c3"), bytes.fromhex("b80005dec0c3"), "cdecl() -> u32")
        self.assertEqual(r["status"], "fail", r)
        self.assertIn("hidden input edi", r["mismatch"])

    def test_hidden_carry_input_is_detected(self):
        # setb al; movzx eax,al; ret
        code = bytes.fromhex("0f92c00fb6c0c3")
        r = self.run_pair(code, code, "cdecl() -> u32")
        self.assertEqual(r["status"], "fail", r)
        self.assertIn("hidden input cf", r["mismatch"])

    def test_declared_carry_input_is_generated(self):
        # Original mov eax,0; adc eax,0 has a declared incoming carry. The
        # reconstruction implements it in r.eax and computes arithmetic flags.
        original = bytes.fromhex("b80000000083d000c3")
        # mov edx,[esp+4]; push [edx+0x1c]; popfd; mov eax,0; adc eax,0;
        # mov [edx],eax; pushfd; pop eax; mov [edx+0x1c],eax; ret
        recon = bytes.fromhex("8b542404ff721c9db80000000083d00089029c5889421cc3")
        # edx is restored from the input block, so the native local register is
        # irrelevant; original does not modify its incoming edx.
        r = self.run_pair(original, recon, "regs(cf:u32[0..1]) -> (eax,cf,pf,af,zf,sf,of)")
        self.assertEqual(r["status"], "pass", r)

    def test_related_register_input_is_generated(self):
        # mov eax,ebp; sub eax,edi; ret  -- with ebp = edi + k*0x10 the difference is k*0x10
        original = bytes.fromhex("89e829f8c3")
        # mov edx,[esp+4]; mov eax,[edx+0x18]; sub eax,[edx+0x14]; mov [edx],eax; ret
        recon = bytes.fromhex("8b5424048b42182b42148902c3")
        r = self.run_pair(original, recon, "regs(edi:u32, ebp:rel[edi,0x10,1..3]) -> (eax)")
        self.assertEqual(r["status"], "pass", r)
        # mov edx,[esp+4]; mov dword ptr [edx],0x10; ret -- right only for k == 1
        wrong = bytes.fromhex("8b542404c70210000000c3")
        r = self.run_pair(original, wrong, "regs(edi:u32, ebp:rel[edi,0x10,5..5]) -> (eax)")
        self.assertEqual(r["status"], "fail", r)

    def test_rep_string_with_a_wild_count_is_a_fault(self):
        # ecx = 0xffffffff dwords: the real instruction walks off the mapping; the block copy must not try to
        # allocate 16 GB, nor wrap around the address space.
        from gp4re.emu import SCRATCH

        for body in ("f3a5", "f3ab", "f3ad", "fdf3a5"):
            game, _ = images(bytes.fromhex("b9ffffffff" + body + "c3"), b"\xc3")
            machine = Machine(game, None, fpucw=0x037F)
            machine.reset()
            result = machine.call(TARGET, regs={"esi": SCRATCH, "edi": SCRATCH + 0x100}, stack=b"", st_in=[],
                                  n_st_out=0, capture_flags=False, maxinsn=100)
            self.assertEqual(result.status, "fault", body)

    def test_a_block_that_starts_with_a_rep_string_counts_as_covered(self):
        # push esi; push edi; esi, edi, ecx = args; test ecx,ecx; je L; rep movsb; L: pop edi; pop esi; ret 0xc --
        # the copy is a block of its own, reached by the fall-through.
        code = bytes.fromhex("56578b74240c8b7c24108b4c241485c97402f3a45f5ec20c00")
        r = self.run_pair(code, code, "stdcall(ptr[0x10]:bytes, ptr[0x10]:bytes, u32{=0,1,4}) -> void")
        self.assertEqual(r["status"], "pass", r)
        self.assertEqual((r["coverage"]["blocks_hit"], r["coverage"]["branch_directions_hit"]), (3, 2), r["coverage"])

    def test_related_stack_argument_input_is_generated(self):
        # mov eax,[esp+8]; sub eax,[esp+4]; ret 8 -- arg1 = arg0 + k*0x10.
        code = bytes.fromhex("8b4424082b442404c20800")
        spec = "stdcall(u32, rel[arg0,0x10,2..3]) -> i32"
        r = self.run_pair(code, code, spec)
        self.assertEqual(r["status"], "pass", r)
        # mov eax,0x10; ret 8 -- never the related difference when k is 2 or 3.
        wrong = bytes.fromhex("b810000000c20800")
        r = self.run_pair(code, wrong, spec)
        self.assertEqual(r["status"], "fail", r)

    def test_related_stack_argument_names_an_earlier_argument(self):
        parse("stdcall(u32, rel[arg0,0xc,0..8], u32) -> void")
        with self.assertRaises(SpecError):
            parse("stdcall(u32, rel[arg1,0xc,0..8], u32) -> void")
        with self.assertRaises(SpecError):
            parse("stdcall(u32, rel[ecx,0xc,0..8], u32) -> void")

    def test_hidden_input_on_a_rare_path_is_detected(self):
        # cmp ecx,0x12345678; jne +3; mov eax,edx; ret; mov eax,1; ret -- edx matters only on the rare path
        original = bytes.fromhex("81f978563412" "7503" "89d0c3" "b801000000c3")
        # recon: r->eax = (r->ecx == 0x12345678) ? r->edx : 1, flags of the cmp
        recon = bytes.fromhex("8b542404" "8b4a08" "b801000000" "81f978563412" "7503" "8b420c" "8902"
                              "9c" "58" "89421c" "c3")
        r = self.run_pair(original, recon, "regs(ecx:u32) -> (eax)",
                          settings={"max_cases": 40, "ni_cases": 1})
        self.assertEqual(r["status"], "fail", r)
        self.assertIn("hidden input edx", str(r.get("mismatch")))

    def test_heavy_entry_zero_ni_cases_skips_hidden_input_checks(self):
        # mov eax,ecx; ret -- ecx is a hidden input the spec does not declare. A heavy
        # entry with ni_cases 0 is the lead's proof that no such input exists, so the
        # variation runs (each a full fixed-work run) do not fire - not even through the
        # new-path rule, which the first valid case would otherwise always trigger.
        code = bytes.fromhex("89c8c3")
        heavy = {"cases": 1, "ni_cases": 0, "evidence": "synthetic test"}
        r = self.run_pair(code, code, "cdecl() -> u32", heavy=heavy)
        self.assertEqual(r["status"], "pass", r)
        self.assertEqual(r["cases"], 1)
        self.assertIn("hidden-input checks skipped", str(r.get("warnings")))

    def test_heavy_entry_default_ni_cases_still_detects_hidden_inputs(self):
        # The same pair without ni_cases in its heavy entry keeps the default single
        # hidden-input check, and the undeclared ecx input is caught as before.
        code = bytes.fromhex("89c8c3")
        heavy = {"cases": 1, "evidence": "synthetic test"}
        r = self.run_pair(code, code, "cdecl() -> u32", heavy=heavy)
        self.assertEqual(r["status"], "fail", r)
        self.assertIn("hidden input ecx", r["mismatch"])

    def test_signed_zero_is_bit_exact(self):
        r = self.run_pair(bytes.fromhex("d9eec3"), bytes.fromhex("d9eed9e0c3"), "cdecl() -> f64")
        self.assertEqual(r["status"], "fail", r)
        self.assertIn("return st0", r["mismatch"])

    def test_distinct_nan_payloads_are_bit_exact(self):
        data = {0x401300: struct.pack("<Q", 0x7FF8000000000001),
                0x401308: struct.pack("<Q", 0x7FF8000000000002)}
        r = self.run_pair(b"\xdd\x05" + struct.pack("<I", 0x401300) + b"\xc3",
                          b"\xdd\x05" + struct.pack("<I", 0x401308) + b"\xc3",
                          "cdecl() -> f64", data=data)
        self.assertEqual(r["status"], "fail", r)

    def test_compiled_abi_preserves_ebx(self):
        r = self.run_pair(b"\xc3", bytes.fromhex("bb2a000000c3"), "cdecl() -> void")
        self.assertEqual(r["status"], "fail", r)
        self.assertIn("callee-saved ebx", r["mismatch"])

    def test_compiled_stack_balance_matches(self):
        r = self.run_pair(b"\xc3", bytes.fromhex("c20400"), "cdecl() -> void")
        self.assertEqual(r["status"], "fail", r)
        self.assertIn("stack balance", r["mismatch"])

    def test_live_caller_argument_write_is_compared(self):
        r = self.run_pair(bytes.fromhex("c74424042a000000c3"), b"\xc3", "cdecl(i32) -> void")
        self.assertEqual(r["status"], "fail", r)
        self.assertRegex(r["mismatch"], r"caller-owned stack memory differs: at 0x[0-9a-f]{8} \(run \+0x[0-9a-f]+\): original [0-9a-f]+ vs reconstruction [0-9a-f]+")

    def test_caller_stack_difference_reports_addresses_and_bytes(self):
        msg = caller_stack_difference(0x20001000, bytes.fromhex("00112a000000ff"),
                                      bytes.fromhex("001100000000ff"))
        self.assertIn("at 0x20001002 (run +0x1)", msg)
        self.assertIn("original 2a000000", msg)
        self.assertIn("reconstruction 00000000", msg)

    def test_undeclared_stack_argument_is_detected(self):
        code = bytes.fromhex("8b442404c3")
        r = self.run_pair(code, code, "cdecl() -> u32")
        self.assertEqual(r["status"], "fail", r)
        self.assertIn("hidden input undeclared stack", r["mismatch"])

    def test_unwritten_callee_frame_bytes_are_not_hidden_inputs(self):
        code = bytes.fromhex("8b4424e0c3")
        r = self.run_pair(code, code, "cdecl() -> u32")
        self.assertEqual(r["status"], "pass", r)

    def test_nested_callee_uninitialised_bytes_do_not_inherit_caller_residue(self):
        # target calls a polluter and then a reader at the same esp. The polluter writes
        # below its own frame (dead caller residue); without the call-boundary fill the
        # reader's unwritten local inherits that byte. Original and reconstruction pollute
        # it differently, but both reader frames must start from the same deterministic fill.
        def target(imm):
            return (bytes.fromhex("e806000000" "e807000000" "c3")
                    + bytes.fromhex("c64424c0") + bytes([imm]) + bytes.fromhex("c3")
                    + bytes.fromhex("0fb64424c0c3"))

        # the reconstruction calls the original's reader at its own address, as reconstructions do
        recon = (bytes.fromhex("e808000000" "b8") + struct.pack("<I", TARGET + 0x11) + bytes.fromhex("ffd0" "c3")
                 + bytes.fromhex("c64424c022c3"))
        r = self.run_pair(target(0x11), recon, "cdecl() -> u32")
        self.assertEqual(r["status"], "pass", r)

    def test_callee_uninitialised_bytes_do_not_depend_on_the_callers_frame_size(self):
        # sub esp,N; call reader; add esp,N; ret -- reader: movzx eax, byte [esp-0x40]; ret. The reader
        # runs 0x30 bytes lower in the reconstruction and must still see the same undefined byte.
        def target(frame):
            return (bytes([0x83, 0xEC, frame]) + bytes.fromhex("e804000000") + bytes([0x83, 0xC4, frame, 0xC3])
                    + bytes.fromhex("0fb64424c0c3"))

        recon = (bytes.fromhex("83ec40" "b8") + struct.pack("<I", TARGET + 0xC) + bytes.fromhex("ffd0" "83c440c3"))
        r = self.run_pair(target(0x10), recon, "cdecl() -> u32")
        self.assertEqual(r["status"], "pass", r)

    def test_callers_own_values_are_not_hidden_by_the_callee_fill(self):
        # The same reader above its entry esp sees a caller local, which the fill must leave alone.
        def target(imm):
            return (bytes.fromhex("83ec10c60424") + bytes([imm]) + bytes.fromhex("e804000000" "83c410c3")
                    + bytes.fromhex("0fb6442404c3"))

        r = self.run_pair(target(0x11), target(0x22), "cdecl() -> u32")
        self.assertEqual(r["status"], "fail", r)

    def test_failure_carries_generated_input_dump(self):
        original = bytes.fromhex("b801000000c3")     # mov eax,1; ret
        recon = bytes.fromhex("31c0c3")              # xor eax,eax; ret
        r = self.run_pair(original, recon, "cdecl(ptr[0x40]:bytes) -> u32")
        self.assertEqual(r["status"], "fail", r)
        text = chr(10).join(r["input_dump"])
        self.assertIn("generated input", text)
        self.assertIn("arg0=", text)
        self.assertIn("+0000", text)

    def test_failure_import_trace_includes_modelled_results(self):
        original = self.alloc_code(0x10, 8, bytes.fromhex("b801000000c3"))
        recon = self.alloc_code(0x10, 8, bytes.fromhex("31c0c3"))
        r = self.run_with_imports(original, recon, "cdecl() -> u32", self.HEAP_IAT)
        self.assertEqual(r["status"], "fail", r)
        text = chr(10).join(r["import_trace"])
        self.assertIn("HeapAlloc", text)
        self.assertIn(" -> 0x", text)

    def test_own_uninitialised_local_matches_at_any_offset(self):
        # sub esp,F; movzx eax,[esp+F-K]; add esp,F; ret -- the local at entry esp-K is never written
        def target(frame, off, *, helper=False):
            body = bytes([0x83, 0xEC, frame, 0x0F, 0xB6, 0x44, 0x24, off, 0x83, 0xC4, frame, 0xC3])
            return b"\xE8\x01\x00\x00\x00\xC3" + body if helper else body

        self.assertEqual(self.run_pair(target(0x10, 4), target(0x40, 0x1C), "cdecl() -> u32")["status"], "pass")
        # the same local inside a noinline helper of the reconstruction
        self.assertEqual(self.run_pair(target(0x10, 4), target(0x20, 8, helper=True), "cdecl() -> u32")["status"], "pass")

    def test_a_local_only_the_reconstruction_forgets_differs(self):
        # sub esp,16; mov byte [esp+4],imm; movzx eax,[esp+4]; add esp,16; ret against no store, for a stored 0 too
        load = bytes.fromhex("0fb6442404" "83c410c3")
        for imm in (0, 0x11, 0xFF):
            r = self.run_pair(bytes.fromhex("83ec10c6442404") + bytes([imm]) + load, bytes.fromhex("83ec10") + load,
                              "cdecl() -> u32")
            self.assertEqual(r["status"], "fail", (imm, r))

    def test_a_replay_fills_only_its_captured_stacks_dead_bytes(self):
        from gp4re.emu import PAGE, STACK_LO, Machine
        m = Machine.__new__(Machine)
        esp = 0x001AE100
        m.frame_floor = None                                        # not a replay case: captured bytes stay
        self.assertEqual(m._fill_from(esp, PAGE), esp)
        m.frame_floor = 0x001A0000
        self.assertEqual(m._fill_from(esp, PAGE), esp - PAGE)
        m.frame_floor = 0x001AE000                                  # captured memory may lie right under it
        self.assertEqual(m._fill_from(esp, PAGE), 0x001AE000)
        m.frame_floor = 0x001AF000
        self.assertEqual(m._fill_from(esp, PAGE), esp)
        self.assertEqual(m._fill_from(STACK_LO + 0x100, PAGE), STACK_LO)

    def test_a_leftover_frame_pointer_in_ecx_or_edx_is_neutral_only_below_the_entry_esp(self):
        from gp4re.emu import STACK_LO, RunResult, dead_frame_pair
        a, b = RunResult("ok", entry_esp=STACK_LO + 0x1000), RunResult("ok", entry_esp=STACK_LO + 0xFFC)
        dead, live = STACK_LO + 0xF00, STACK_LO + 0x1004
        self.assertTrue(dead_frame_pair("edx", a, dead, b, dead - 0x40))
        self.assertFalse(dead_frame_pair("eax", a, dead, b, dead - 0x40))
        self.assertFalse(dead_frame_pair("edx", a, live, b, dead))             # an address of the caller's frame
        self.assertFalse(dead_frame_pair("edx", a, dead, b, live))
        self.assertFalse(dead_frame_pair("edx", a, dead, b, 0))
        low = RunResult("ok", entry_esp=0x1AE000)                              # a replay
        self.assertFalse(dead_frame_pair("edx", low, 0x1ADF56, low, 0x1ADE3E))
        self.assertTrue(dead_frame_pair("edx", low, 0x1ADF56, low, 0x1ADE3E, 0x1A0000))

    def test_stackfill_pins_the_byte(self):
        code = bytes.fromhex("83ec100fb644240483c410c3")
        want = bytes.fromhex("b820000000c3")                        # mov eax, 0x20; ret
        self.assertEqual(self.run_pair(code, want, "cdecl() -> u32; stackfill=0x20")["status"], "pass")
        self.assertEqual(self.run_pair(code, want, "cdecl() -> u32")["status"], "fail")

    def test_stubcall_returns_before_an_output_only_callee(self):
        callee = TARGET + 0x20

        def code(entry):
            # xor eax,eax; call the GP4 callee; mov eax,42; ret. At the callee:
            # mov eax,[0]; ret, so executing it is invalid in both runs while skipping it is a pass.
            out = bytearray(bytes.fromhex("31c0"))
            out += bytes([0xE8]) + struct.pack("<i", callee - (entry + len(out) + 5))
            out += bytes.fromhex("b82a000000c3")
            out += bytes([0x90]) * (callee - (TARGET + len(out)))
            out += bytes.fromhex("a100000000c3")
            return bytes(out)

        spec = f"cdecl() -> u32; stubcall={callee:#x}"
        self.assertEqual(parse(spec).stubcalls, (callee,))
        import gp4re.emu as emu_mod
        with patch.object(emu_mod, "_stubcall_evidence", return_value={callee: "synthetic evidence"}):
            r = self.run_pair(code(TARGET), code(IMPL), spec)
        self.assertEqual(r["status"], "pass", r)
        self.assertTrue(any("callee instructions are not run" in w for w in r["warnings"]), r)
        unapproved = self.run_pair(code(TARGET), code(IMPL), spec)
        self.assertEqual(unapproved["status"], "fail", unapproved)
        self.assertIn("specs/stubcalls.json", unapproved["reason"], unapproved)
        plain = self.run_pair(code(TARGET), code(IMPL), "cdecl() -> u32")
        self.assertNotEqual(plain["status"], "pass", plain)
        for bad in ("5", f"{callee:#x}+{callee:#x}", "0x20"):
            with self.assertRaises(SpecError):
                parse(f"cdecl() -> void; stubcall={bad}")

    def test_uncovered_branch_cannot_pass(self):
        # Declared input is constrained to zero, so only one of the branch's
        # two outcomes is reachable by this spec. Extra search cannot help.
        code = bytes.fromhex("8b44240485c07406b82a000000c3c3")
        r = self.run_pair(code, code, "cdecl(i32[0..0]) -> u32")
        self.assertEqual(r["status"], "inconclusive", r)
        self.assertEqual(r["coverage"]["branch_fraction"], 0.5)
        self.assertEqual(r["cases"], 4)

    def test_branch_to_next_instruction_counts_as_both_directions(self):
        # mov eax,[esp+4]; test eax,eax; je +0; ret -- taken and fallthrough are
        # the same address, so neither direction can be told apart or missed.
        code = bytes.fromhex("8b44240485c07400c3")
        r = self.run_pair(code, code, "cdecl(i32[0..0]) -> u32")
        self.assertEqual(r["status"], "pass", r)
        self.assertEqual(r["coverage"]["branch_fraction"], 1.0)

    def test_dead_block_needs_a_lead_exemption(self):
        # mov eax,[esp+4]; and eax,1; cmp eax,2; jne +5; mov eax,42 (dead); ret
        code = bytes.fromhex("8b44240483e00183f8027505b82a000000c3")
        r = self.run_pair(code, code, "cdecl(i32) -> u32")
        self.assertEqual(r["status"], "inconclusive", r)
        with patch("gp4re.emu._coverage_exemptions", return_value={TARGET + 12}):
            r = self.run_pair(code, code, "cdecl(i32) -> u32")
        self.assertEqual(r["status"], "pass", r)
        self.assertEqual(r["coverage"]["exempt_blocks"], [hex(TARGET + 12)])

    def test_coverage_search_uses_branch_boundary_constants(self):
        code = bytes.fromhex("8b4424043d785634127406b82a000000c3c3")
        r = self.run_pair(code, code, "cdecl(u32) -> u32", settings={"max_cases": 80})
        self.assertEqual(r["status"], "pass", r)
        self.assertEqual(r["coverage"]["branch_fraction"], 1.0)
        self.assertGreater(r["cases"], 2)

    def test_callee_bodies_are_not_target_coverage(self):
        target = b"\xe8" + struct.pack("<i", 0x401100 - (TARGET + 5)) + b"\xc3"
        recon = b"\xe8" + struct.pack("<i", 0x401100 - (IMPL + 5)) + b"\xc3"
        # Callee has an unexercised branch; only its call site belongs to target.
        callee = bytes.fromhex("31c085c07406b82a000000c3c3")
        r = self.run_pair(target, recon, "cdecl() -> u32", data={0x401100: callee})
        self.assertEqual(r["status"], "pass", r)
        self.assertEqual(r["coverage"]["branch_directions_total"], 0)

    def test_initialization_failure_is_closed(self):
        r = self.run_pair(b"\xc3", b"\xc3", "cdecl() -> void", settings={"init_calls": [0xDEADBEEF]})
        self.assertEqual(r["status"], "fail", r)
        self.assertEqual(r["reason"], "initialization failed")

    def test_init_call_entries_can_supply_stdcall_arguments(self):
        # mov eax,[esp+4]; mov [DATA],eax; ret 4
        init = bytes.fromhex("8b442404a3") + struct.pack("<I", DATA) + bytes.fromhex("c20400")
        gp4, _dll = images(b"\xc3", b"\xc3", {INIT: init})
        machine = Machine(gp4, None)
        problems = machine.run_init([{"addr": INIT, "args": [0x89ABCDEF]}])
        self.assertEqual(problems, [])
        self.assertEqual(struct.unpack("<I", bytes(machine.uc.mem_read(DATA, 4)))[0], 0x89ABCDEF)
        self.assertEqual(machine.pristine[BASE][DATA - BASE:DATA - BASE + 4], struct.pack("<I", 0x89ABCDEF))

    def test_unrepresentable_extended_regs_output_is_inconclusive(self):
        # Exact x87 value 1 + 2^-63 rounds to binary64 1.0.
        data = {0x401300: struct.pack("<QH", 0x8000000000000001, 0x3FFF)}
        original = b"\xdb\x2d" + struct.pack("<I", 0x401300) + b"\xc3"
        r = self.run_pair(original, b"\xc3", "regs() -> (st0)", data=data)
        self.assertEqual(r["status"], "inconclusive", r)
        self.assertIn("a double cannot hold", r["reason"])

    def test_extended_regs_output_is_compared_bit_exact(self):
        data = {0x401300: struct.pack("<QH", 0x8000000000000001, 0x3FFF)}
        original = bytes.fromhex("db2d") + struct.pack("<I", 0x401300) + bytes.fromhex("c3")
        # mov eax,[esp+4]; fld tbyte [SRC]; fstp tbyte [eax+0xB8] (st_xout[0]);
        # or dword [eax+0x10C],1 (st_xout_mask); ret
        def recon(src):
            return (bytes.fromhex("8b442404") + bytes.fromhex("db2d") + struct.pack("<I", src) +
                    bytes.fromhex("dbb8b8000000") + bytes.fromhex("83880c01000001") + bytes.fromhex("c3"))
        r = self.run_pair(original, recon(0x401300), "regs() -> (st0)", data=data)
        self.assertEqual(r["status"], "pass", r)
        data[0x401310] = struct.pack("<QH", 0x8000000000000000, 0x3FFF)   # exactly 1.0
        r = self.run_pair(original, recon(0x401310), "regs() -> (st0)", data=data)
        self.assertEqual(r["status"], "fail", r)
        self.assertIn("st0: original 80-bit", r["mismatch"])

    def test_compiled_extended_difference_is_compared_before_rounding(self):
        data = {0x401300: struct.pack("<QH", 0x8000000000000001, 0x3FFF)}
        original = b"\xdb\x2d" + struct.pack("<I", 0x401300) + b"\xc3"
        r = self.run_pair(original, bytes.fromhex("d9e8c3"), "cdecl() -> f64", data=data)
        self.assertEqual(r["status"], "fail", r)
        self.assertIn("return st0", r["mismatch"])

    def test_st_inputs_are_loaded_in_register_order(self):
        original = bytes.fromhex("dee9c3")  # fsubp st1,st0
        recon = bytes.fromhex("8b442404c7402000000000c7402400000040c3")
        r = self.run_pair(original, recon, "regs(st1:f64[5..5],st0:f64[3..3]) -> (st0)")
        self.assertEqual(r["status"], "pass", r)

    def test_any_original_fault_keeps_verification_inconclusive(self):
        # One declared scalar value faults; valid cases cannot hide it.
        code = bytes.fromhex("8b44240485c07406a1efbeaddec3c3")
        r = self.run_pair(code, code, "cdecl(i32[0..1]) -> u32", settings={"max_cases": 20})
        self.assertEqual(r["status"], "inconclusive", r)
        self.assertGreater(r["invalid"], 0)

    def test_out_of_scope_code_cannot_execute(self):
        target = b"\xe9" + struct.pack("<i", 0x401100 - (TARGET + 5))
        gp4, dll = images(target, b"\xc3", {0x401100: b"\xc3"})
        gp4.sections.append(Section("wrapper", 0x401100, 1, 1, 0x60000020, 0, False))
        cfg = {"init_calls": [INIT], "max_cases": 2, "time_budget_s": 2,
               "min_block_coverage": 0.9, "min_branch_coverage": 0.7, "ni_cases": 1}
        rec = Impl(TARGET, IMPL, "synthetic", "cdecl() -> void")
        with patch("gp4re.config.oracle", side_effect=cfg.__getitem__):
            r = differential(gp4, dll, rec, parse(rec.spec), fpucw=0x037F, cases=2,
                             function_starts={TARGET, INIT, 0x401100})
        self.assertEqual(r["status"], "inconclusive", r)
        self.assertEqual(r["invalid_reasons"], {"fault": 2})

    def test_undeclared_x87_output_is_rejected(self):
        r = self.run_pair(bytes.fromhex("d9eec3"), b"\xc3", "cdecl() -> void")
        self.assertEqual(r["status"], "fail", r)
        self.assertIn("x87 output contract", r["mismatch"])

    def test_stack_frame_pointer_pairs_do_not_create_memory_diffs(self):
        a, b = bytearray(PAGE), bytearray(PAGE)
        struct.pack_into("<I", a, 0x40, STACK_LO + 0x1000)
        struct.pack_into("<I", b, 0x40, STACK_LO + 0x1004)
        def neutral(x, y):
            return compare_pages({0: x}, {0: y}, lambda _: bytes(PAGE), 0, frame_neutral=True)

        self.assertEqual(neutral(bytes(a), bytes(b)), [])
        self.assertTrue(compare_pages({0: bytes(a)}, {0: bytes(b)}, lambda _: bytes(PAGE), 0))
        struct.pack_into("<I", b, 0x40, 0)
        self.assertTrue(neutral(bytes(a), bytes(b)))
        struct.pack_into("<I", b, 0x40, STACK_LO + 0x3000)
        self.assertTrue(neutral(bytes(a), bytes(b)))
        struct.pack_into("<I", b, 0x40, STACK_LO + 0x1001)
        self.assertTrue(neutral(bytes(a), bytes(b)))

    def test_callee_stack_pointer_store_is_frame_depth_neutral(self):
        callee_at, out = 0x401100, 0x401300
        callee = (bytes.fromhex("83ec10" "8d44240c" "a3") + struct.pack("<I", out)
                  + bytes.fromhex("83c410c3"))

        def call(addr, at):
            return b"\xe8" + struct.pack("<i", addr - (at + 5))

        original = call(callee_at, TARGET) + b"\xc3"
        recon = bytes.fromhex("83ec04") + call(callee_at, IMPL + 3) + bytes.fromhex("83c404c3")
        r = self.run_pair(original, recon, "cdecl() -> void", data={callee_at: callee})
        self.assertEqual(r["status"], "pass", r)
        r = self.run_pair(original, b"\xc3", "cdecl() -> void", data={callee_at: callee})
        self.assertEqual(r["status"], "fail", r)

    def test_memory_tolerance_cannot_hide_integer_changes(self):
        a, b = bytes(PAGE), b"\x01" + bytes(PAGE - 1)
        self.assertTrue(compare_pages({0: a}, {0: b}, lambda _: a, 1e-3))

    def test_tolerance_preserves_signed_zero_and_nonfinite_bits(self):
        for left, right in ((0.0, -0.0), (float("inf"), 1.0),
                            (float("inf"), float("-inf"))):
            self.assertFalse(_float_equal(struct.pack("<d", left), struct.pack("<d", right), 1e-3))

    def test_wide_integer_ranges_include_zero_and_sign_boundaries(self):
        argument = parse("cdecl(i32[-32767..32767]) -> void").args[0].t
        generator = CaseGen(parse("cdecl() -> void"), 7)
        values = {generator.scalar(argument) for _ in range(200)}
        self.assertTrue({-32767, -1, 0, 1, 32767}.issubset(values))
        self.assertTrue(all(-32767 <= value <= 32767 for value in values))

    def test_bink_fill_is_a_coherent_public_handle_prefix(self):
        seen = set()
        for seed in range(60):
            generator = CaseGen(parse("cdecl() -> void"), seed)
            raw = generator.fill(0x100, "bink")
            self.assertEqual(len(raw), 0x100)
            width, height, frames, frame, last, rate, div = struct.unpack_from("<7I", raw)
            self.assertIn((width, height), ((320, 240), (640, 480), (512, 256), (256, 256)))
            self.assertIn(frames, (1, 2, 15, 60, 300))
            self.assertTrue(1 <= frame <= frames + 1)
            self.assertEqual(last, frame - 1)
            self.assertIn((rate, div), ((15, 1), (25, 1), (30, 1), (30000, 1000)))
            self.assertEqual(raw[28:], bytes(0x100 - 28))
            seen.add((width, height, frames, frame, rate))
        self.assertGreater(len(seen), 8)
        self.assertEqual(CaseGen(parse("cdecl() -> void"), 4).fill(0x100, "bink"),
                         CaseGen(parse("cdecl() -> void"), 4).fill(0x100, "bink"))

    def test_buffer_layout_float_values_are_floats_and_hex_strings_bits(self):
        import json, tempfile
        from gp4re import emu as emu_mod
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "pi.json").write_text(json.dumps({"size": 16, "fields": [
                {"off": 4, "type": "f32", "values": [0.5, 2, "0x7f800001"]}]}))
            with patch.object(emu_mod, "LAYOUT_DIR", Path(d)):
                generator = CaseGen(parse("cdecl() -> void"), 3)
                seen = {struct.unpack_from("<I", generator.layout("pi", 16), 4)[0] for _ in range(80)}
        self.assertEqual(seen, {0x3F000000, 0x40000000, 0x7F800001})

    def test_buffer_layout_points_into_a_record_array(self):
        import json, tempfile
        from gp4re import emu as emu_mod
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "pi.json").write_text(json.dumps({"size": 16, "fields": [
                {"off": 4, "type": "u32", "points_into": {"base": "0x8943a0", "stride": "0x160", "lo": 2, "hi": 5}}]}))
            with patch.object(emu_mod, "LAYOUT_DIR", Path(d)):
                generator = CaseGen(parse("cdecl() -> void"), 3)
                seen = {struct.unpack_from("<I", generator.layout("pi", 16), 4)[0] for _ in range(80)}
        self.assertEqual(seen, {0x8943a0 + k * 0x160 for k in range(2, 6)})

    def test_buffer_layout_self_field_points_at_its_own_buffer(self):
        import json, tempfile
        from gp4re import emu as emu_mod
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "node.json").write_text(json.dumps({"size": 16, "fields": [
                {"off": 0, "type": "self"}, {"off": 8, "type": "self", "bias": 4},
                {"off": 12, "type": "u32", "values": [7]}]}))
            (Path(d) / "over.json").write_text(json.dumps({"size": 16, "fields": [
                {"off": 8, "type": "u32", "values": [9]}, {"off": 4, "type": "u32", "values": [5]}]}))
            with patch.object(emu_mod, "LAYOUT_DIR", Path(d)):
                generator = CaseGen(parse("cdecl() -> void"), 3)
                addr = generator.alloc(generator.fill(16, "layout=node"))
                both = generator.alloc(generator.fill(16, "layout=node+over"))
        data = dict(generator.buffers)
        self.assertEqual(struct.unpack_from("<4I", data[addr]), (addr, 0, addr + 4, 7))
        # a later layout overrides the self field at +8 and still applies its other fields
        self.assertEqual(struct.unpack_from("<4I", data[both]), (both, 5, 9, 7))

    def test_value_set_type_draws_its_members(self):
        spec = parse("regs(eax:u32{0x36314c20,0x36314c41}, ebx:u32) -> (eax)")
        generator = CaseGen(spec, 5)
        values = [generator.scalar(spec.args[0].t) for _ in range(200)]
        self.assertTrue({0x36314c20, 0x36314c41}.issubset(values))
        self.assertTrue(any(v not in (0x36314c20, 0x36314c41) for v in values))

    def test_unicorn_shrd12_flags_follow_penultimate_shift(self):
        # Architecture leaves OF undefined for count>1. This checks the pinned
        # oracle's model, not equality of undefined bits on every native CPU.
        game, _ = images(bytes.fromhex("0facd00cc3"), b"\xc3")
        machine = Machine(game, None, fpucw=0x037F)
        rng = random.Random(52)
        pairs = [(0, 0), (0xFFFFFFFF, 0xFFFFFFFF), (0, 0x80000000),
                 (0x80000000, 0), (0, 0x1000), (0, 0x800)]
        pairs += [(rng.getrandbits(32), rng.getrandbits(32)) for _ in range(128)]
        for low, high in pairs:
            machine.reset()
            result = machine.call(TARGET, regs={"eax": low, "edx": high}, stack=b"", st_in=[],
                                  n_st_out=0, capture_flags=True, maxinsn=100)
            self.assertEqual(result.status, "ok")
            combined = (high << 32) | low
            output = (combined >> 12) & 0xFFFFFFFF
            previous = (combined >> 11) & 0xFFFFFFFF
            overflow = ((previous ^ output) >> 31) & 1
            self.assertEqual(result.regs["eax"], output)
            self.assertEqual((result.flags >> 11) & 1, overflow)

    def test_asymmetric_dirty_page_uses_loaded_input_baseline(self):
        loaded = b"\x05" + bytes(PAGE - 1)
        self.assertEqual(compare_pages({0: loaded}, {}, lambda _: loaded, 0), [])


if __name__ == "__main__":
    unittest.main()
