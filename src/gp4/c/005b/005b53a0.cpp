#include <gp4/gp4.h>

// Static initialiser: registers the atexit destructor at 0x005b53b0.
// FUNCTION: GP4 0x005b53a0
int32_t __cdecl FUN_005b53a0() {
    return gp4::cdecl_<0x005daa79, int32_t>((void*)0x005b53b0);
}
GP4_IMPL(0x005b53a0, FUN_005b53a0, "cdecl() -> i32")
