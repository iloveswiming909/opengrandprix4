#include <gp4/gp4.h>

// Static-object initialiser: runs the constructor thunk 0x005b45d0, then tail-calls 0x005b45e0,
// which registers the destructor 0x005b45f0 with the CRT's atexit (0x005daa79); returns its result.
// FUNCTION: GP4 0x005b45c0
int __cdecl FUN_005b45c0() {
    gp4::cdecl_<0x005b45d0, int>();
    return gp4::cdecl_<0x005b45e0, int>();   // 0x005b45e0: atexit(0x005b45f0), its own function
}
GP4_IMPL(0x005b45c0, FUN_005b45c0, "cdecl() -> i32")
