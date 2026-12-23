#include <gp4/gp4.h>

// Stores value at +0x388 (which == 0) or +0x38c (which == 1), then passes which to 0x005c69b0.
// FUNCTION: GP4 0x005c5ca0
void __fastcall FUN_005c5ca0(uint8_t* self, void* /*edx*/, int32_t which, int32_t value) {
    if (which == 0) {
        GP4_FIELD(int32_t, self, 0x388) = value;
        gp4::thiscall_<0x005c69b0, void>(self, which);
        return;
    }
    if (which == 1) {
        GP4_FIELD(int32_t, self, 0x38c) = value;
    }
    gp4::thiscall_<0x005c69b0, void>(self, which);
}
GP4_IMPL(0x005c5ca0, FUN_005c5ca0, "thiscall(ptr[0x400]:{0x28c:u32{=0}, 0x290:u32{=0}, 0x3cc:u8{=1}}, i32{=0,1,2}, i32[-100..0]) -> void")
