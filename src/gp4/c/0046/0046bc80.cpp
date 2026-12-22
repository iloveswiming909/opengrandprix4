#include <gp4/gp4.h>
#include <gp4/types/Class_005f0758.h>


// Formats the two integers at +0xc and +8 as "%02d:%02d" (a clock reading) into the caller's
// buffer through the CRT sprintf (0x005db088) and returns its result.
// FUNCTION: GP4 0x0046bc80
int __fastcall Class_005f06f8_FormatClock(Class_005f0758* self, void* /*edx*/, char* buffer) {
    return gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x00640898), self->part_00c, self->part_008);
}
GP4_IMPL(0x0046bc80, Class_005f06f8_FormatClock, "thiscall(ptr[0x20]:{8:i32, 0xc:i32}, ptr[0x40]:bytes) -> i32")
