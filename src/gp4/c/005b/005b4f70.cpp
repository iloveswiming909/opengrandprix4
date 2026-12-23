#include <gp4/gp4.h>

// Static initialiser: registers ResourceCache_StaticDestroy (0x005b4f80) with atexit.
// FUNCTION: GP4 0x005b4f70
int32_t __cdecl FUN_005b4f70() {
    return gp4::cdecl_<0x005daa79, int32_t>((void*)0x005b4f80);
}
GP4_IMPL(0x005b4f70, FUN_005b4f70, "cdecl() -> i32")
