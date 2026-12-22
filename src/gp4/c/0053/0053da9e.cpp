#include <gp4/gp4.h>

// Clears the byte flag at 0x007ab003.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053da9e
void __cdecl MenuMouse_ResetRepeatDelay_Unreferenced() {
    GP4_GLOBAL(uint8_t, 0x007ab003) = 0u;
}
GP4_IMPL(0x0053da9e, MenuMouse_ResetRepeatDelay_Unreferenced, "cdecl() -> void; globals=fuzz:i32")
