#include <gp4/gp4.h>

// FUNCTION: GP4 0x004fd030
void __stdcall FUN_004fd030(int32_t value) {
    gp4::cdecl_<0x005b4b30, uint8_t>(0xb3, value);
}
GP4_IMPL(0x004fd030, FUN_004fd030, "stdcall(i32) -> void")
