#include <gp4/gp4.h>

// Tail wrapper: `mov eax, 3 ; call 0x00528623 ; ret`. All registers and the flags come back from the
// callee.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005337a9
void __cdecl Menu_Op80_ShowGuiScreen3(gp4::Regs* r) {
    r->eax = 3u;
    gp4::call_regs(0x00528623, *r);
}
GP4_IMPL(0x005337a9, Menu_Op80_ShowGuiScreen3, "regs() -> (eax, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=mode_007aafd3")
