#include <gp4/gp4.h>

// Static-object initialiser: runs the constructor thunk 0x005b5390, then tail-calls 0x005b53a0,
// which registers the destructor 0x005b53b0 with the CRT's atexit (0x005daa79); returns its result.
// FUNCTION: GP4 0x005b5380
int __cdecl FUN_005b5380() {
    gp4::cdecl_<0x005b5390, int>();
    return gp4::cdecl_<0x005b53a0, int>();   // 0x005b53a0: atexit(0x005b53b0), its own function
}
GP4_IMPL(0x005b5380, FUN_005b5380, "cdecl() -> i32")
