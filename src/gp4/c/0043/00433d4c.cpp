#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00433d4c
uint32_t __cdecl Game_GetTime_RetEAX() {
    return GP4_GLOBAL(uint32_t, 0x0066d814);
}
GP4_IMPL(0x00433d4c, Game_GetTime_RetEAX, "cdecl() -> u32; globals=fuzz:i32")
