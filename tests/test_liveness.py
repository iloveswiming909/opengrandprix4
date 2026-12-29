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

    def thunk_caller(self, pops, *after):
        """h: push edx; push 0; call THUNK (jmp [IMPORT]); then `after`. Does h read edx?"""
        THUNK, SLOT, h = 0x460000, 0x5f0294, 0x402100
        self.img.put(THUNK, b"\xff\x25" + struct.pack("<I", SLOT), kind="crt")
        code = b"\x52" + b"\x6a\x00"
        self.img.put(h, code, call(h + len(code), THUNK), *after, style="asm-like")
        p = self.img.program()
        p.iat, p.import_pop = {SLOT}, pops
        p._insn.clear()
        p.resolve_pops({THUNK: None, h: 0})
        return bool(p.live_in(h) & L.BIT["edx"]), p.ret_pop.get(THUNK)

    def test_an_import_thunk_pops_the_imports_arguments(self):
        slot = 0x5f0294
        self.assertEqual(self.thunk_caller({slot: 4}, b"\x5a", RET), (False, 4))        # pop edx: restored
        self.assertEqual(self.thunk_caller({slot: 4}, b"\x59", RET), (True, 4))         # pop ecx: moved, a read
        self.assertEqual(self.thunk_caller({slot: 8}, b"\x59", RET), (True, 8))         # edx is an argument
        self.assertEqual(self.thunk_caller({}, b"\x5a", RET), (True, None))             # count unknown: may be read

    def test_import_argument_counts_agree_with_the_models(self):
        from gp4re.stubs import STUBS
        n = 0
        for name, (args, _fn) in STUBS.items():
            short = name.split("!", 1)[-1]
            if short in L.IMPORT_ARGS:
                self.assertEqual(L.IMPORT_ARGS[short], args, name)
                n += 1
        self.assertGreater(n, 25)

    def test_masked_call_table(self):
        # and ecx, 1; shl ecx, 2; add ecx, TABLE; call cs:[ecx]
        TABLE, H1, H2, D = 0x450800, 0x402200, 0x402300, 0x402000
        for h in (H1, H2):
            self.img.put(h, RET, style="asm-like")
        self.img.mem[TABLE - BASE: TABLE - BASE + 8] = struct.pack("<2I", H1, H2)
        tail = b"\xc1\xe1\x02" + b"\x81\xc1" + struct.pack("<I", TABLE)
        for head, want in ((b"\x83\xe1\x01", [H1, H2]),                      # and ecx, 1
                           (b"\x83\xe1\x02", None),                         # and ecx, 2: no plain bound
                           (b"\x83\xe2\x01", None),                         # and edx, 1: another register
                           (b"\x83\xe1\x01\x01\xc1", None)):                # add ecx, eax after the mask
            code = head + tail
            self.img.put(D, code, b"\x2e\xff\x11", RET, style="asm-like")
            self.assertEqual(self.img.program().icall_table(D + len(code), D), want, head)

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


