#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00418fca
void __cdecl CarSound_GetRefRpm_RetEAX(gp4::Regs* r) {
    r->eax = GP4_GLOBAL(uint32_t, 0x00603a64);
}
GP4_IMPL(0x00418fca, CarSound_GetRefRpm_RetEAX, "regs() -> (eax); globals=fuzz:i32")
