#include <gp4/gp4.h>

// Returns the constant pair eax = 0x1e, edx = 5; no flags are touched.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051fbae
void __cdecl WeatherPattern_GetRangeConsts_RetEAX30_EDX5(gp4::Regs* r) {
    r->eax = 0x1eu;
    r->edx = 5u;
}
GP4_IMPL(0x0051fbae, WeatherPattern_GetRangeConsts_RetEAX30_EDX5, "regs() -> (eax, edx)")
