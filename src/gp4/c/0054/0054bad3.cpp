#include <gp4/gp4.h>

// Clears the byte 0x00824569 unless it already is zero.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054bad3
void __cdecl NetLink_BlinkOff_Dead() {
    if (GP4_GLOBAL(uint8_t, 0x00824569) != 0u) {
        GP4_GLOBAL(uint8_t, 0x00824569) = 0u;
    }
}
GP4_IMPL(0x0054bad3, NetLink_BlinkOff_Dead, "cdecl() -> void; globals=fuzz:i32")
