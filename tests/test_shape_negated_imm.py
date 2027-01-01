"""Shape audit: an add/sub immediate whose 32-bit negation is a data address references it.

MSVC 19.52 compiles `field -= 0x0089423cu` as `add dword ptr [esi + 0x1c], 0xff76bdc4` where
GP4.exe has `sub dword ptr [esi + 0x1c], 0x0089423c` (0x0040b0da). The rule applies to both the
original and the reconstruction. Synthetic images only; no game files needed.
"""
import sqlite3
import struct
import unittest
from pathlib import Path

from gp4re import shape
from gp4re.binary import Binary, Section
from gp4re.emu import Impl

GP4_BASE, DLL_BASE = 0x400000, 0x10000000
DATA = 0x402100                       # in the synthetic GP4 image, past .text


def neg(v: int) -> int:
    return (-v) & 0xFFFFFFFF


def binary(base: int, code: bytes, size: int = 0x3000) -> Binary:
    image = bytearray(size)
    image[0x1000:0x1000 + len(code)] = code
    text = Section(".text", base + 0x1000, 0x1000, 0x1000, 0x60000020, 0, True)
    data = Section(".data", base + 0x2000, 0x1000, 0x1000, 0xC0000040, 0, True)
    return Binary(Path("synthetic.exe"), b"", base, base + 0x1000, image, [text, data])


def add_esi_1c(imm: int) -> bytes:    # add dword ptr [esi + 0x1c], imm32
    return b"\x81\x46\x1c" + struct.pack("<I", imm)


def sub_esi_1c(imm: int) -> bytes:    # sub dword ptr [esi + 0x1c], imm32
    return b"\x81\x6e\x1c" + struct.pack("<I", imm)


def add_eax(imm: int) -> bytes:       # add eax, imm32
    return b"\x05" + struct.pack("<I", imm)


class NegatedAddressTests(unittest.TestCase):
    def setUp(self):
        self.gp4 = binary(GP4_BASE, b"\xc3")

    def test_add_of_negated_data_address(self):
        self.assertEqual(shape.negated_address(self.gp4, "add", neg(DATA)), DATA)

    def test_sub_of_negated_data_address(self):
        self.assertEqual(shape.negated_address(self.gp4, "sub", neg(DATA)), DATA)

    def test_negative_immediate_as_printed(self):
        self.assertEqual(shape.negated_address(self.gp4, "add", -DATA), DATA)

    def test_other_mnemonics_do_not_count(self):
        for mn in ("cmp", "and", "mov", "xor"):
            self.assertIsNone(shape.negated_address(self.gp4, mn, neg(DATA)))

    def test_small_negative_numbers_do_not_count(self):
        self.assertIsNone(shape.negated_address(self.gp4, "add", 0xFFFFFFF0))

    def test_negated_code_and_header_addresses_do_not_count(self):
        self.assertIsNone(shape.negated_address(self.gp4, "add", neg(GP4_BASE + 0x1010)))   # .text
        self.assertIsNone(shape.negated_address(self.gp4, "add", neg(GP4_BASE + 0x10)))     # headers

    def test_outside_image_does_not_count(self):
        self.assertIsNone(shape.negated_address(self.gp4, "add", neg(GP4_BASE + 0x3000)))

    def test_plain_address_is_not_a_negated_reference(self):
        self.assertIsNone(shape.negated_address(self.gp4, "sub", DATA))


class AuditTests(unittest.TestCase):
    def setUp(self):
        self.con = sqlite3.connect(":memory:")
        self.con.row_factory = sqlite3.Row
        self.con.executescript(f"""
            CREATE TABLE functions(addr INTEGER, n_insn INTEGER, x87 INTEGER, n_cond INTEGER, kind TEXT DEFAULT 'game');
            CREATE TABLE edges(src INTEGER, dst INTEGER);
            CREATE TABLE func_imports(addr INTEGER, import TEXT);
            CREATE TABLE func_globals(addr INTEGER, gaddr INTEGER);
            CREATE TABLE strings(gaddr INTEGER, text TEXT);
            INSERT INTO functions VALUES ({GP4_BASE + 0x1000}, 8, 0, 0, 'game');
        """)
        self.rec = Impl(GP4_BASE + 0x1000, DLL_BASE + 0x1000, "FUN_00401000", "regs(esi:ptr[0x20]) -> ()")

    def tearDown(self):
        self.con.close()

    def audit(self, original: bytes, recon: bytes, recorded: set[int]) -> dict:
        for g in recorded:   # what `gp4re analyze` stored for the original
            self.con.execute("INSERT INTO func_globals VALUES (?, ?)", (self.rec.addr, g))
        return shape.audit(self.con, binary(GP4_BASE, original + b"\xc3"),
                           binary(DLL_BASE, recon + b"\xc3"), self.rec, [self.rec])

    def test_recon_negated_add_matches_original_plain_sub(self):
        # 0x0040b0da: original `sub [esi+0x1c], ADDR`, MSVC 19.52 `add [esi+0x1c], -ADDR`
        r = self.audit(sub_esi_1c(DATA), add_esi_1c(neg(DATA)), {DATA})
        self.assertEqual(r["status"], "pass", r)
        self.assertEqual(r["missing_globals"], [])

    def test_original_negated_add_matches_recon_plain_sub(self):
        # the analysis did not record the negated form, so the audit must find it in the original
        r = self.audit(add_esi_1c(neg(DATA)), sub_esi_1c(DATA), set())
        self.assertEqual(r["status"], "pass", r)
        self.assertEqual(r["extra_globals"], [])

    def test_register_form(self):
        # 0x00410a65: `add eax, 0xff8524b4` for `- 0x007adb4cu`
        r = self.audit(b"\x2d" + struct.pack("<I", DATA), add_eax(neg(DATA)), {DATA})   # sub eax, ADDR
        self.assertEqual(r["status"], "pass", r)

    def test_dropping_the_reference_still_fails(self):
        r = self.audit(sub_esi_1c(DATA), add_esi_1c(4), {DATA})
        self.assertEqual(r["tier"], "C")
        self.assertEqual(r["missing_globals"], [hex(DATA)])

    def test_an_import_slot_address_counts_as_the_import(self):
        # 0x00465650: `mov edi, 0x5f02a8; call [edi]`, where the analysis recorded the import
        call_slot, mov_slot = b"\xff\x15", b"\xbf"            # call [ADDR]; mov edi, ADDR
        self.con.execute("INSERT INTO func_imports VALUES (?, 'kernel32.dll!Sleep')", (self.rec.addr,))
        def run(original, recon):
            gp4, dll = binary(GP4_BASE, original + b"\xc3"), binary(DLL_BASE, recon + b"\xc3")
            gp4.imports = {DATA: "kernel32.dll!Sleep"}
            return shape.audit(self.con, gp4, dll, self.rec, [self.rec])
        slot = struct.pack("<I", DATA)
        self.assertEqual(run(call_slot + slot, mov_slot + slot + b"\xff\x17")["status"], "pass")
        self.assertEqual(run(call_slot + slot, b"\x90")["tier"], "C")

    def test_a_number_is_not_a_reference(self):
        r = self.audit(add_esi_1c(4), add_esi_1c(0xFFFFFFF0), set())
        self.assertEqual(r["extra_globals"], [])


if __name__ == "__main__":
    unittest.main()
