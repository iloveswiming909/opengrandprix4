#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0046bdb0 {
    uint8_t Unknown00[0x2c];
    uint32_t Time2c;
};
#pragma pack(pop)

// Formats a time in milliseconds into the caller's buffer as "%01d:%02d.%03d", or "-:--.---" above 600000.
// FUNCTION: GP4 0x0046bdb0
int __fastcall FUN_0046bdb0(Unknown_0046bdb0* self, void* /*edx*/, char* buffer) {
    uint32_t time = self->Time2c;
    if (time > 600000u) {
        return gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x0063e910), GP4_ARRAY(const char, 0x006408b4));
    }
    uint32_t minutes;
    if (time >= 60000u) {
        minutes = time / 60000u;
        time %= 60000u;
    } else {
        minutes = 0;
    }
    uint32_t seconds;
    if (time >= 1000u) {
        seconds = time / 1000u;
        time %= 1000u;
    } else {
        seconds = 0;
    }
    return gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x006408a4), minutes, seconds, time);
}
GP4_IMPL(0x0046bdb0, FUN_0046bdb0, "thiscall(ptr[0x40]:{0x2c:u32{0,1,999,1000,59999,60000,61001,599999,600000,600001,0x7fffffff}}, ptr[0x80]:bytes) -> i32")
