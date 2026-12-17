"""tools/twin_retry.py: address mapping between twins and source rewriting (no GP4.exe needed)."""
import importlib.util
import struct
import unittest
from pathlib import Path

from capstone import CS_ARCH_X86, CS_MODE_32, Cs

ROOT = Path(__file__).resolve().parent.parent
spec = importlib.util.spec_from_file_location("twin_retry", ROOT / "tools" / "twin_retry.py")
tr = importlib.util.module_from_spec(spec)
spec.loader.exec_module(tr)


class FakeBinary:
    """Sparse image from 0x400000 to 0xc00000; unset bytes read as 0xcc."""

    def __init__(self):
        self.mem: dict[int, int] = {}

    def put(self, va: int, data: bytes):
        for i, b in enumerate(data):
            self.mem[va + i] = b

    def read(self, va: int, n: int) -> bytes:
        return bytes(self.mem.get(va + i, 0xCC) for i in range(n))

    def in_image(self, va: int) -> bool:
        return 0x400000 <= va < 0xC00000


def body(at: int, callee: int, glob: int, imm: int = 7) -> bytes:
    """call callee; mov eax,[glob]; add eax, imm8; jz +0 (rel8 to the ret); ret"""
    call = b"\xe8" + struct.pack("<i", callee - (at + 5))
    mov = b"\xa1" + struct.pack("<I", glob)
    add = bytes([0x83, 0xC0, imm])
    jz = b"\x74\x00"
    return call + mov + add + jz + b"\xc3"


class TwinMapTest(unittest.TestCase):
    def setUp(self):
        self.b = FakeBinary()
        self.md = Cs(CS_ARCH_X86, CS_MODE_32)

    def test_maps_callee_global_self_and_internal_jump(self):
        t, g = 0x401000, 0x51E000
        self.b.put(t, body(t, 0x402000, 0x600000))
        self.b.put(g, body(g, 0x520000, 0x610000))
        m = tr.address_map(self.b, self.md, t, g, len(body(t, 0, 0)))
        self.assertEqual(m[t], g)
        self.assertEqual(m[0x402000], 0x520000)
        self.assertEqual(m[0x600000], 0x610000)
        self.assertEqual(m[t + 15], g + 15)        # the jz target inside the body

    def test_refuses_non_address_difference(self):
        t, g = 0x401000, 0x51E000
        self.b.put(t, body(t, 0x402000, 0x600000, imm=7))
        self.b.put(g, body(g, 0x520000, 0x610000, imm=8))
        with self.assertRaises(tr.TwinError):
            tr.address_map(self.b, self.md, t, g, len(body(t, 0, 0)))

    def test_refuses_different_internal_jump(self):
        t, g = 0x401000, 0x51E000
        tb = b"\x74\x01\x90\xc3"          # jz to the ret
        gb = b"\x74\x00\x90\xc3"          # jz to the nop
        self.b.put(t, tb)
        self.b.put(g, gb)
        with self.assertRaises(tr.TwinError):
            tr.address_map(self.b, self.md, t, g, len(tb))

    def test_refuses_ambiguous_map(self):
        # the twin reads one global twice; the target reads two different ones
        t, g = 0x401000, 0x51E000
        tb = b"\xa1" + struct.pack("<I", 0x600000) + b"\xa1" + struct.pack("<I", 0x600000) + b"\xc3"
        gb = b"\xa1" + struct.pack("<I", 0x610000) + b"\xa1" + struct.pack("<I", 0x610004) + b"\xc3"
        self.b.put(t, tb)
        self.b.put(g, gb)
        with self.assertRaises(tr.TwinError):
            tr.address_map(self.b, self.md, t, g, len(tb))


SRC = """#include <gp4/gp4.h>

// Calls 0x00402000 and reads [0x00600000]. FUNCTION: GP4 0x00401000
void __cdecl FUN_00401000(gp4::Regs* r) {
    gp4::cdecl_<0x00402000, int>();
    r->eax = GP4_GLOBAL(uint32_t, 0x00600000) + 0x7;
}
GP4_IMPL(0x00401000, FUN_00401000, "regs() -> (eax)")
"""


