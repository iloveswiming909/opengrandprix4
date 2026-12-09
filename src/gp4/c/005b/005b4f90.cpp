#include <gp4/gp4.h>

// Static-object initialiser: runs the constructor thunk 0x005b4fa0, then tail-calls 0x005b4fb0,
// which registers the destructor 0x005b4fc0 with the CRT's atexit (0x005daa79); returns its result.
// FUNCTION: GP4 0x005b4f90
int __cdecl FUN_005b4f90() {
    gp4::cdecl_<0x005b4fa0, int>();
    return gp4::cdecl_<0x005b4fb0, int>();   // 0x005b4fb0: atexit(0x005b4fc0), its own function
}
GP4_IMPL(0x005b4f90, FUN_005b4f90, "cdecl() -> i32")
