#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054dec7
void __cdecl XInputKey_Tab_Finish() {
    GP4_GLOBAL(uint8_t, 0x00838c28) = 0xffu;
}
GP4_IMPL(0x0054dec7, XInputKey_Tab_Finish, "cdecl() -> void; globals=fuzz:i32")
