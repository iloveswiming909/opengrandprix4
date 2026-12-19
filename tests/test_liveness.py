"""Caller liveness (C6, gp4re/liveness.py) on a synthetic image: hand-encoded x86 at fixed addresses,
compiled code at 0x450000, hand-written (R1) code at 0x402000."""
import struct
import unittest

from gp4re import liveness as L
from gp4re.preserve import preserved

BASE = 0x401000
SIZE = 0x60000
DATA = 0x458000            # writable scratch dword the test code stores to
IAT = 0x459000             # an import slot


def call(src: int, dst: int) -> bytes:
    return b"\xe8" + struct.pack("<i", dst - (src + 5))


def jmp(src: int, dst: int) -> bytes:
    return b"\xe9" + struct.pack("<i", dst - (src + 5))


RET = b"\xc3"


class Image:
    def __init__(self, size: int = SIZE):
        self.mem = bytearray(size)
        self.fn: dict[int, tuple[int, str, str, str]] = {}

    def put(self, va: int, *parts: bytes, style: str = "std", source: str = "call", kind: str = "game") -> int:
        code = b"".join(parts)
        self.mem[va - BASE: va - BASE + len(code)] = code
        self.fn[va] = (va + len(code), kind, style, source)
        return va + len(code)

    def program(self) -> L.Program:
        mem = bytes(self.mem)
        return L.Program(lambda va, n: mem[va - BASE: va - BASE + n], self.fn, {}, (BASE, mem), {IAT})


def store(reg_code: int) -> bytes:
    """mov [DATA], r32 (89 /r with disp32): ecx = 1, edx = 2, eax = 0"""
    return bytes([0x89, 0x05 | (reg_code << 3)]) + struct.pack("<I", DATA)


