#include <gp4/gp4.h>

// Posts message 0x401 to the window/handle in 0x00b1c7f0 through FUN_0046ae90, runs FUN_00509ee0,
// clears the flag byte at 0x00b1d3e1 and returns 0.
// FUNCTION: GP4 0x00504c00
int __cdecl FUN_00504c00() {
    gp4::stdcall_<0x0046ae90, int>(GP4_GLOBAL(uint32_t, 0x00b1c7f0), 0x401u, 0u, 0u);
    gp4::cdecl_<0x00509ee0, int>();
    GP4_GLOBAL(uint8_t, 0x00b1d3e1) = 0;
    return 0;
}
GP4_IMPL(0x00504c00, FUN_00504c00, "cdecl() -> i32; globals=fuzz:i32")
