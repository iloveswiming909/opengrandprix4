#include <gp4/gp4.h>

// Clears the byte flag at 0x0081d427.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0052b499
void __cdecl CmdLineSw_NoDSound() {
    GP4_GLOBAL(uint8_t, 0x0081d427) = 0u;
}
GP4_IMPL(0x0052b499, CmdLineSw_NoDSound, "cdecl() -> void; globals=fuzz:i32")
