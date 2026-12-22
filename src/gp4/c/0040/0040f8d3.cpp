#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0040f8d3
uint32_t __cdecl DrvAid_GetSuggestedGearShown_RetEAX() {
    return GP4_GLOBAL(uint32_t, 0x0062fbf8);
}
GP4_IMPL(0x0040f8d3, DrvAid_GetSuggestedGearShown_RetEAX, "cdecl() -> u32; globals=fuzz:i32")
