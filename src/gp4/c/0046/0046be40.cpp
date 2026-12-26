#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0046be40 {
    uint8_t Unknown00[0x2c];
    uint32_t Time2c;
};
#pragma pack(pop)

#define DAT_00a663b4 GP4_GLOBAL(int32_t, 0x00a663b4)

// Formats the time at +0x2c (milliseconds) as "m:ss.t" behind a prefix through the CRT sprintf
// (0x005db088). The prefix is chosen by the global at 0x00a663b4 and the second argument. The third
// argument selects a switch case; every case prints the same text. A negative time prints nothing:
// the "%01d" branch cannot be reached.
// FUNCTION: GP4 0x0046be40
void __fastcall FUN_0046be40(Unknown_0046be40* self, void* /*edx*/, char* buffer, int alternate, unsigned int kind) {
    uint32_t time = self->Time2c;
    if ((int32_t)time < 0) {
        if (time <= 0x80000000u) {
            int8_t digit = (int8_t)-(int8_t)(time != 0);
            if (digit >= 0 && digit <= 10) {
                gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x00640910), (int)digit);
            }
        }
        return;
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
    int tenths = (int)time / 100;
    if (DAT_00a663b4 == 0) {
        if (alternate == 0) {
            switch (kind) {
            case 0:
            case 5:
                gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x006408fc), minutes, seconds, tenths);
                return;
            case 1:
            case 3:
                gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x006408fc), minutes, seconds, tenths);
                return;
            default:
                gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x006408fc), minutes, seconds, tenths);
                return;
            }
        }
        switch (kind) {
        case 0:
        case 5:
            gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x006408e8), minutes, seconds, tenths);
            return;
        case 1:
        case 3:
            gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x006408e8), minutes, seconds, tenths);
            return;
        default:
            gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x006408e8), minutes, seconds, tenths);
            return;
        }
    }
    if (alternate == 0) {
        switch (kind) {
        case 0:
        case 5:
            gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x006408d4), minutes, seconds, tenths);
            return;
        case 1:
        case 3:
            gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x006408d4), minutes, seconds, tenths);
            return;
        default:
            gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x006408d4), minutes, seconds, tenths);
            return;
        }
    }
    switch (kind) {
    case 0:
    case 5:
        gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x006408c0), minutes, seconds, tenths);
        return;
    case 1:
    case 3:
        gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x006408c0), minutes, seconds, tenths);
        return;
    default:
        gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x006408c0), minutes, seconds, tenths);
        return;
    }
}
GP4_IMPL(0x0046be40, FUN_0046be40, "thiscall(ptr[0x40]:{0x2c:u32{=0,1,99,100,999,1000,1001,59999,60000,60001,125678,3599999,0x7fffffff,0x80000000,0x80000001,0xffffffff}}, ptr[0x80]:bytes, i32{=0,1}, u32{=0,1,2,3,4,5,6,0xffffffff}) -> void; gfields={0x00a663b4:u32{=0,1}}")