class TestLiveness(unittest.TestCase):
    F = 0x450000          # the callee under test: `ret`

    def setUp(self):
        self.img = Image()
        self.img.put(self.F, RET)

    def solve(self):
        return self.img.program().solve()

    def site(self, at: int, *after: bytes, **kw) -> None:
        self.img.put(at, call(at, self.F), *after, **kw)

    def test_caller_reading_ecx_makes_it_live(self):
        self.site(0x450100, store(1), RET)
        r = self.solve()[self.F]
        self.assertTrue(r["direct"] & L.BIT["ecx"])
        self.assertFalse(r["unknown"])

    def test_overwritten_register_is_not_live(self):
        self.site(0x450100, b"\xb9\x05\x00\x00\x00", store(1), RET)          # mov ecx, 5
        self.assertFalse(self.solve()[self.F]["direct"] & L.BIT["ecx"])

    def test_byte_write_then_byte_read_is_not_a_use(self):
        # mov dl, [DATA]; test dl, dl; ret   (VC6: the read consumes only the byte it just wrote)
        self.site(0x450100, b"\x8a\x15" + struct.pack("<I", DATA), b"\x84\xd2", RET)
        r = self.solve()[self.F]
        self.assertEqual(L.value_mask(r["direct"], "edx") & 0xFF, 0)

    def test_flag_read_after_call(self):
        self.site(0x402000, b"\x72\x01", RET, RET, style="asm-like")           # jc +1
        self.assertTrue(self.solve()[self.F]["direct"] & L.BIT["cf"])

    def test_test_r8_counts_as_flag_write(self):
        # capstone 5.0.7 reports no flag write for `test [eax+0x10], bl` (84 /r); jne after it reads
        # the test's ZF, not the callee's
        self.site(0x402000, b"\x84\x58\x10", b"\x75\x01", RET, RET, style="asm-like")
        r = self.solve()[self.F]
        self.assertFalse(r["direct"] & L.BIT["zf"])
        self.assertTrue(r["direct"] & L.BIT["ebx"])                            # bl is read

    def test_sbb_same_register_reads_only_cf(self):
        self.site(0x402000, b"\x18\xc9", RET, style="asm-like")               # sbb cl, cl
        r = self.solve()[self.F]
        self.assertTrue(r["direct"] & L.BIT["cf"])
        self.assertEqual(L.value_mask(r["direct"], "ecx") & 0xFF, 0)

    def test_pushal_is_a_save_and_popal_a_restore(self):
        # h: pushal; popal; ret (hand-written). After `call F`, the caller calls h and then reads
        # edx: edx reaches the read through h untouched, so F's edx is live; pushal itself is no use
        h = 0x402100
        self.img.put(h, b"\x60", b"\x61", RET, style="asm-like")
        self.img.put(0x402000, call(0x402000, self.F), call(0x402005, h), store(2), RET, style="asm-like")
        r = self.solve()
        self.assertTrue(r[self.F]["direct"] & L.BIT["edx"])
        self.img.put(0x402200, call(0x402200, self.F), call(0x402205, h), b"\xba\x01\x00\x00\x00",
                     store(2), RET, style="asm-like")                          # mov edx, 1 first
        self.img.fn.pop(0x402000)
        self.img.mem[0x402000 - BASE: 0x402010 - BASE] = bytes(16)
        self.assertFalse(self.solve()[self.F]["direct"] & L.BIT["edx"])

    def test_vc6_narrow_argument_push_reads_only_the_written_part(self):
        # compiled caller: call F; mov dx, [DATA]; push edx; ret  -> edx's upper half is junk
        self.site(0x450100, b"\x66\x8b\x15" + struct.pack("<I", DATA), b"\x52", RET)
        self.assertFalse(self.solve()[self.F]["direct"] & L.BIT["edx"])
        # a plain `push edx` with nothing written passes the whole register
        self.img.put(0x450100, call(0x450100, self.F), b"\x52", RET)
        self.assertTrue(self.solve()[self.F]["direct"] & L.BIT["edx"])

    def test_writes_inside_pushal_popal_are_undone(self):
        # h: pushal; mov edx, 1; popal; ret -> h keeps edx, so F's edx reaches the caller's read
        h = 0x402100
        self.img.put(h, b"\x60", b"\xba\x01\x00\x00\x00", b"\x61", RET, style="asm-like")
        self.img.put(0x402000, call(0x402000, self.F), call(0x402005, h), store(2), RET, style="asm-like")
        self.assertTrue(self.solve()[self.F]["direct"] & L.BIT["edx"])

    def test_popal_after_the_call_overwrites_the_callee_values(self):
        # caller: pushal; call F; popal; mov [DATA], edx; ret -> edx is the caller's own, not F's
        self.img.put(0x402000, b"\x60", call(0x402001, self.F), b"\x61", store(2), RET, style="asm-like")
        self.assertFalse(self.solve()[self.F]["direct"] & L.BIT["edx"])

    def test_push_pop_save_is_neither_a_read_nor_a_write(self):
        # h: push edx; mov edx, 1; pop edx; ret (hand-written save): no read, and h keeps edx
        h = 0x402100
        self.img.put(h, b"\x52", b"\xba\x01\x00\x00\x00", b"\x5a", RET, style="asm-like")
        self.img.put(0x402000, call(0x402000, self.F), call(0x402005, h), b"\xba\x02\x00\x00\x00", RET,
                     style="asm-like")                                   # then mov edx, 2
        r = self.solve()
        self.assertFalse(r[self.F]["direct"] & L.BIT["edx"])      # the save is not a use
        self.img.put(0x402000, call(0x402000, self.F), call(0x402005, h), store(2), RET, style="asm-like")
        self.assertTrue(self.solve()[self.F]["direct"] & L.BIT["edx"])   # h passes edx through

    def test_pushed_value_moved_or_passed_is_a_read(self):
        # push edx; pop eax: edx is moved into eax and read
        self.img.put(0x402000, call(0x402000, self.F), b"\x52", b"\x58", RET, style="asm-like")
        self.assertTrue(self.solve()[self.F]["direct"] & L.BIT["edx"])
        # push edx; mov eax, [esp]: the slot is read
        self.img.put(0x402000, call(0x402000, self.F), b"\x52", b"\x8b\x04\x24", b"\x5a", RET,
                     style="asm-like")
        self.assertTrue(self.solve()[self.F]["direct"] & L.BIT["edx"])

    def test_save_survives_a_stdcall_with_pushed_arguments(self):
        # h: push edx; push 0; push 0x20; call S (compiled, ret 8); pop edx; ret -> h keeps edx
        S, h = 0x460000, 0x402100
        self.img.put(S, b"\xc2\x08\x00")                                   # ret 8
        code = b"\x52" + b"\x6a\x00" + b"\x6a\x20"
        self.img.put(h, code, call(h + len(code), S), b"\x5a", RET, style="asm-like")
        self.img.put(0x402000, call(0x402000, self.F), call(0x402005, h), b"\xba\x02\x00\x00\x00", RET,
                     style="asm-like")                                   # then mov edx, 2
        p = self.img.program()
        p.ret_pop = {S: 8, h: 0, self.F: 0, 0x402000: 0}
        self.assertFalse(p.solve()[self.F]["direct"] & L.BIT["edx"])

    def test_cdecl_argument_is_read_when_add_esp_discards_it(self):
        # caller: call F; push edx; call C (compiled, ret); add esp, 4; ret -> edx passed to C
        C = 0x460000
        self.img.put(C, RET)
        self.img.put(0x450100, call(0x450100, self.F), b"\x52", call(0x450106, C), b"\x83\xc4\x04", RET)
        p = self.img.program()
        p.ret_pop = {C: 0, self.F: 0, 0x450100: 0}
        self.assertTrue(p.solve()[self.F]["direct"] & L.BIT["edx"])

    def test_bounded_call_table_targets_have_known_callers(self):
        # dispatcher D: cmp eax, 1; ja skip; add eax, TABLE... here [eax*4 + TABLE] with 2 handlers
        TABLE = 0x450800
        H1, H2, D = 0x402200, 0x402300, 0x402000
        self.img.put(H1, RET, style="asm-like")
        self.img.put(H2, RET, style="asm-like")
        self.img.mem[TABLE - BASE: TABLE - BASE + 8] = struct.pack("<2I", H1, H2)
        code = b"\x83\xf8\x01" + b"\x77\x07" + b"\xff\x14\x85" + struct.pack("<I", TABLE)
        # cmp eax, 1; ja +7; call [eax*4 + TABLE]; mov [DATA], edx; ret
        self.img.put(D, code, store(2), RET, style="asm-like")
        self.img.put(0x402400, call(0x402400, D), b"\xba\x01\x00\x00\x00", RET, style="asm-like")
        r = self.img.program().solve()
        self.assertFalse(r[H1]["unknown"])
        self.assertTrue(r[H1]["direct"] & L.BIT["edx"])            # read after the table call

    def test_import_thunk_reads_no_flags(self):
        # T: jmp [IAT] (compiler thunk); caller: call F; call T; ret -> F's flags are not read
        T = 0x460000
        self.img.put(T, b"\xff\x25" + struct.pack("<I", IAT), style="thunk", kind="compiler")
        self.img.put(0x402000, call(0x402000, self.F), call(0x402005, T), b"\xba\x01\x00\x00\x00",
                     b"\xb9\x01\x00\x00\x00", b"\xb8\x01\x00\x00\x00", b"\x31\xc0", RET, style="asm-like")
        r = self.img.program().solve()[self.F]["direct"]
        self.assertFalse(r & L.BIT["pf"])
        self.assertFalse(r & L.BIT["edx"])

    def test_vc6_slot_reservation_filled_after_x87_work(self):
        # compiled caller: call F; push ecx; fld st0; fstp dword ptr [esp]; pop eax; mov ecx, 1; ret
        self.site(0x450100, b"\x51", b"\xd9\xc0", b"\xd9\x1c\x24", b"\x58", b"\xb9\x01\x00\x00\x00", RET)
        self.assertFalse(self.solve()[self.F]["direct"] & L.BIT["ecx"])

    def test_value_passed_through_ret_to_a_reading_caller(self):
        g = 0x450100
        self.img.put(g, call(g, self.F), RET)                                  # g: call F; ret
        self.img.put(0x450200, call(0x450200, g), store(2), RET)               # reads edx after g
        self.assertTrue(self.solve()[self.F]["direct"] & L.BIT["edx"])

    def test_tail_jump_inherits_the_jumper_callers(self):
        h = 0x450100
        self.img.put(h, jmp(h, self.F))                                        # h: jmp F
        self.img.put(0x450200, call(0x450200, h), store(1), RET)
        self.assertTrue(self.solve()[self.F]["direct"] & L.BIT["ecx"])

    def test_import_call_reads_no_register_but_vtable_call_reads_ecx(self):
        iat = b"\xff\x15" + struct.pack("<I", IAT)                            # call [IAT]
        self.site(0x450100, iat, RET)
        self.assertFalse(self.solve()[self.F]["direct"] & L.BIT["ecx"])
        self.img = Image(); self.img.put(self.F, RET)
        self.site(0x450100, b"\xff\x50\x08", RET)                              # call [eax+8]
        self.assertTrue(self.solve()[self.F]["direct"] & L.BIT["ecx"])

    def test_compiled_callee_reads_only_its_register_arguments(self):
        # after F the caller calls a compiled (std) function whose prologue is `push ecx` (a VC6 local
        # slot): ecx is not live, because a compiled callee reads only its register arguments
        k = 0x450300
        self.img.put(k, b"\x51\x59", RET, style="std")                         # push ecx; pop ecx; ret
        self.site(0x450100, call(0x450105, k), RET)
        self.assertFalse(self.solve()[self.F]["direct"] & L.BIT["ecx"])

    def test_library_region_callee_clobbers_cdecl_scratch(self):
        self.img = Image(0x200000)
        self.img.put(self.F, RET)
        c = 0x5DB0E7
        self.img.put(c, RET)
        self.site(0x450100, call(0x450105, c), store(1), store(2), RET)
        r = self.solve()[self.F]["direct"]
        self.assertFalse(r & L.BIT["ecx"])
        self.assertFalse(r & L.BIT["edx"])

    def test_library_region_callee_does_not_read_cdecl_scratch(self):
        self.img = Image(0x200000)
        self.img.put(self.F, RET)
        c = 0x5DB0E7
        self.img.put(c, b"\x8b\xc1\x8b\xc2", RET, style="asm-like")            # mov eax, ecx; mov eax, edx
        self.site(0x450100, call(0x450105, c), RET)
        r = self.solve()[self.F]["direct"]
        self.assertFalse(r & L.BIT["ecx"])
        self.assertFalse(r & L.BIT["edx"])

    def test_data_reference_means_unknown_callers(self):
        self.site(0x450100, RET)
        struct.pack_into("<I", self.img.mem, DATA - BASE + 0x100, self.F)     # a table holding F
        r = self.solve()[self.F]
        self.assertTrue(r["unknown"])

    def test_no_site_means_unknown(self):
        self.assertTrue(self.solve()[self.F]["unknown"])

    def test_unknown_hand_written_function_gets_everything(self):
        p = self.img.program()
        self.img.fn[0x402000] = (0x402001, "game", "asm-like", "data-ptr")
        self.img.mem[0x402000 - BASE] = 0xC3
        p = self.img.program()
        self.assertEqual(p.full_set(0x402000), L.ALL)
        self.assertEqual(p.full_set(self.F) & L.SCRATCH, p.preserved(self.F) & L.SCRATCH)


