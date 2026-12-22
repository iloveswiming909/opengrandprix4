#include <gp4/gp4.h>
#include <gp4/flags.h>

// pushal wrapper: saves the current state into slot 2 (0x00510309), then restores slot 1
// (0x0051006c). popal restores every GPR; the flags are whatever the restore routine leaves.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051057f
void __cdecl ViewCtx_Dead_StoreSlot2LoadSlot1(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.eax = 2u;
    gp4::call_regs(0x00510309, c);
    c.eax = 1u;
    gp4::call_regs(0x0051006c, c);
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x0051057f, ViewCtx_Dead_StoreSlot2LoadSlot1, "regs() -> (cf, pf, af, zf, sf, of); globals=layout=save_00510309")
