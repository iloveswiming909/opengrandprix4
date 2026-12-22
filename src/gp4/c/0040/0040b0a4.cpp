#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0040b0a4
uint32_t __cdecl PitLane_GetApproachSegCount_RetEAX() {
    return GP4_GLOBAL(uint16_t, 0x0062d22a);
}
GP4_IMPL(0x0040b0a4, PitLane_GetApproachSegCount_RetEAX, "cdecl() -> u32; globals=layout=word_0062d22a")
