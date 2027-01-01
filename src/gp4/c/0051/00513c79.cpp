#include <gp4/gp4.h>

// Tail wrapper: "mov ax, 2; call 0x00531f9c; ret". The upper half of eax is untouched; the
// dispatcher's eax and flags are the result.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00513c79
void __cdecl Options_QuitGame_NoReturn(gp4::Regs* r) {
    r->eax = (r->eax & 0xffff0000u) | 0x02u;
    gp4::call_regs(0x00531f9c, *r);
}
GP4_IMPL(0x00513c79, Options_QuitGame_NoReturn, "regs(eax:u32) -> (eax, cf, pf, af, zf, sf, of); globals=fuzz:i32; model=0x531f9c")
