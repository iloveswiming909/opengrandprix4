#include <gp4/gp4.h>

// Stores 0xff into the byte flag at 0x007a8e01.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051f2c2
void __cdecl DrvAid_RequestLaunchCtrlOff() {
    GP4_GLOBAL(uint8_t, 0x007a8e01) = 0xff;
}
GP4_IMPL(0x0051f2c2, DrvAid_RequestLaunchCtrlOff, "cdecl() -> void")
