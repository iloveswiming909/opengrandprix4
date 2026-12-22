#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0043cdf8
void __cdecl Perf_GetAiEngineFactor_EAX_RetEAX(gp4::Regs* r) {
    gp4::call_regs(0x0043cdcc, *r);
}
GP4_IMPL(0x0043cdf8, Perf_GetAiEngineFactor_EAX_RetEAX, "regs(eax:u32[0..4]) -> (eax, cf, pf, af, zf, sf, of); globals=layout=words_0062d210")
