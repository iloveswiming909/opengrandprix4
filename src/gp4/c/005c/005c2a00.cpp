#include <gp4/gp4.h>

// Static initialiser: registers the atexit destructor at 0x005c2a10.
// FUNCTION: GP4 0x005c2a00
int32_t __cdecl FUN_005c2a00() {
    return gp4::cdecl_<0x005daa79, int32_t>((void*)0x005c2a10);
}
GP4_IMPL(0x005c2a00, FUN_005c2a00, "cdecl() -> i32")
