#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054ba8e
void __cdecl Net_SetInMenusFlag() {
    GP4_GLOBAL(uint8_t, 0x0082fffc) = 0xffu;
}
GP4_IMPL(0x0054ba8e, Net_SetInMenusFlag, "cdecl() -> void; globals=fuzz:i32")
