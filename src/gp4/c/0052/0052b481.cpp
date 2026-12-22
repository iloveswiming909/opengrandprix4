#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0052b481
void __cdecl CmdLineSw_NoIntro() {
    GP4_GLOBAL(uint8_t, 0x0081d424) = 0u;
}
GP4_IMPL(0x0052b481, CmdLineSw_NoIntro, "cdecl() -> void; globals=fuzz:i32")
