#include <gp4/gp4.h>

// Sets the byte 0x00824569 to 0xff unless it already is.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054bac1
void __cdecl NetLink_BlinkOn_Dead() {
    if (GP4_GLOBAL(uint8_t, 0x00824569) != 0xffu) {
        GP4_GLOBAL(uint8_t, 0x00824569) = 0xffu;
    }
}
GP4_IMPL(0x0054bac1, NetLink_BlinkOn_Dead, "cdecl() -> void; globals=fuzz:i32")
