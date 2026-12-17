"""Emu gate: flags whose last writer on every exit path is the epilogue's `add esp, imm` depend only
on the stack address and are not compared (0x0045b260: `add esp,0x5c; ret`). Flags from data are
still compared. Synthetic images only; no game files needed.
"""
import unittest

from gp4re.emu import epilogue_stack_flags

from test_shape_negated_imm import GP4_BASE, binary

F = GP4_BASE + 0x1000

SUB_ESP_5C = b"\x83\xec\x5c"
ADD_ESP_5C = b"\x83\xc4\x5c"
MOV_EAX_ESP = b"\x8b\x04\x24"     # mov eax, [esp]
TEST_EAX = b"\x85\xc0"
CMP_EAX_1 = b"\x83\xf8\x01"
RET = b"\xc3"
RET_C = b"\xc2\x0c\x00"
PUSH_EBP_MOV = b"\x55\x8b\xec"   # push ebp; mov ebp, esp
LEA_ESP_EBP = b"\x8d\x65\x00"     # lea esp, [ebp]
POP_EBP = b"\x5d"
CALL_SELF_PLUS = b"\xe8\x00\x00\x00\x00"   # call next instruction


def run(code: bytes, starts=None) -> bool:
    return epilogue_stack_flags(binary(GP4_BASE, code), F, starts or {F})


class EpilogueFlagsTests(unittest.TestCase):
    def test_add_esp_last_writer(self):
        self.assertTrue(run(SUB_ESP_5C + MOV_EAX_ESP + ADD_ESP_5C + RET))

    def test_look_through_lea_pop_and_ret_n(self):
        self.assertTrue(run(PUSH_EBP_MOV + SUB_ESP_5C + MOV_EAX_ESP + ADD_ESP_5C + LEA_ESP_EBP + POP_EBP + RET_C))

    def test_data_flags_after_epilogue_are_compared(self):
        self.assertFalse(run(SUB_ESP_5C + ADD_ESP_5C + TEST_EAX + RET))

    def test_one_path_with_data_flags_is_enough(self):
        # test eax,eax; je L; add esp,0x5c; ret; L: cmp eax,1; ret
        body = SUB_ESP_5C + TEST_EAX + b"\x74\x04" + ADD_ESP_5C + RET + CMP_EAX_1 + RET
        self.assertFalse(run(body))

    def test_both_paths_through_add_esp(self):
        # test eax,eax; je L; add esp,0x5c; ret; L: add esp,0x5c; ret
        body = SUB_ESP_5C + TEST_EAX + b"\x74\x04" + ADD_ESP_5C + RET + ADD_ESP_5C + RET
        self.assertTrue(run(body))

    def test_call_after_epilogue_gives_callee_flags(self):
        self.assertFalse(run(SUB_ESP_5C + ADD_ESP_5C + CALL_SELF_PLUS + RET))

    def test_entry_flags_unwritten(self):
        self.assertFalse(run(MOV_EAX_ESP + RET))

    def test_tail_jump_is_not_an_epilogue(self):
        other = F + 0x20
        jmp = b"\xe9" + (other - (F + 11)).to_bytes(4, "little", signed=True)
        code = SUB_ESP_5C + ADD_ESP_5C + jmp
        code += b"\x90" * (0x20 - len(code)) + TEST_EAX + RET
        self.assertFalse(run(code, {F, other}))


if __name__ == "__main__":
    unittest.main()
