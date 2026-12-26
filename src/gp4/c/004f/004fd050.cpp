#include <gp4/gp4.h>

// FUNCTION: GP4 0x004fd050
void __stdcall FUN_004fd050(int32_t first, int32_t second) {
    gp4::cdecl_<0x005b4bd0, uint8_t>(0xc3, first, second);
}
GP4_IMPL(0x004fd050, FUN_004fd050, "stdcall(i32, i32) -> void")
