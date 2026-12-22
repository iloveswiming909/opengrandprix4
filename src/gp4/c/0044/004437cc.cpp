#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004437cc
uint32_t __cdecl Sim_GetUnusedPhase_Dead() {
    return GP4_GLOBAL(uint32_t, 0x0062ad6c) >> 0x12;
}
GP4_IMPL(0x004437cc, Sim_GetUnusedPhase_Dead, "cdecl() -> u32; globals=fuzz:i32")
