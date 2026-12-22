#include <gp4/gp4.h>
#include <gp4/flags.h>

// call 0x005ae990 (a bare `ret`); pushal; call 0x004fee30; popal; call 0x005ae990; ret
// The compiled callee 0x004fee30 gets the entry registers; popal then restores every general
// register to its entry value but leaves the flags of the callee's last flag writer. The two calls
// to the empty routine 0x005ae990 change nothing.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00527aad
void __cdecl AccelTime_RefreshRacePositionsGui(gp4::Regs* r) {
    gp4::cdecl_<0x005ae990, void>();
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    gp4::call_regs(0x004fee30, c);
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
    gp4::cdecl_<0x005ae990, void>();
}
GP4_IMPL(0x00527aad, AccelTime_RefreshRacePositionsGui, "regs() -> (cf, pf, af, zf, sf, of); globals=fuzz:i32")
