#include <gp4/gp4.h>

// Static initialiser: registers the static destructor at 0x005b4fc0 with atexit.
// FUNCTION: GP4 0x005b4fb0
int32_t __cdecl FUN_005b4fb0() {
    return gp4::cdecl_<0x005daa79, int32_t>((void*)0x005b4fc0);
}
GP4_IMPL(0x005b4fb0, FUN_005b4fb0, "cdecl() -> i32")
