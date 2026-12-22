#include <gp4/gp4.h>

// `mov eax, [0x00833f40]; ret`: returns the 32-bit global in eax. Hand-written callers keep their other
// registers across the call, so this is written in the registers convention: only eax changes.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054cb78
void __cdecl MenuText_GetNeverWrittenDword_RetEAX(gp4::Regs* r) {
    r->eax = GP4_GLOBAL(uint32_t, 0x00833f40);
}
GP4_IMPL(0x0054cb78, MenuText_GetNeverWrittenDword_RetEAX, "regs() -> (eax); globals=fuzz:i32")
