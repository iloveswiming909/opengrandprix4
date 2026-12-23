#include <gp4/gp4.h>

// Static initialiser: registers the atexit destructor at 0x005b5530.
// FUNCTION: GP4 0x005b5520
int32_t __cdecl FUN_005b5520() {
    return gp4::cdecl_<0x005daa79, int32_t>((void*)0x005b5530);
}
GP4_IMPL(0x005b5520, FUN_005b5520, "cdecl() -> i32")
