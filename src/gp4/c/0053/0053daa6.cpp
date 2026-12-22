#include <gp4/gp4.h>

// Clears the byte flag at 0x007ab003 (same global as 0x0053da9e; many callers).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053daa6
void __cdecl MenuMouse_ResetRepeatDelay() {
    GP4_GLOBAL(uint8_t, 0x007ab003) = 0u;
}
GP4_IMPL(0x0053daa6, MenuMouse_ResetRepeatDelay, "cdecl() -> void; globals=fuzz:i32")
