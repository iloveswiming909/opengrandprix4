#include <gp4/gp4.h>

// Sets the five bytes 0x00679d18..0x00679d1c to 0xff.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051d4e5
void __cdecl Input_ResetControlBits() {
    GP4_GLOBAL(uint8_t, 0x00679d18) = 0xffu;
    GP4_GLOBAL(uint8_t, 0x00679d19) = 0xffu;
    GP4_GLOBAL(uint8_t, 0x00679d1a) = 0xffu;
    GP4_GLOBAL(uint8_t, 0x00679d1b) = 0xffu;
    GP4_GLOBAL(uint8_t, 0x00679d1c) = 0xffu;
}
GP4_IMPL(0x0051d4e5, Input_ResetControlBits, "cdecl() -> void; globals=fuzz:i32")
