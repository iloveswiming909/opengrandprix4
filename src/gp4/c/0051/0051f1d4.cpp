#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051f1d4
// Tail wrapper: `call 0x00520023 ; ret` (the callee answers in CF).
void __cdecl RaceOpt_IsPlayerCarsOnlyWithTwoHumans_CF_Thunk(gp4::Regs* r) {
    gp4::call_regs(0x00520023, *r);
}
GP4_IMPL(0x0051f1d4, RaceOpt_IsPlayerCarsOnlyWithTwoHumans_CF_Thunk, "regs() -> (cf, pf, af, zf, sf, of); globals=layout=neg22_00520023")
