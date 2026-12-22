#include <gp4/gp4.h>
#include <gp4/flags.h>

// 0x00833cc5 (unaligned dword) -= the dword at 0x00833f64; eax keeps the subtrahend and the
// flags are those of the `sub dword [0x833cc5], eax`.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054d28c
void __cdecl MenuTextCtrl_Op08_StepLeft(gp4::Regs* r) {
    const uint32_t sub = GP4_GLOBAL(uint32_t, 0x00833f64);
    const uint32_t old = GP4_GLOBAL(uint32_t, 0x00833cc5);
    GP4_GLOBAL(uint32_t, 0x00833cc5) = old - sub;
    r->eax = sub;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(old, sub));
}
GP4_IMPL(0x0054d28c, MenuTextCtrl_Op08_StepLeft, "regs() -> (eax, cf, pf, af, zf, sf, of); globals=fuzz:i32")
