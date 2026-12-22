#include <gp4/gp4.h>

// Clears the byte flag at 0x0082fd6b.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053da96
void __cdecl MenuInput_ClearHeldDeviceBits() {
    GP4_GLOBAL(uint8_t, 0x0082fd6b) = 0u;
}
GP4_IMPL(0x0053da96, MenuInput_ClearHeldDeviceBits, "cdecl() -> void; globals=fuzz:i32")
