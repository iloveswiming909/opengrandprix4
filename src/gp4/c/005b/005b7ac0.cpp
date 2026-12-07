#include <gp4/gp4.h>

// Forwards its eight stack arguments to 0x005bd2e0 on the sub-object at +0x26d0 (`ret 0x20`).
// FUNCTION: GP4 0x005b7ac0
int32_t __fastcall FUN_005b7ac0(void* self, void* /*edx*/, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4,
                                int32_t a5, int32_t a6, int32_t a7) {
    return gp4::thiscall_<0x005bd2e0, int32_t>((uint8_t*)self + 0x26d0, a0, a1, a2, a3, a4, a5, a6, a7);
}
GP4_IMPL(0x005b7ac0, FUN_005b7ac0, "thiscall(ptr[0x2800]:bytes, f32[-1000..1000], f32[-1000..1000], i32, i32, i32, i32, i32, ptr[0x40]:u8{=0x41,0x42,0x20,0}) -> i32")
