#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053e62c
uint32_t __cdecl MenuBg_GetBitmapNo_RetEAX() {
    return GP4_GLOBAL(uint32_t, 0x0082fd70);
}
GP4_IMPL(0x0053e62c, MenuBg_GetBitmapNo_RetEAX, "cdecl() -> u32; globals=fuzz:i32")
