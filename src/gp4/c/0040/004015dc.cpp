#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004015dc
void __cdecl Rand2_NextByte_AL(gp4::Regs* r) {
    gp4::call_regs(0x004014ba, *r);
}
GP4_IMPL(0x004015dc, Rand2_NextByte_AL, "regs(eax:u32) -> (eax, cf, pf, af, zf, sf, of); globals=layout=state_0062d1b4")
