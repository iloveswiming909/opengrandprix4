#include <gp4/gp4.h>
#include <gp4/flags.h>

// pushal; call 0x004ffa10; popal; ret
// The callee gets the entry registers; popal then restores every general register to its entry
// value but leaves the flags of the callee's last flag writer.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00547c0c
void __cdecl SeasonScreen_FillGuiTable(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    gp4::call_regs(0x004ffa10, c);
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x00547c0c, SeasonScreen_FillGuiTable, "regs() -> (cf, pf, af, zf, sf, of); globals=fuzz:i32")
