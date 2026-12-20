"""Import models: GetModuleHandleA (GP4.exe's own base for NULL or its name, 0 otherwise),
GetStartupInfoA (fixed, no inherited handles) and SetHandleCount. No game files needed."""
import struct
import unittest

from unicorn import x86_const as X

from gp4re.stubs import FT_BASE, MODULE_BASE, STUBS, ImportStubs


class FakeUc:
    def __init__(self):
        self.mem = bytearray(0x10000)
        self.regs = {}

    def mem_read(self, a, n):
        return bytes(self.mem[a:a + n])

    def mem_write(self, a, data):
        self.mem[a:a + len(data)] = data

    def reg_read(self, r):
        return self.regs.get(r, 0)

    def reg_write(self, r, v):
        self.regs[r] = v


class ModuleStubTests(unittest.TestCase):
    def setUp(self):
        self.uc = FakeUc()
        self.s = ImportStubs(self.uc, lambda a, n: None, (0x8000, 0x10000))

    def handle(self, name: bytes | None) -> int:
        if name is None:
            return self.s.module_handle(0)[0]
        self.uc.mem_write(0x100, name + b"\0")
        return self.s.module_handle(0x100)[0]

    def test_registered(self):
        for n in ("GetModuleHandleA", "GetStartupInfoA", "SetHandleCount", "GetVersion"):
            self.assertIn(f"kernel32.dll!{n}", STUBS)

    def test_null_and_own_name(self):
        self.assertEqual(MODULE_BASE, 0x400000)
        for name in (None, b"GP4.exe", b"gp4.EXE", b"GP4", b"C:\\Games\\GP4\\GP4.exe", b"c:/gp4/gp4.exe"):
            self.assertEqual(self.handle(name), 0x400000, name)

    def test_other_modules_are_not_loaded(self):
        for name in (b"kernel32.dll", b"d3d8.dll", b"GP4.dll", b"notGP4.exe"):
            self.assertEqual(self.handle(name), 0, name)
        self.assertEqual(self.s.last_error, 126)

    def test_deterministic_log(self):
        self.uc.mem_write(0x100, b"GP4.exe\0")
        self.assertEqual(self.s.module_handle(0x100), (0x400000, ("GP4.exe",)))

    def test_startup_info(self):
        self.uc.mem.__setitem__(slice(0x200, 0x244), b"\xcc" * 0x44)
        self.s.startup_info(0x200)
        raw = self.uc.mem_read(0x200, 68)
        self.assertEqual(struct.unpack_from("<I", raw)[0], 68)
        self.assertEqual(raw[4:], bytes(64))          # cbReserved2 = 0, lpReserved2 = NULL

    def test_set_handle_count(self):
        self.assertEqual(self.s.set_handle_count(32)[0], 32)

    def test_get_version_dispatch(self):
        self.uc.mem_write(0x8000, struct.pack("<I", 0x1234))
        self.uc.reg_write(X.UC_X86_REG_ESP, 0x8000)
        self.s.call("kernel32.dll!GetVersion")
        self.assertEqual(self.uc.reg_read(X.UC_X86_REG_EAX), 0x0A280105)
        self.assertEqual(self.uc.reg_read(X.UC_X86_REG_EIP), 0x1234)
        self.assertEqual(self.uc.reg_read(X.UC_X86_REG_ESP), 0x8004)
        self.assertEqual(self.uc.reg_read(X.UC_X86_REG_ECX), 0)
        self.assertEqual(self.uc.reg_read(X.UC_X86_REG_EDX), 0)
        self.assertEqual(self.s.log, [("GetVersion",)])

    def test_get_version_is_windows_xp_sp3(self):
        eax, logged = self.s.get_version()
        self.assertEqual(eax, 0x0A280105)       # build 2600, minor 1, major 5, NT bit clear
        self.assertEqual(eax & 0xFF, 5)
        self.assertEqual((eax >> 8) & 0xFF, 1)
        self.assertEqual((eax >> 16) & 0x3FFF, 2600)
        self.assertEqual(eax & 0x80000000, 0)
        self.assertEqual(logged, ())


