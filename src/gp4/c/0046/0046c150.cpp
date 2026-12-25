#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0046c150 {
    uint32_t Unknown00;
    uint32_t ms;
    uint32_t seconds;
    uint32_t minutes;
    uint32_t hours;
};
#pragma pack(pop)

// Splits a signed millisecond gap into the fields of `self` and formats it as "+  s.mmm" / "-  s.mmm".
// FUNCTION: GP4 0x0046c150
uint8_t __fastcall FUN_0046c150(Unknown_0046c150* self, void* /*edx*/, char* out, int32_t gap) {
    int32_t sign = gap >> 31;
    if ((gap ^ sign) - sign > 9999) {
        return 0;
    }
    uint32_t ms = gap;
    if (gap <= 0) {
        ms = -gap;
    }
    if (ms >= 3600000) {
        self->hours = ms / 3600000;
        ms %= 3600000;
    } else {
        self->hours = 0;
    }
    if (ms >= 60000) {
        self->minutes = ms / 60000;
        ms %= 60000;
    } else {
        self->minutes = 0;
    }
    if (ms >= 1000) {
        self->seconds = ms / 1000;
        ms %= 1000;
    } else {
        self->seconds = 0;
    }
    self->ms = ms;
    if (gap < 0) {
        gp4::cdecl_<0x005db088, int>(out, GP4_ARRAY(const char, 0x00640918), self->seconds, ms);
        return 1;
    }
    gp4::cdecl_<0x005db088, int>(out, GP4_ARRAY(const char, 0x00640928), self->seconds, ms);
    return 1;
}
GP4_IMPL(0x0046c150, FUN_0046c150, "thiscall(ptr[0x18]:bytes, ptr[0x40]:bytes, i32{=0,1,999,1000,1001,9999,10000,0xffffffff,0xfffffc18,0xffffd8f1,0xffffd8f0,0x80000000}) -> u8")
