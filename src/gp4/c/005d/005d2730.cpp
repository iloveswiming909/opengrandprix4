#include <gp4/gp4.h>

// Forwards its three stack arguments to 0x005d9f20 on the sub-object at +0xe0.
// FUNCTION: GP4 0x005d2730
int32_t __fastcall FUN_005d2730(uint8_t* self, void* /*edx*/, int32_t arg0, int32_t arg1, int32_t arg2) {
    return gp4::thiscall_<0x005d9f20, int32_t>(self + 0xe0, arg0, arg1, arg2);
}
GP4_IMPL(0x005d2730, FUN_005d2730, "thiscall(ptr[0x200]:{0x110:u8{=0}}, i32, i32, i32) -> i32")
