#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005312b7
uint32_t __cdecl GfxCalib_GetReapplyFlag_RetEAX() {
    return GP4_GLOBAL(uint32_t, 0x00827214);
}
GP4_IMPL(0x005312b7, GfxCalib_GetReapplyFlag_RetEAX, "cdecl() -> u32; globals=fuzz:i32")
