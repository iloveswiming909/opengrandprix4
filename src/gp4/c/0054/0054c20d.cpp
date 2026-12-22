#include <gp4/gp4.h>

// Calls the two-argument routine 0x0054c21d (stdcall, `ret 8`) with the constants 0x897 and 200 and
// returns its result.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054c20d
int __cdecl WinMsgBox_NoTimer() {
    return gp4::stdcall_<0x0054c21d, int>(0x897, 200);
}
GP4_IMPL(0x0054c20d, WinMsgBox_NoTimer, "cdecl() -> i32; globals=fuzz:i32")
