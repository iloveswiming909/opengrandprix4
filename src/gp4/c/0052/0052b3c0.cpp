#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0052b3c0
void __cdecl CmdLineSw_Echo() {
    GP4_GLOBAL(uint8_t, 0x0081d421) = 0xffu;
}
GP4_IMPL(0x0052b3c0, CmdLineSw_Echo, "cdecl() -> void; globals=fuzz:i32")
