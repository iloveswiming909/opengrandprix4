#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0041276c
uint32_t __cdecl Sim_GetTimeStep() {
    return GP4_GLOBAL(uint32_t, 0x00603854);
}
GP4_IMPL(0x0041276c, Sim_GetTimeStep, "cdecl() -> u32; globals=fuzz:i32")
