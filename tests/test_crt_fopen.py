"""CRT stdio initialisation plus the seeded fake file system: the GP4 fopen wrapper
0x0046b1a0 reaches CreateFileA instead of returning NULL in `_getstream`. Needs the user's
GP4.exe (the CRT code under test is in the original image)."""
from __future__ import annotations

import struct
import unittest

from gp4re.config import oracle


def have_gp4() -> bool:
    try:
        from gp4re.paths import find_exe
        return find_exe().exists()
    except SystemExit:
        return False


@unittest.skipUnless(have_gp4(), "needs the user's GP4.exe")
class CrtFopenTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        from gp4re.binary import Binary
        from gp4re.emu import Machine
        from gp4re.paths import find_exe
        cls.machine = Machine(Binary.load(find_exe()), None, fpucw=0x037F)
        problems = cls.machine.run_init(list(oracle("init_calls")))
        if problems:
            raise unittest.SkipTest("oracle init failed: " + "; ".join(problems))

    def test_fopen_wrapper_reaches_the_fake_file_system(self):
        from gp4re.emu import SCRATCH
        m = self.machine
        m.reset()
        name, mode = SCRATCH + 0x100, SCRATCH + 0x180
        m.uc.mem_write(name, b"track01.tex\0")
        m.uc.mem_write(mode, b"rb\0")
        result = m.call(0x0046B1A0, regs={}, stack=struct.pack("<II", name, mode), st_in=[],
                        n_st_out=0, capture_flags=False, maxinsn=100_000)
        self.assertEqual(result.status, "ok", result.detail)
        self.assertNotEqual(result.regs["eax"], 0)       # a CRT FILE*, not fopen's NULL failure
        self.assertEqual(result.stack_delta, 8)          # the wrapper is stdcall/ret 8
        creates = [x for x in result.stub_log if x[0] == "CreateFileA"]
        self.assertTrue(creates, result.stub_log)
        self.assertEqual(creates[0][1], "track01.tex")


if __name__ == "__main__":
    unittest.main()
