#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054faf7
void __cdecl WinStack_ResetDepth() {
    GP4_GLOBAL(uint8_t, 0x0083e55c) = 0u;
}
GP4_IMPL(0x0054faf7, WinStack_ResetDepth, "cdecl() -> void; globals=fuzz:i32")
