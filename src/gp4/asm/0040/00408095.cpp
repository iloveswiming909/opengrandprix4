#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00408095
void __cdecl CarWall_SetUseSegLineAnglesFlag_AL(gp4::Regs* r) {
    const uint8_t value = static_cast<uint8_t>(r->eax);
    GP4_GLOBAL(uint8_t, 0x006279f8) = value;
}
GP4_IMPL(0x00408095, CarWall_SetUseSegLineAnglesFlag_AL, "regs(eax:u32) -> ()")
