#include <gp4/gp4.h>

// Clears the byte flag at 0x00833cf4.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054cd61
void __cdecl MenuText_ClearClipRect() {
    GP4_GLOBAL(uint8_t, 0x00833cf4) = 0u;
}
GP4_IMPL(0x0054cd61, MenuText_ClearClipRect, "cdecl() -> void; globals=fuzz:i32")
