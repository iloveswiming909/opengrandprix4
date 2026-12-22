#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00433d87
uint32_t __cdecl CarAnimFb_GetTeamArrivingMask_RetEAX_Unused() {
    return GP4_GLOBAL(uint32_t, 0x0063b95c);
}
GP4_IMPL(0x00433d87, CarAnimFb_GetTeamArrivingMask_RetEAX_Unused, "cdecl() -> u32; globals=fuzz:i32")
