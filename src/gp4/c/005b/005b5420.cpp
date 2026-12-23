#include <gp4/gp4.h>

// Static initialiser: registers the atexit destructor at 0x005b5430.
// FUNCTION: GP4 0x005b5420
int32_t __cdecl FUN_005b5420() {
    return gp4::cdecl_<0x005daa79, int32_t>((void*)0x005b5430);
}
GP4_IMPL(0x005b5420, FUN_005b5420, "cdecl() -> i32")
