#include <gp4/gp4.h>

// Clears the dword global at 0x00a66230 and returns 0.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004adc30
int32_t __cdecl RainStreak_ResetVertexCount() {
    GP4_GLOBAL(uint32_t, 0x00a66230) = 0;
    return 0;
}
GP4_IMPL(0x004adc30, RainStreak_ResetVertexCount, "cdecl() -> i32; globals=fuzz:i32")
