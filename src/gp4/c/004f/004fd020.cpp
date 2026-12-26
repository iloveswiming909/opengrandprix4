#include <gp4/gp4.h>

// Calls the routine 0x005b4c00 with the constant 0xb3.
// FUNCTION: GP4 0x004fd020
void __cdecl FUN_004fd020() {
    gp4::cdecl_<0x005b4c00, uint8_t>(0xb3);
}
GP4_IMPL(0x004fd020, FUN_004fd020, "cdecl() -> void")
