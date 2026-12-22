#include <gp4/gp4.h>

// Sets the two adjacent flag bytes at 0x00828104 and 0x00828103 to 0xff (in that order).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00533d2b
void __cdecl TextInputKey_Escape() {
    GP4_GLOBAL(uint8_t, 0x00828104) = 0xffu;
    GP4_GLOBAL(uint8_t, 0x00828103) = 0xffu;
}
GP4_IMPL(0x00533d2b, TextInputKey_Escape, "cdecl() -> void; globals=fuzz:i32")
