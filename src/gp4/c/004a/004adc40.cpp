#include <gp4/gp4.h>

// Getter: returns the dword global at 0x00a66230.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004adc40
uint32_t __cdecl RainStreaks_GetVertexCount() {
    return GP4_GLOBAL(uint32_t, 0x00a66230);
}
GP4_IMPL(0x004adc40, RainStreaks_GetVertexCount, "cdecl() -> u32; globals=fuzz:i32")
