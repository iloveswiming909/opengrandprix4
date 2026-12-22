#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00442e04
void __cdecl DriverSwitch_ViewToCurrentHumanCar() {
    GP4_GLOBAL(uint32_t, 0x00852d3c) = GP4_GLOBAL(uint32_t, 0x0066d81c);
    GP4_GLOBAL(uint8_t, 0x00852d57) = 0;
    GP4_GLOBAL(uint8_t, 0x00852d5c) = 0;
}
GP4_IMPL(0x00442e04, DriverSwitch_ViewToCurrentHumanCar, "cdecl() -> void; globals=fuzz:i32")
