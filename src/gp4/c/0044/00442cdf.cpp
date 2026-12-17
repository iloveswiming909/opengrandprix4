#include <gp4/gp4.h>
#include <gp4/flags.h>

// `mov eax, 1 ; call 0x0051f293 ; ret`.
// FUNCTION: GP4 0x00442cdf
void __cdecl FUN_00442cdf(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.eax = 1u;
    gp4::call_regs(0x0051f293, c);
    r->eax = c.eax;
    r->edx = c.edx;
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x00442cdf, FUN_00442cdf, "regs(edx:u32) -> (eax, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32")
