#include <gp4/gp4.h>

// Stores 0xff into the byte flag at 0x0081d425.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0052b489
void __cdecl CmdLineSw_SetManualDetail() {
    GP4_GLOBAL(uint8_t, 0x0081d425) = 0xff;
}
GP4_IMPL(0x0052b489, CmdLineSw_SetManualDetail, "cdecl() -> void; globals=fuzz:i32")
