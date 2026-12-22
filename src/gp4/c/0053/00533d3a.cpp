#include <gp4/gp4.h>

// Marks the two byte slots 0x00828103 and 0x00828105 as unused (0xff).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00533d3a
void __cdecl TextInputKey_Enter() {
    GP4_GLOBAL(uint8_t, 0x00828103) = 0xffu;
    GP4_GLOBAL(uint8_t, 0x00828105) = 0xffu;
}
GP4_IMPL(0x00533d3a, TextInputKey_Enter, "cdecl() -> void; globals=fuzz:i32")
