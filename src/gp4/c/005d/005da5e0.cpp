#include <gp4/gp4.h>

// Stores the two stack arguments at +0xc and +0x10 of the object, then runs 0x005da600 on it.
// FUNCTION: GP4 0x005da5e0
int32_t __fastcall FUN_005da5e0(uint8_t* self, void* /*edx*/, int32_t first, int32_t second) {
    GP4_FIELD(int32_t, self, 0xc) = first;
    GP4_FIELD(int32_t, self, 0x10) = second;
    return gp4::thiscall_<0x005da600, int32_t>(self);
}
GP4_IMPL(0x005da5e0, FUN_005da5e0, "thiscall(ptr[0x100]:{4:u32{=0}}, i32, i32) -> i32; globals=layout=d3ddev_00b2e808; comfail=off")
