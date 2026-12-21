"""Object equivalence for behaviour-neutral edits: tools/objequiv.py and tools/equiv_accept.py.

The COFF objects here are synthetic (no compiler needed); the comparison rules are what is tested."""
from __future__ import annotations

import struct
import sys
import unittest

from gp4re.paths import REPO

sys.path.insert(0, str(REPO / "tools"))
import equiv_accept  # noqa: E402
import objequiv  # noqa: E402


def make_coff(sections: list[tuple[str, bytes, list[tuple[int, str, int]]]]) -> bytes:
    """A minimal i386 COFF object: sections (name, raw, relocations (offset, symbol, type))."""
    names = []
    for _n, _r, rel in sections:
        for _o, s, _t in rel:
            if s not in names:
                names.append(s)
    nsec = len(sections)
    hdr_size = 20 + 40 * nsec
    raw_off, rel_off, body = hdr_size, [], b""
    layout = []
    for name, raw, rel in sections:
        r_at = raw_off + len(body)
        body += raw
        layout.append(r_at)
    rel_start = raw_off + len(body)
    rel_blob = b""
    for name, raw, rel in sections:
        rel_off.append(rel_start + len(rel_blob))
        for o, s, t in rel:
            rel_blob += struct.pack("<IIH", o, names.index(s), t)
    symptr = rel_start + len(rel_blob)
    strtab = b""
    syms = b""
    for s in names:
        if len(s) <= 8:
            syms += s.encode().ljust(8, b"\0")
        else:
            syms += b"\0\0\0\0" + struct.pack("<I", 4 + len(strtab))
            strtab += s.encode() + b"\0"
        syms += struct.pack("<IhHBB", 0, 0, 0, 2, 0)
    out = struct.pack("<HHIIIHH", 0x14C, nsec, 0, symptr, len(names), 0, 0)
    for (name, raw, rel), r_at, l_at in zip(sections, layout, rel_off):
        out += name.encode().ljust(8, b"\0")[:8]
        out += struct.pack("<IIIIIIHHI", 0, 0, len(raw), r_at, l_at if rel else 0, 0, len(rel), 0, 0x60000020)
    return out + body + rel_blob + syms + struct.pack("<I", 4 + len(strtab)) + strtab


FN_OLD = "?FUN_00401000@@YAXPAURegs@gp4@@@Z"
FN_NEW = "?SMul32x32To64_RegABI@@YAXPAURegs@gp4@@@Z"


def obj(fn_sym: str, name_str: bytes, code: bytes = b"\x55\x8b\xec\xc3",
        extra_rel: list | None = None, spec: bytes = b"regs(eax:u32) -> (eax)\0") -> dict:
    return objequiv.coff(make_coff([
        (".text$mn", code, extra_rel or []),
        (".rdata", name_str, []),
        (".rdata", spec, []),
        (".gp4reg$m", b"\0" * 16, [(4, fn_sym, 6), (8, "??_C@_0N@NAME", 6), (12, "??_C@_0X@SPEC", 6)]),
    ]))


class DifferenceTests(unittest.TestCase):
    REN = [("FUN_00401000", "SMul32x32To64_RegABI")]

    def test_rename_only_is_equivalent(self):
        a = obj(FN_OLD, b"FUN_00401000\0")
        b = obj(FN_NEW, b"SMul32x32To64_RegABI\0")
        self.assertIsNone(objequiv.difference(a, b, self.REN, self.REN))

    def test_code_change_is_caught(self):
        a = obj(FN_OLD, b"FUN_00401000\0")
        b = obj(FN_NEW, b"SMul32x32To64_RegABI\0", code=b"\x55\x8b\xec\x90\xc3")
        self.assertIn("bytes differ", objequiv.difference(a, b, self.REN, self.REN))

    def test_spec_change_is_caught(self):
        a = obj(FN_OLD, b"FUN_00401000\0")
        b = obj(FN_NEW, b"SMul32x32To64_RegABI\0", spec=b"regs(eax:u32) -> (eax, cf)\0")
        self.assertIsNotNone(objequiv.difference(a, b, self.REN, self.REN))

    def test_unlisted_rename_is_caught(self):
        a = obj(FN_OLD, b"FUN_00401000\0")
        b = obj(FN_NEW, b"SMul32x32To64_RegABI\0")
        self.assertIsNotNone(objequiv.difference(a, b, [], []))

    def test_string_containing_the_name_is_not_forgiven(self):
        # a debug string that mentions the old name is data the function may use
        a = obj(FN_OLD, b"FUN_00401000 failed\0")
        b = obj(FN_NEW, b"SMul32x32To64_RegABI failed\0")
        self.assertIn("bytes differ", objequiv.difference(a, b, self.REN, self.REN))

    def test_callee_relocation_rename(self):
        a = obj(FN_OLD, b"FUN_00401000\0", extra_rel=[(1, "_DAT_00643b20", 6)])
        b = obj(FN_OLD, b"FUN_00401000\0", extra_rel=[(1, "_WheelQueues", 6)])
        self.assertIsNone(objequiv.difference(a, b, [("DAT_00643b20", "WheelQueues")], []))
        c = obj(FN_OLD, b"FUN_00401000\0", extra_rel=[(1, "_SomethingElse", 6)])
        self.assertIsNotNone(objequiv.difference(a, c, [("DAT_00643b20", "WheelQueues")], []))

    def test_relocation_offset_change_is_caught(self):
        a = obj(FN_OLD, b"FUN_00401000\0", extra_rel=[(1, "_DAT_00643b20", 6)])
        b = obj(FN_OLD, b"FUN_00401000\0", extra_rel=[(2, "_DAT_00643b20", 6)])
        self.assertIn("relocations", objequiv.difference(a, b, [], []))


def esc(s: str) -> str:
    return s.replace("\\", "\\\\").replace("\t", "\\t").replace("\n", "\\n")


class RenamesForTests(unittest.TestCase):
    def test_impl_and_word_renames(self):
        rows = [
            {"old": esc("void __cdecl FUN_00401000(gp4::Regs* r) {"),
             "new": esc("void __cdecl SMul32x32To64_RegABI(gp4::Regs* r) {"), "evidence": ""},
            {"old": esc('GP4_IMPL(0x00401000, FUN_00401000, "regs(eax:u32) -> (eax)")'),
             "new": esc('GP4_IMPL(0x00401000, SMul32x32To64_RegABI, "regs(eax:u32) -> (eax)")'), "evidence": ""},
            {"old": esc("// FUNCTION: GP4 0x00401000"),
             "new": esc("// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).\n"
                        "// FUNCTION: GP4 0x00401000"), "evidence": ""},
        ]
        syms, impl = equiv_accept.renames_for(rows)
        self.assertEqual(impl, [("FUN_00401000", "SMul32x32To64_RegABI")])
        self.assertEqual(syms, [("FUN_00401000", "SMul32x32To64_RegABI")])   # the credit line adds none

    def test_rewritten_line_adds_no_rename(self):
        rows = [{"old": esc("int x = FUN_00401000(1);"), "new": esc("int y = Name(1, 2);"), "evidence": ""}]
        self.assertEqual(equiv_accept.renames_for(rows), ([], []))

    def test_phase6_struct_evidence(self):
        rows = [{"old": esc("struct Unknown_00405e45 *s"), "new": esc("CarDynamicData *s"),
                 "evidence": "adopted: Unknown_00405e45 -> CarDynamicData; offsets 0x0..0x41c"}]
        syms, _ = equiv_accept.renames_for(rows)
        self.assertIn(("Unknown_00405e45", "CarDynamicData"), syms)


if __name__ == "__main__":
    unittest.main()
