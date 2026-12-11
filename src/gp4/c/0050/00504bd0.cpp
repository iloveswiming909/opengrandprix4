#include <gp4/gp4.h>

// Posts message 0x402 to the handle at 0x00b1c7f0, marks 0x00b1d3e1 and runs the three setup routines; returns 0.
// FUNCTION: GP4 0x00504bd0
int32_t __cdecl FUN_00504bd0() {
    gp4::stdcall_<0x0046ae90, int32_t>(GP4_GLOBAL(uint32_t, 0x00b1c7f0), 0x402u, 0u, 0u);
    GP4_GLOBAL(uint8_t, 0x00b1d3e1) = 1;
    gp4::cdecl_<0x004ffc50, int32_t>();
    gp4::cdecl_<0x00509c80, int32_t>();
    gp4::cdecl_<0x00509ed0, int32_t>();
    return 0;
}
GP4_IMPL(0x00504bd0, FUN_00504bd0, "cdecl() -> i32; globals=fuzz:i32")