class TestConstantLoadsAndCom(unittest.TestCase):
    """Item 53: reads that are none."""
    F = 0x450000

    def ecx_edx(self, *after, at=0x450100, **kw):
        img = Image()
        img.put(self.F, RET)
        img.put(at, call(at, self.F), *after, **kw)
        r, _through = img.program().walk(at + 5, img.fn[at][0], at)       # what this site itself reads
        return {n for n in ("ecx", "edx") if r & L.BIT[n]}

    def test_or_minus_one_and_and_zero_are_constant_loads(self):
        self.assertEqual(self.ecx_edx(b"\x83\xca\xff", store(2), RET), set())              # or edx, -1
        self.assertEqual(self.ecx_edx(b"\x83\xe1\x00", store(1), RET), set())              # and ecx, 0
        self.assertEqual(self.ecx_edx(b"\x83\xca\x7f", store(2), RET), {"edx"})            # or edx, 0x7f
        self.assertEqual(self.ecx_edx(b"\x80\xca\xff", store(2), RET), {"edx"})            # or dl, -1: the rest is read

    def test_and_mask_reads_only_the_parts_it_keeps(self):
        # mov dl,[esi]; and edx,0xff; mov [DATA],edx: the old upper bytes never matter
        self.assertEqual(self.ecx_edx(b"\x8a\x16", b"\x81\xe2\xff\x00\x00\x00", store(2), RET), set())
        self.assertEqual(self.ecx_edx(b"\x81\xe2\xff\x00\x00\x00", store(2), RET), {"edx"})      # dl is old
        self.assertEqual(self.ecx_edx(b"\x8a\x16", b"\x81\xe2\xff\x0f\x00\x00", store(2), RET), {"edx"})  # so is dh

    def test_a_false_start_adds_no_caller(self):
        img = Image()
        img.put(self.F, RET)
        img.put(0x450100, b"\xb9\x05\x00\x00\x00", call(0x450105, self.F), b"\xb9\x01\x00\x00\x00", RET)
        img.fn[0x450105] = (img.fn[0x450100][0], "game", "asm-like", "data-ptr")
        p = img.program()
        self.assertIn(0x450105, {f for f, _r in p.sites()[0][self.F]})
        p.fragments = L.fragments(img.fn, {0x450105})
        self.assertEqual(p.fragments, {0x450105: 0x450100})
        self.assertEqual(p.sites()[0][self.F], [(0x450100, 0x45010A)])

    def test_library_rows_in_the_hand_written_range_follow_the_c_abi(self):
        img = Image()
        img.put(0x402000, store(1), RET)                 # reads ecx: a register argument when hand-written
        p = img.program()
        self.assertTrue(p.live_in(0x402000) & L.BIT["ecx"])
        p = img.program()
        p.lib_rows = frozenset({0x402000})
        self.assertFalse(p.live_in(0x402000) & L.BIT["ecx"])

    def test_an_unknown_exit_keeps_the_other_paths(self):
        # je +7: mov ecx, 1; jmp eax (unknown) | push ecx; pop ecx; mov [DATA], ecx: ecx is read on one path
        self.assertIn("ecx", self.ecx_edx(b"\x74\x07", b"\xb9\x01\x00\x00\x00\xff\xe0", store(1), RET))
        self.assertIn("ecx", self.ecx_edx(b"\x75\x07", b"\xb9\x01\x00\x00\x00\xff\xe0", store(1), RET))

    def test_a_switch_goes_to_its_own_table_only(self):
        # call F; jmp [eax*4+T1] -> A: ret | mov ecx,15; jmp [eax*4+T2] -> B: mov [DATA],ecx; ret
        img, at, t1, t2 = Image(), 0x450100, 0x600100, 0x600200
        img.put(self.F, RET)
        jmp = lambda t: b"\xff\x24\x85" + struct.pack("<I", t)
        img.put(at, call(at, self.F), jmp(t1), RET, b"\xb9\x0f\x00\x00\x00", jmp(t2), store(1), RET)
        a, b = at + 12, at + 25
        p = img.program()
        p.jt = {at: [a, b]}
        self.assertTrue(p.walk(at + 5, img.fn[at][0], at)[0] & L.BIT["ecx"])
        p = img.program()
        p.jt, p.jt_tables = {at: [a, b]}, {at: {t1: [a], t2: [b]}}
        self.assertFalse(p.walk(at + 5, img.fn[at][0], at)[0] & L.BIT["ecx"])

    def test_com_method_call_reads_no_register(self):
        # mov eax,[esi+0x30]; push eax; mov edx,[eax]; call [edx+0x18]
        self.assertEqual(self.ecx_edx(b"\x8b\x46\x30\x50\x8b\x10\xff\x52\x18", RET), set())
        # mov edx,[eax]; push eax; call [edx+0x18]
        self.assertEqual(self.ecx_edx(b"\x8b\x10\x50\xff\x52\x18", RET), set())

    def test_other_vtable_calls_still_read_ecx(self):
        self.assertEqual(self.ecx_edx(b"\x8b\x10\xff\x52\x18", RET), {"ecx"})             # no push of the object
        self.assertEqual(self.ecx_edx(b"\x8b\x10\x50\x53\xff\x52\x18", RET), {"ecx"})     # another argument pushed last
        self.assertEqual(self.ecx_edx(b"\x8b\x10\x8b\x46\x04\x50\xff\x52\x18", RET), {"ecx"})  # eax reloaded between
        self.assertEqual(self.ecx_edx(b"\x8b\x50\x04\x50\xff\x52\x18", RET), {"ecx"})     # not the object's first dword
        # a branch enters between the load and the call
        self.assertEqual(self.ecx_edx(b"\x74\x02", b"\x8b\x10", b"\x50\xff\x52\x18", RET), {"ecx", "edx"})

    def test_hand_written_code_keeps_reading_everything(self):
        self.assertEqual(self.ecx_edx(b"\x8b\x10\x50\xff\x52\x18", RET, at=0x402000), {"ecx"})     # edx is loaded


