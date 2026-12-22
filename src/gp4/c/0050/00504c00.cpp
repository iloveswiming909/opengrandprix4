#include <gp4/gp4.h>

// Posts message 0x401 to the window/handle in 0x00b1c7f0 through Win_PostMessageAndPump_RetResult, runs FUN_00509ee0,
// clears the flag byte at 0x00b1d3e1 and returns 0.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00504c00
int __cdecl GameFlow_PostMsg401_LeaveGame3DToMenu() {
    gp4::stdcall_<0x0046ae90, int>(GP4_GLOBAL(uint32_t, 0x00b1c7f0), 0x401u, 0u, 0u);
    gp4::cdecl_<0x00509ee0, int>();
    GP4_GLOBAL(uint8_t, 0x00b1d3e1) = 0;
    return 0;
}
GP4_IMPL(0x00504c00, GameFlow_PostMsg401_LeaveGame3DToMenu, "cdecl() -> i32; globals=fuzz:i32")
