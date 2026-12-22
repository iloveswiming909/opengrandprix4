#include <gp4/gp4.h>

// Clears the two dwords at 0x00874ef0 and 0x00874ee4.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00512b11
void __cdecl View_Clear2dBufferPtrsOnLeave() {
    GP4_GLOBAL(uint32_t, 0x00874ef0) = 0u;
    GP4_GLOBAL(uint32_t, 0x00874ee4) = 0u;
}
GP4_IMPL(0x00512b11, View_Clear2dBufferPtrsOnLeave, "cdecl() -> void; globals=fuzz:i32")
