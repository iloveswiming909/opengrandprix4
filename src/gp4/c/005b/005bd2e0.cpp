#include <gp4/gp4.h>

// Forwards its eight stack arguments unchanged to 0x005c7df0, with ecx passed through from the caller
// (`ret 0x20`; the callee pops the arguments).
// FUNCTION: GP4 0x005bd2e0
int32_t __fastcall FUN_005bd2e0(void* self, void* /*edx*/, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7) {
    return gp4::thiscall_<0x005c7df0, int32_t>(self, a0, a1, a2, a3, a4, a5, a6, a7);
}
GP4_IMPL(0x005bd2e0, FUN_005bd2e0, "thiscall(ptr[0x100]:bytes, f32[-1000..1000], f32[-1000..1000], i32, i32, i32, i32, i32, ptr[0x40]:u8{=0x41,0x42,0x20,0})  -> i32")
