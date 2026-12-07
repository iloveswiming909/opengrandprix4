#include <gp4/gp4.h>

// Stores its argument into the object block at +0x26d0 (0x005bd340 sets +0xbc there) and records in the
// byte at 0x00b47634 whether the argument is 2.
// FUNCTION: GP4 0x005b7b00
uint8_t __fastcall FUN_005b7b00(uint8_t* self, void* /*edx*/, int32_t value) {
    gp4::thiscall_<0x005bd340, void>(self + 0x26d0, value);
    uint8_t flag = (value == 2);
    GP4_GLOBAL(uint8_t, 0x00b47634) = flag;
    return flag;
}
GP4_IMPL(0x005b7b00, FUN_005b7b00, "thiscall(ptr[0x2800]:bytes, i32{=0,1,2,3}) -> u8")
