#include <gp4/gp4.h>

// Forwards its two stack arguments, in order, to the CRT routine at 0x005dcd83 and returns its result.
// FUNCTION: GP4 0x0046b360
int __stdcall FUN_0046b360(int a, int b) {
    return gp4::cdecl_<0x005dcd83, int>(a, b);
}
GP4_IMPL(0x0046b360, FUN_0046b360, "stdcall(ptr[0x10]:{0:u8{=0x2a,0x2e,0x73,0x67},1:u8{=0,0x2e,0x70},2:u8{=0,0x67},3:u8{=0,0x61}}, ptr[0x118]:bytes) -> i32")
