#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053827a
void __cdecl Datalogging_Disable() {
    GP4_GLOBAL(uint8_t, 0x00829ba3) = 0u;
}
GP4_IMPL(0x0053827a, Datalogging_Disable, "cdecl() -> void; globals=fuzz:i32")
