#include <gp4/gp4.h>

// Calls the two-argument routine 0x0054c21d (stdcall, `ret 8`) with the constants 0xb47 and 200 and
// returns its result.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054c1ed
int __cdecl WinMsgBox_GP4AlreadyRunning() {
    return gp4::stdcall_<0x0054c21d, int>(0xb47, 200);
}
GP4_IMPL(0x0054c1ed, WinMsgBox_GP4AlreadyRunning, "cdecl() -> i32; globals=fuzz:i32")
