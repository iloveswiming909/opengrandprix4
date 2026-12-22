#include <gp4/gp4.h>

// Stores 0xff into the byte flag at 0x00838c28.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054debf
void __cdecl XInputKey_Escape_Finish() {
    GP4_GLOBAL(uint8_t, 0x00838c28) = 0xff;
}
GP4_IMPL(0x0054debf, XInputKey_Escape_Finish, "cdecl() -> void; globals=fuzz:i32")
