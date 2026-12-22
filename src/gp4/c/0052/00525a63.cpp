#include <gp4/gp4.h>

// Clears four state dwords of the 0x006f3aac block: 0x006f3ab8, 0x006f3abc, 0x006f3aac, 0x006f3ab0.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00525a63
void __cdecl TvDirector_ResetTimers() {
    GP4_GLOBAL(uint32_t, 0x006f3ab8) = 0u;
    GP4_GLOBAL(uint32_t, 0x006f3abc) = 0u;
    GP4_GLOBAL(uint32_t, 0x006f3aac) = 0u;
    GP4_GLOBAL(uint32_t, 0x006f3ab0) = 0u;
}
GP4_IMPL(0x00525a63, TvDirector_ResetTimers, "cdecl() -> void; globals=fuzz:i32")