class TestDeadArgs(unittest.TestCase):
    """Item 59: what a cdecl callee leaves in its own argument slots."""
    F = 0x450000

    def dead(self, *after, at=0x450100):
        img = Image()
        img.put(self.F, RET)
        img.put(at, call(at, self.F), *after)
        return img.program().solve()[self.F]["dead_args"]

    def test_popped_arguments_are_dead(self):
        self.assertEqual(self.dead(b"\x83\xc4\x08", RET), L.DEAD_ARGS_MAX)                 # add esp, 8
        self.assertEqual(self.dead(b"\x59\xc3"), L.DEAD_ARGS_MAX)                          # pop ecx; ret

    def test_a_read_before_the_cleanup_bounds_them(self):
        self.assertEqual(self.dead(b"\x8b\x44\x24\x08", b"\x83\xc4\x08", RET), 8)         # mov eax,[esp+8]
        self.assertEqual(self.dead(b"\x8b\x44\x24\x04", b"\x83\xc4\x08", RET), 4)
        self.assertEqual(self.dead(b"\x8d\x04\x24", b"\x83\xc4\x08", RET), 0)              # lea eax,[esp]

    def test_pushes_and_cleanup_move_the_offsets(self):
        self.assertEqual(self.dead(b"\x50\x8b\x44\x24\x10", b"\x83\xc4\x0c", RET), 12)     # push eax; mov eax,[esp+16]
        self.assertEqual(self.dead(b"\x83\xc4\x04\x8b\x04\x24", RET), 4)                   # add esp,4; mov eax,[esp]

    def test_overwriting_a_slot_is_no_read(self):
        self.assertEqual(self.dead(b"\x89\x04\x24", b"\x83\xc4\x08", RET), L.DEAD_ARGS_MAX)  # mov [esp],eax

    def test_both_branches_count(self):
        self.assertEqual(self.dead(b"\x74\x04", b"\x83\xc4\x08\xc3", b"\x8b\x44\x24\x04\xc3"), 4)

    def test_an_indirect_call_may_pop_what_was_pushed(self):
        # push eax; call esi; mov eax,[esp+4]: offset 0 (nothing popped) or 4 (one slot popped)
        self.assertEqual(self.dead(b"\x50\xff\xd6\x8b\x44\x24\x04", b"\x83\xc4\x08", RET), 0)

    def test_an_import_with_a_known_count_moves_esp_exactly(self):
        # push eax; call [IAT]; mov eax,[esp+4]: offset 4 when the import pops its one argument, 0 when unknown
        code = b"\x50" + b"\xff\x15" + struct.pack("<I", IAT) + b"\x8b\x44\x24\x04", b"\x83\xc4\x08", RET
        for pops, want in (({IAT: 4}, 4), ({}, 0)):
            img = Image()
            img.put(self.F, RET)
            img.put(0x450100, call(0x450100, self.F), *code)
            p = img.program()
            p.import_pop = pops
            self.assertEqual(p.solve()[self.F]["dead_args"], want)

    def test_a_slot_overwritten_by_a_push_or_store_is_no_longer_read(self):
        top = L.DEAD_ARGS_MAX
        self.assertEqual(self.dead(b"\x83\xc4\x04\x50\x8b\x04\x24", b"\x83\xc4\x08", RET), top)   # add esp,4; push eax; mov eax,[esp]
        self.assertEqual(self.dead(b"\x89\x04\x24\x8b\x0c\x24", b"\x83\xc4\x08", RET), top)       # mov [esp],eax; mov ecx,[esp]
        self.assertEqual(self.dead(b"\x89\x04\x24\x8b\x4c\x24\x04", b"\x83\xc4\x08", RET), 4)     # the next slot still counts
        self.assertEqual(self.dead(b"\x89\x04\x24\x8d\x0c\x24", b"\x83\xc4\x08", RET), 0)         # its address: what lies above may be read
        self.assertEqual(self.dead(b"\x88\x04\x24\x8b\x0c\x24", b"\x83\xc4\x08", RET), 0)         # a byte store leaves three bytes

    def test_a_slot_overwritten_on_one_path_only_counts(self):
        # jz +3 skips the store: mov [esp],eax; mov ecx,[esp]
        self.assertEqual(self.dead(b"\x74\x03", b"\x89\x04\x24", b"\x8b\x0c\x24", b"\x83\xc4\x08", RET), 0)

    def test_hand_written_or_unknown_callers_exempt_nothing(self):
        self.assertEqual(self.dead(b"\x83\xc4\x08", RET, at=0x402000), 0)
        img = Image()
        img.put(self.F, RET)
        self.assertEqual(img.program().solve()[self.F]["dead_args"], 0)

    def test_the_gate_uses_it_for_cdecl_only(self):
        from gp4re.spec import parse
        c = L.compared("cdecl", "void", L.Outputs(True, 0, False, 0, 0, 0x40))
        self.assertEqual(c.dead(parse("cdecl(i32, f64) -> void")), 12)
        self.assertEqual(c.dead(parse("stdcall(i32) -> void")), 0)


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
