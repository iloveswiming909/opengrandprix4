"""gp4re.preserve: which of ecx / edx an original provably never writes."""
import unittest

from gp4re.preserve import preserved

BASE = 0x401000


def run(code: bytes) -> set[str]:
    def read(va, n):
        off = va - BASE
        return code[off:off + n] if 0 <= off < len(code) else b""
    return preserved(read, BASE, BASE + len(code))


class PreserveTests(unittest.TestCase):
    def test_untouched(self):
        self.assertEqual(run(b"\x8b\x44\x24\x04\xc3"), {"ecx", "edx"})          # mov eax,[esp+4]; ret

    def test_explicit_writes(self):
        self.assertEqual(run(b"\xb9\x01\x00\x00\x00\xc3"), {"edx"})              # mov ecx,1; ret
        self.assertEqual(run(b"\x8a\x54\x24\x04\xc3"), {"ecx"})                  # mov dl,[esp+4]; ret

    def test_implicit_writes(self):
        self.assertEqual(run(b"\x99\xc3"), {"ecx"})                              # cdq; ret
        self.assertEqual(run(b"\xf3\xa4\xc3"), {"edx"})                          # rep movsb; ret

    def test_call_and_indirect_jump_prove_nothing(self):
        self.assertEqual(run(b"\xe8\x00\x00\x00\x00\xc3"), set())                # call; ret
        self.assertEqual(run(b"\xff\xe0"), set())                                # jmp eax

    def test_branches_are_followed_and_exits_refused(self):
        # test eax,eax; je +5; mov ecx,1; ret  -> the branch over the write still sees the write
        self.assertEqual(run(b"\x85\xc0\x74\x05\xb9\x01\x00\x00\x00\xc3"), {"edx"})
        self.assertEqual(run(b"\xe9\x00\x10\x00\x00"), set())                    # jmp out of the extent

    def test_the_0044d290_case(self):
        # mov edx,[esp+4]; push esi; mov al,[edx+ecx+0x574]; ... (reads ecx, writes edx): ecx kept
        code = b"\x8b\x54\x24\x04\x56\x8a\x84\x0a\x74\x05\x00\x00\x5e\xc2\x08\x00"
        self.assertEqual(run(code), {"ecx"})


if __name__ == "__main__":
    unittest.main()
