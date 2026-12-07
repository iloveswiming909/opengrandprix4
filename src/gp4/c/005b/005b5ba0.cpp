#include <gp4/gp4.h>

// Forwards its two stack arguments to 0x005b5780 on the sub-object at +0x18 of this (`add ecx, 0x18`)
// and returns its result.
// FUNCTION: GP4 0x005b5ba0
int32_t __fastcall FUN_005b5ba0(uint8_t* self, void* /*edx*/, int32_t first, int32_t second) {
    return gp4::thiscall_<0x005b5780, int32_t>(self + 0x18, first, second);
}
GP4_IMPL(0x005b5ba0, FUN_005b5ba0, "thiscall(ptr[0x100]:{0x40:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:u32{=0}}}}}, i32, i32) -> i32")
