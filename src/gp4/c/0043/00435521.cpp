#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00435521
void __cdecl Spray_GetFocusIntensity_RetEAX_EDXgap(gp4::Regs* r) {
    r->edx = GP4_GLOBAL(uint32_t, 0x00622570);
    r->eax = GP4_GLOBAL(uint32_t, 0x00622568);
}
GP4_IMPL(0x00435521, Spray_GetFocusIntensity_RetEAX_EDXgap, "regs() -> (eax, edx); globals=fuzz:i32")
