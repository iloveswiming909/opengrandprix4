"""Import models: GetModuleHandleA (GP4.exe's own base for NULL or its name, 0 otherwise),
GetStartupInfoA (fixed, no inherited handles) and SetHandleCount. No game files needed."""
import struct
import unittest

from unicorn import x86_const as X

from gp4re.stubs import MODULE_BASE, STUBS, ImportStubs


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



if __name__ == "__main__":
    unittest.main()
