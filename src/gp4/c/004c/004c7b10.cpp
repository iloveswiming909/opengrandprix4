#include <gp4/gp4.h>

// Returns the float global at 0x00a7185c (fld dword [0xa7185c]).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004c7b10
float __cdecl Weather_GetSkydomeHorizonHeightForReflections() {
    return GP4_GLOBAL(float, 0x00a7185c);
}
GP4_IMPL(0x004c7b10, Weather_GetSkydomeHorizonHeightForReflections, "cdecl() -> f32; globals=fuzz:i32")
