#include <gp4/gp4.h>

// Reads the local clock through 0x0052accd (eax = wSecond, ecx = minute with the hour in bits 8..15,
// edx = the second in bits 8..15) and stores dx at 0x0081d35c and cx at 0x0081d35e. Registers and flags are
// what the callee leaves.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0052ac8f
void __cdecl Clock_StoreStartupTime(gp4::Regs* r) {
    gp4::Regs c = *r;
    gp4::call_regs(0x0052accd, c);
    GP4_GLOBAL(uint16_t, 0x0081d35c) = static_cast<uint16_t>(c.edx);
    GP4_GLOBAL(uint16_t, 0x0081d35e) = static_cast<uint16_t>(c.ecx);
    *r = c;
}
GP4_IMPL(0x0052ac8f, Clock_StoreStartupTime, "regs() -> (eax, ecx, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32")
