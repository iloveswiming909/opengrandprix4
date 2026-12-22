#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0052b3c8
void __cdecl CmdLineSw_NoStateLoad() {
    GP4_GLOBAL(uint8_t, 0x00826e5f) = 0u;
}
GP4_IMPL(0x0052b3c8, CmdLineSw_NoStateLoad, "cdecl() -> void; globals=fuzz:i32")
