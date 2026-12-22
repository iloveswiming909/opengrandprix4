#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00422833
void __cdecl PhysBody_FreeSlot_EAX(gp4::Regs* r) {
    GP4_ARRAY(uint8_t, 0x0063bcfc)[r->eax] = 0u;
}
GP4_IMPL(0x00422833, PhysBody_FreeSlot_EAX, "regs(eax:u32[0..63]) -> (); globals=layout=bytes_0063bcfc")
