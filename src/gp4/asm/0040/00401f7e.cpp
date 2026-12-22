#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00401f7e
void __cdecl RotMatD_MulVecLocalToOuter_YFromYOnly_Unused(gp4::Regs* r) {
    uint8_t* body = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->edx));
    GP4_FIELD(double, body, 0xa8) = GP4_FIELD(double, body, 0xc0) * GP4_FIELD(double, body, 0x78);
}
GP4_IMPL(0x00401f7e, RotMatD_MulVecLocalToOuter_YFromYOnly_Unused, "regs(edx:ptr[0xc8]:f64) -> ()")
