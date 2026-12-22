#include <gp4/gp4.h>

// `mov eax, [0x007ad87c]; ret`: returns the 32-bit global in eax. Hand-written callers keep their other
// registers across the call, so this is written in the registers convention: only eax changes.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00530774
void __cdecl Gfx_GetCurrentResolutionMode_RetEAX(gp4::Regs* r) {
    r->eax = GP4_GLOBAL(uint32_t, 0x007ad87c);
}
GP4_IMPL(0x00530774, Gfx_GetCurrentResolutionMode_RetEAX, "regs() -> (eax); globals=fuzz:i32")
