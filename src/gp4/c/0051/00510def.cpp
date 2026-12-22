#include <gp4/gp4.h>

// Clears the two dwords at 0x0088f700 and 0x0088f704.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00510def
void __cdecl Sound_ClearActiveAndGlidingMasks() {
    GP4_GLOBAL(uint32_t, 0x0088f700) = 0u;
    GP4_GLOBAL(uint32_t, 0x0088f704) = 0u;
}
GP4_IMPL(0x00510def, Sound_ClearActiveAndGlidingMasks, "cdecl() -> void; globals=fuzz:i32")