class RewriteTest(unittest.TestCase):
    AMAP = {0x401000: 0x51E000, 0x402000: 0x520000, 0x600000: 0x610000}

    def test_rewrites_addresses_and_identifier(self):
        out, warns = tr.rewrite_source(SRC, self.AMAP, 0x401000, 0x51E000)
        self.assertIn("GP4_IMPL(0x0051e000, FUN_0051e000,", out)
        self.assertIn("cdecl_<0x00520000, int>", out)
        self.assertIn("GP4_GLOBAL(uint32_t, 0x00610000)", out)
        self.assertIn("+ 0x7;", out)                 # small constants untouched
        self.assertNotIn("00401000", out)
        self.assertEqual(warns, [])

    def test_named_twin_becomes_fun(self):
        src = SRC.replace("FUN_00401000", "Orient_ComputeAngleSinCos")
        out, warns = tr.rewrite_source(src, self.AMAP, 0x401000, 0x51E000)
        self.assertIn("void __cdecl FUN_0051e000(", out)
        self.assertNotIn("Orient_ComputeAngleSinCos", out)
        self.assertTrue(any("names need evidence" in w for w in warns))

    def test_layout_warning(self):
        src = SRC.replace('"regs() -> (eax)"', '"regs() -> (eax); globals=layout=rec_00600000"')
        _, warns = tr.rewrite_source(src, self.AMAP, 0x401000, 0x51E000)
        self.assertTrue(any("layout" in w for w in warns))

    def test_claimed_parses_claim_json(self):
        ok = '{"agent": "twin", "empty": false, "claimed": [{"addr": "0x0051e000"}]}'
        self.assertTrue(tr.claimed(ok, 0x51E000))
        self.assertFalse(tr.claimed('{"agent": "twin", "empty": true}', 0x51E000))
        self.assertFalse(tr.claimed(ok, 0x51E004))


class GateStampTest(unittest.TestCase):
    AMAP = RewriteTest.AMAP

    def copy(self, gates: str) -> str:
        src, _ = tr.rewrite_source(SRC, self.AMAP, 0x401000, 0x51E000)
        return tr.stamp_gates(src, gates)

    def test_new_gates_new_copy_same_gates_same_copy(self):
        a, b = self.copy("055ecfae6631"), self.copy("0123456789ab")
        self.assertNotEqual(a, b)                          # a gate change earns a new try
        self.assertEqual(a, self.copy("055ecfae6631"))     # unchanged gates: still refused as identical
        self.assertTrue(a.startswith("// twin_retry: gates 055ecfae6631\n"))

    def test_restamp_replaces_old_stamp(self):
        twice = tr.stamp_gates(self.copy("0123456789ab"), "055ecfae6631")
        self.assertEqual(twice, self.copy("055ecfae6631"))
        self.assertEqual(twice.count("twin_retry: gates"), 1)

    def test_stamp_passes_lint(self):
        import tempfile
        from gp4re.verify import lint_candidate
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "cand.cpp"
            src = self.copy("055ecfae6631").replace("]. FUNCTION: GP4", "].\n// FUNCTION: GP4")
            p.write_text(src)
            self.assertEqual(lint_candidate(0x51E000, p), [])

    def test_fingerprint_is_the_wave_freeze_gates_digest(self):
        fp = tr.gates_fingerprint()
        self.assertRegex(fp, r"^[0-9a-f]{12}$")


class ExistingSourceTest(unittest.TestCase):
    def test_finds_either_track(self):
        import tempfile
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            self.assertIsNone(tr.existing_source(0x5AA470, root))
            p = root / "src" / "gp4" / "c" / "005a" / "005aa470.cpp"
            p.parent.mkdir(parents=True)
            p.write_text("// upstream source")
            self.assertEqual(tr.existing_source(0x5AA470, root), p)
            q = root / "src" / "gp4" / "asm" / "0040" / "00401000.cpp"
            q.parent.mkdir(parents=True)
            q.write_text("// asm track")
            self.assertEqual(tr.existing_source(0x401000, root), q)


if __name__ == "__main__":
    unittest.main()


class ParseVerdictTests(unittest.TestCase):
    def test_emu_fail_from_real_brief_output(self):
        txt = (ROOT / "tests" / "data" / "try_brief_emu_fail.txt").read_text()
        v = tr.parse_verdict(txt)
        self.assertTrue(v.startswith("emu: FAIL at case 0"), v)
        self.assertIn("mem 0x20000140", v)

    def test_refused_and_empty(self):
        self.assertTrue(tr.parse_verdict("REFUSED: out of attempts").startswith("REFUSED"))
        self.assertEqual(tr.parse_verdict(""), "no output")
