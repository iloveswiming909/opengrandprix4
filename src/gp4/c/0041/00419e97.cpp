#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00419e97
void __cdecl CarPhys_RotAccelBodyToGround(gp4::Regs* r) {
    GP4_GLOBAL(uint32_t, 0x00623e18) = GP4_GLOBAL(uint32_t, 0x006228e8) + GP4_GLOBAL(uint32_t, 0x00607b0c);
    GP4_GLOBAL(uint32_t, 0x00623e1c) = GP4_GLOBAL(uint32_t, 0x006228ec) + GP4_GLOBAL(uint32_t, 0x00607b10);
    GP4_GLOBAL(uint32_t, 0x00623e20) = GP4_GLOBAL(uint32_t, 0x006228f0) + GP4_GLOBAL(uint32_t, 0x00607b14);

    // the callee leaves ebp, edx and the flags of its final add; they stay in the registers
    gp4::call_regs(0x00401adc, *r);

    GP4_GLOBAL(uint32_t, 0x006228dc) = GP4_GLOBAL(uint32_t, 0x00623e24);
    GP4_GLOBAL(uint32_t, 0x006228e0) = GP4_GLOBAL(uint32_t, 0x00623e28);
    const uint32_t last = GP4_GLOBAL(uint32_t, 0x00623e2c);
    GP4_GLOBAL(uint32_t, 0x006228e4) = last;
    r->eax = last;
}
GP4_IMPL(0x00419e97, CarPhys_RotAccelBodyToGround, "regs() -> (eax, edx, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32")
