#include <gp4/gp4.h>

// Posts message 0x40a (zero wParam and lParam) to the window whose handle is at 0x00b1c7f0.
// FUNCTION: GP4 0x00506d10
int __cdecl FUN_00506d10() {
    return gp4::stdcall_<0x0046ae90, int>(GP4_GLOBAL(uint32_t, 0x00b1c7f0), 0x40au, 0u, 0u);
}
GP4_IMPL(0x00506d10, FUN_00506d10, "cdecl() -> i32; globals=fuzz:i32")
