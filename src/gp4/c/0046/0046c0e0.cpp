#include <gp4/gp4.h>

// Formats the millisecond time at +0x2c as "m:ss.mmm" into `out`.
// FUNCTION: GP4 0x0046c0e0
void __fastcall FUN_0046c0e0(uint8_t* self, void* /*edx*/, char* out) {
    uint32_t ms = GP4_FIELD(uint32_t, self, 0x2c);
    uint32_t minutes;
    uint32_t seconds;
    if (ms >= 60000) {
        minutes = ms / 60000;
        ms %= 60000;
    } else {
        minutes = 0;
    }
    if (ms >= 1000) {
        seconds = ms / 1000;
        ms %= 1000;
    } else {
        seconds = 0;
    }
    gp4::cdecl_<0x005db088, int>(out, GP4_ARRAY(const char, 0x006408a4), minutes, seconds, ms);
}
GP4_IMPL(0x0046c0e0, FUN_0046c0e0, "thiscall(ptr[0x38]:{0x2c:u32[0..200000]}, ptr[0x40]:bytes) -> void")