class TestCompared(unittest.TestCase):
    def test_void_function_restores_kept_eax_but_not_a_return(self):
        o = L.Outputs(True, L.mask_of(["eax", "ecx"]), False, L.mask_of(["eax", "ecx"]),
                      L.mask_of(["eax", "ecx"]))
        self.assertEqual(L.compared("cdecl", "void", o).restore, frozenset({"eax", "ecx"}))
        self.assertEqual(L.compared("cdecl", "f64", o).restore, frozenset({"eax", "ecx"}))
        self.assertEqual(L.compared("cdecl", "i32", o).restore, frozenset({"ecx"}))
        self.assertEqual(L.compared("cdecl", "u16", o).restore, frozenset({"ecx"}))   # ax is returned

    def test_regs_compares_only_live_bits_and_flags(self):
        o = L.Outputs(True, L.BIT["eax"] | L.PART[("ecx", 1)], False, 0, L.BIT["eax"] | L.PART[("ecx", 1)])
        c = L.compared("regs", "void", o)
        self.assertEqual(c.regs, {"eax": 0xFFFFFFFF, "ecx": 0x0000FF00})
        self.assertEqual(c.flags, frozenset())

    def test_regs_unknown_callers_full_set(self):
        o = L.Outputs(True, L.ALL, True, 0, 0)
        c = L.compared("regs", "void", o)
        self.assertEqual(set(c.regs), set(L.REGS))
        self.assertEqual(c.flags, frozenset(L.FLAGS))

    def test_c_convention_adds_live_scratch_and_restores_kept_ones(self):
        live = L.BIT["ecx"] | L.BIT["edx"] | L.BIT["cf"]
        o = L.Outputs(True, live, False, L.BIT["ecx"], live)
        c = L.compared("thiscall", "i32", o)
        self.assertEqual(c.regs["ecx"], 0xFFFFFFFF)
        self.assertEqual(c.regs["edx"], 0xFFFFFFFF)
        self.assertEqual(c.restore, frozenset({"ecx"}))
        self.assertEqual(c.flags, frozenset({"cf"}))
        self.assertNotIn("eax", c.regs)                    # i32 return: compared as the return value

    def test_c_convention_eax_beyond_a_narrow_return(self):
        o = L.Outputs(True, L.BIT["eax"], False, 0, L.BIT["eax"])
        self.assertEqual(L.compared("cdecl", "u8", o).regs["eax"], 0xFFFFFF00)

    def test_c_convention_unknown_callers_keep_todays_set_plus_kept_scratch(self):
        o = L.Outputs(True, L.ALL, True, L.BIT["edx"], 0)
        c = L.compared("cdecl", "i32", o)
        self.assertEqual(set(c.regs), {"ebx", "esi", "edi", "ebp", "edx"})
        self.assertEqual(c.restore, frozenset({"edx"}))
        self.assertEqual(c.flags, frozenset())

    def test_without_an_entry_the_old_sets(self):
        miss = L.Outputs(False, L.ALL, True, 0)
        self.assertEqual(set(L.compared("cdecl", "i32", miss).regs), {"ebx", "esi", "edi", "ebp"})
        self.assertEqual(set(L.compared("regs", "void", miss).regs), set(L.REGS))


class TestPreserveCallee(unittest.TestCase):
    def test_direct_call_needs_the_callee_proof(self):
        mem = bytearray(0x100)
        mem[0:5] = call(0x1000, 0x1080)
        mem[5] = 0xC3
        read = lambda va, n: bytes(mem[va - 0x1000: va - 0x1000 + n])
        self.assertEqual(preserved(read, 0x1000, 0x1006), set())               # no callee proof: none
        self.assertEqual(preserved(read, 0x1000, 0x1006, callee=lambda t: {"ecx"}), {"ecx"})
        self.assertEqual(preserved(read, 0x1000, 0x1006, callee=lambda t: set()), set())


if __name__ == "__main__":
    unittest.main()
