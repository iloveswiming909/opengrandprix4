"""gp4re.verify.tail_call_hints (item 31): the GP4_IMPL entry delegating its whole body as
`return Helper(...)` with stack arguments is one MSVC tail-call jump away from the helper's
frame writes landing in caller-owned arg slots - 0x00446240 v10.cpp failed the emu gate so."""
import sys
import unittest
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(REPO))
from gp4re.verify import tail_call_hints, _match_brace  # noqa: E402

A = 0x00446240


def src(definition: str) -> str:
    return f"#include <gp4/gp4.h>\n// FUNCTION: GP4 0x{A:08x}\n{definition}\n" \
           f'GP4_IMPL(0x{A:08x}, FUN_{A:08x}, "cdecl() -> i32")\n'


class TailCallHint(unittest.TestCase):
    def test_v10_shape_is_flagged(self):
        txt = src("int __cdecl FUN_00446240(float* out, float* a, float* b) {\n"
                  "    return Body_00446240(out, a, b);\n"
                  "}")
        hints = tail_call_hints(A, txt)
        self.assertEqual(len(hints), 1)
        self.assertIn("Body_00446240", hints[0])
        self.assertIn("tail-call", hints[0])
        self.assertIn("GP4_REGS_ARG", hints[0])

    def test_single_line_body(self):
        txt = src("int __cdecl FUN_00446240(float* out, float* a, float* b) { return Body(out, a, b); }")
        self.assertEqual(len(tail_call_hints(A, txt)), 1)

    def test_casts_in_args_count_as_computed_and_are_not_flagged(self):
        # precision over recall for a non-fatal hint: a same-type cast is a machine-level no-op MSVC
        # could still tail-call, but the 004b2e60 shape (reinterpret_cast extras) genuinely cannot.
        txt = src("int __cdecl FUN_00446240(float* out, float* a, float* b) { return Body((float*)out, a, b); }")
        self.assertEqual(tail_call_hints(A, txt), [])

    def test_extra_computed_args_are_not_flagged(self):
        # src/gp4/c/004b/004b2e60.cpp: 8 outgoing args cannot reuse 5 incoming slots, so no jmp is
        # possible; the function is accepted. The hint must not fire there.
        txt = src("int __cdecl FUN_00446240(Rec* base, int index, int mode) {\n"
                  "    return Body(base, index, mode,\n"
                  "                reinterpret_cast<uint32_t*>(&base), reinterpret_cast<char*>(&index));\n"
                  "}")
        self.assertEqual(tail_call_hints(A, txt), [])

    def test_multiline_signature(self):
        txt = src("int __cdecl FUN_00446240(\n    float* out,\n    float* a,\n    float* b)\n{\n"
                  "    return Body_00446240(out, a, b);\n"
                  "}")
        self.assertEqual(len(tail_call_hints(A, txt)), 1)

    def test_real_body_is_not_flagged(self):
        txt = src("int __cdecl FUN_00446240(float* out, float* a, float* b) {\n"
                  "    int r = Body_00446240(out, a, b);\n"
                  "    return r;\n"
                  "}")
        self.assertEqual(tail_call_hints(A, txt), [])

    def test_no_parameters_means_no_arg_slots(self):
        txt = src("int __cdecl FUN_00446240(void) {\n"
                  "    return Body_00446240();\n"
                  "}")
        self.assertEqual(tail_call_hints(A, txt), [])

    def test_fastcall_register_only_params_are_not_flagged(self):
        txt = src("int __fastcall FUN_00446240(float* self, void* edx) {\n"
                  "    return Body_00446240(self, edx);\n"
                  "}")
        self.assertEqual(tail_call_hints(A, txt), [])

    def test_fastcall_with_a_stack_param_is_flagged(self):
        txt = src("int __fastcall FUN_00446240(float* self, void* edx, float* a) {\n"
                  "    return Body_00446240(self, edx, a);\n"
                  "}")
        hints = tail_call_hints(A, txt)
        self.assertEqual(len(hints), 1)
        self.assertIn("1 stack argument", hints[0])

    def test_original_address_thunks_are_not_flagged(self):
        txt = src("int __cdecl FUN_00446240(float* out) {\n"
                  "    return gp4::cdecl_<0x00461000, int>(out);\n"
                  "}")
        self.assertEqual(tail_call_hints(A, txt), [])

    def test_global_read_macro_body_is_not_flagged(self):
        # src/gp4/c/0050/00504c30.cpp (accepted): reads a global through the macro, no call at all.
        txt = src("int __stdcall FUN_00446240(int x) { return GP4_GLOBAL(int, 0x00ae6620); }")
        self.assertEqual(tail_call_hints(A, txt), [])

    def test_iat_thunk_is_not_flagged(self):
        # src/gp4/c/0044/00446a40.cpp (accepted): the original is itself this HeapAlloc thunk.
        txt = src("void* __cdecl FUN_00446240(uint32_t bytes) {\n"
                  "    return GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, bytes);\n"
                  "}")
        self.assertEqual(tail_call_hints(A, txt), [])

    def test_no_annotation_no_hint(self):
        self.assertEqual(tail_call_hints(A, "int __cdecl FUN_x(int a) { return B(a); }"), [])

    def test_void_return_delegation_is_not_flagged(self):
        # 'return Body(...)' in a void function is legal C++ but not the v10 shape;
        # more importantly a non-return plain call followed by nothing is not this pattern either.
        txt = src("void __cdecl FUN_00446240(float* out) {\n"
                  "    Body_00446240(out);\n"
                  "}")
        self.assertEqual(tail_call_hints(A, txt), [])

    def test_match_brace_skips_strings_and_comments(self):
        text = "{ const char* s = \"}\"; // }\n int x = 0; /* } */ } tail"
        end = _match_brace(text, 0)
        self.assertEqual(text[end:], " tail")

    def test_comment_only_extra_lines_in_body_still_flag(self):
        txt = src("int __cdecl FUN_00446240(float* out, float* a) {\n"
                  "    // forward to the real body\n"
                  "    return Body_00446240(out, a);\n"
                  "}")
        self.assertEqual(len(tail_call_hints(A, txt)), 1)


if __name__ == "__main__":
    unittest.main()