class FileTimeModelTests(unittest.TestCase):
    def setUp(self):
        self.uc = FakeUc()
        self.s = ImportStubs(self.uc, lambda a, n: None, (0x8000, 0x10000))

    def write_time(self, value, addr=0x200):
        self.uc.mem_write(addr, struct.pack("<Q", value))

    def system_time(self, value):
        self.write_time(value)
        result, logged = self.s.file_time_to_system_time(0x200, 0x300)
        self.assertEqual(result, 1)
        self.assertEqual(logged, (0x200, 0x300))
        return struct.unpack("<8H", self.uc.mem_read(0x300, 16))

    def test_registered(self):
        self.assertEqual(STUBS["kernel32.dll!FileTimeToLocalFileTime"][0], 2)
        self.assertEqual(STUBS["kernel32.dll!FileTimeToSystemTime"][0], 2)
        self.assertEqual(STUBS["user32.dll!PeekMessageA"][0], 5)

    def test_local_file_time_is_the_fixed_utc_identity(self):
        for value in (0, 1, FT_BASE, 0x1DA6B6B675298F0, 0xFFFFFFFFFFFFFFFF):
            with self.subTest(value=hex(value)):
                self.write_time(value)
                self.uc.mem_write(0x300, b"\xcc" * 8)
                result, logged = self.s.file_time_to_local_file_time(0x200, 0x300)
                self.assertEqual(result, 1)
                self.assertEqual(logged, (0x200, 0x300))
                self.assertEqual(self.uc.mem_read(0x300, 8), struct.pack("<Q", value))

    def test_system_time_epoch_and_wall_clock_base(self):
        self.assertEqual(self.system_time(0), (1601, 1, 1, 1, 0, 0, 0, 0))
        self.assertEqual(self.system_time(FT_BASE), (2002, 6, 6, 1, 0, 0, 0, 0))

    def test_system_time_leap_day_and_milliseconds(self):
        self.assertEqual(self.system_time(0x1DA6B6B675298F0),
                         (2024, 2, 4, 29, 23, 59, 59, 999))
        self.assertEqual(self.system_time(10_000), (1601, 1, 1, 1, 0, 0, 0, 1))

    def test_system_time_covers_the_whole_unsigned_filetime_domain(self):
        values = [0, 1, 0x8000000000000000, 0xFFFFFFFFFFFFFFFF]
        values += [(x * 0x9E3779B97F4A7C15) & 0xFFFFFFFFFFFFFFFF for x in range(1, 40)]
        for value in values:
            with self.subTest(value=hex(value)):
                year, month, day_of_week, day, hour, minute, second, ms = self.system_time(value)
                self.assertTrue(1601 <= year <= 0xFFFF)
                self.assertTrue(1 <= month <= 12)
                self.assertTrue(0 <= day_of_week <= 6)
                self.assertTrue(1 <= day <= 31)
                self.assertTrue(0 <= hour <= 23 and 0 <= minute <= 59 and 0 <= second <= 59)
                self.assertLess(ms, 1000)

    def test_peek_message_empty_queue_leaves_the_message_buffer_untouched(self):
        self.uc.mem_write(0x300, b"\xcc" * 28)
        result, logged = self.s.peek_message_no_message(0x300, 0x1234, 0x10, 0x20, 1)
        self.assertEqual(result, 0)
        self.assertEqual(logged, (0x300, 0x1234, 0x10, 0x20, 1))
        self.assertEqual(self.uc.mem_read(0x300, 28), b"\xcc" * 28)

    def test_peek_message_dispatch_pops_five_stack_arguments(self):
        self.uc.mem_write(0x8000, struct.pack("<6I", 0x1234, 0x300, 0, 0, 0, 1))
        self.uc.reg_write(X.UC_X86_REG_ESP, 0x8000)
        self.s.call("user32.dll!PeekMessageA")
        self.assertEqual(self.uc.reg_read(X.UC_X86_REG_EAX), 0)
        self.assertEqual(self.uc.reg_read(X.UC_X86_REG_EIP), 0x1234)
        self.assertEqual(self.uc.reg_read(X.UC_X86_REG_ESP), 0x8018)


class AsyncKeyStateTests(unittest.TestCase):
    def setUp(self):
        self.uc = FakeUc()
        self.s = ImportStubs(self.uc, lambda a, n: None, (0x8000, 0x10000))

    def test_registered(self):
        self.assertIn("user32.dll!GetAsyncKeyState", STUBS)
        self.assertEqual(STUBS["user32.dll!GetAsyncKeyState"][0], 1)

    def test_values_are_valid_key_states(self):
        for _ in range(200):
            v, logged = self.s.get_async_key_state(0x41)
            self.assertIn(v, (0, 1, 0x8000, 0x8001))
            self.assertEqual(logged, (0x41,))

    def test_both_up_and_down_occur(self):
        vals = {self.s.get_async_key_state(k)[0] for k in range(200)}
        self.assertIn(0, vals)
        self.assertTrue(any(v & 0x8000 for v in vals), vals)

    def test_deterministic_per_seed(self):
        other = ImportStubs(FakeUc(), lambda a, n: None, (0x8000, 0x10000))
        seq_a = [self.s.get_async_key_state(k)[0] for k in range(40)]
        seq_b = [other.get_async_key_state(k)[0] for k in range(40)]
        self.assertEqual(seq_a, seq_b)

    def test_key_draws_do_not_shift_the_shared_stream(self):
        before = self.s.rng.random()
        for k in range(30):
            self.s.get_async_key_state(k)
        after = self.s.rng.random()
        clean = ImportStubs(FakeUc(), lambda a, n: None, (0x8000, 0x10000))
        self.assertEqual(before, clean.rng.random())
        self.assertEqual(after, clean.rng.random())



if __name__ == "__main__":
    unittest.main()
