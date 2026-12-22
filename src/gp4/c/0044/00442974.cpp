#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00442974
void __cdecl DriverSwitch_ClearTimerAndState() {
    GP4_GLOBAL(uint32_t, 0x0066d83c) = 0;
    GP4_GLOBAL(uint16_t, 0x0066d898) = 0;
}
GP4_IMPL(0x00442974, DriverSwitch_ClearTimerAndState, "cdecl() -> void; globals=fuzz:i32")
