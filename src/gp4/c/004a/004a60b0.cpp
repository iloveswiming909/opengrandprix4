#include <gp4/gp4.h>

// Pumps pending window messages and returns zero.
// FUNCTION: GP4 0x004a60b0
int __cdecl FUN_004a60b0()
{
    gp4::cdecl_<0x005086b0, int>();
    return 0;
}
GP4_IMPL(0x004a60b0, FUN_004a60b0, "cdecl() -> i32")
