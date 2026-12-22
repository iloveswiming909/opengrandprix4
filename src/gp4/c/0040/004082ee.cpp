#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004082ee
void __cdecl Car_GetWheelValue_AlwaysZero(gp4::Regs* r) {
    r->eax = 0u;
    r->eflags = (r->eflags & ~0x8d5u) | 0x44u;
}
GP4_IMPL(0x004082ee, Car_GetWheelValue_AlwaysZero, "regs() -> (eax, cf, pf, af, zf, sf, of)")
