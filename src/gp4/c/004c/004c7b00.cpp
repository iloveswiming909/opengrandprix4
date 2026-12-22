#include <gp4/gp4.h>

// Returns the float global at 0x00a71858 (fld dword [0xa71858]).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004c7b00
float __cdecl Weather_GetSkydomeDomeHeight() {
    return GP4_GLOBAL(float, 0x00a71858);
}
GP4_IMPL(0x004c7b00, Weather_GetSkydomeDomeHeight, "cdecl() -> f32; globals=fuzz:i32")
