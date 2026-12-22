#include <gp4/gp4.h>

// Clears the byte flag at 0x0081d428.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0052b4a1
void __cdecl CmdLineSw_NoDPlay() {
    GP4_GLOBAL(uint8_t, 0x0081d428) = 0u;
}
GP4_IMPL(0x0052b4a1, CmdLineSw_NoDPlay, "cdecl() -> void; globals=fuzz:i32")
