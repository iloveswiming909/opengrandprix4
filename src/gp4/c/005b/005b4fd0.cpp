#include <gp4/gp4.h>

// Static-object initialiser: runs the constructor thunk 0x005b4fe0, then tail-calls 0x005b4ff0,
// which registers the destructor 0x005b5000 with the CRT's atexit (0x005daa79); returns its result.
// FUNCTION: GP4 0x005b4fd0
int __cdecl FUN_005b4fd0() {
    gp4::cdecl_<0x005b4fe0, int>();
    return gp4::cdecl_<0x005b4ff0, int>();   // 0x005b4ff0: atexit(0x005b5000), its own function
}
GP4_IMPL(0x005b4fd0, FUN_005b4fd0, "cdecl() -> i32")
