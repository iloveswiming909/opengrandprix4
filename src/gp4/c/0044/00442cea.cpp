#include <gp4/gp4.h>
#include <gp4/flags.h>

// `mov eax, 3 ; call 0x0051f293 ; ret`.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00442cea
void __cdecl DriverSwitch_DrawHudIcon_Frame3(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.eax = 3u;
    gp4::call_regs(0x0051f293, c);
    r->eax = c.eax;
    r->edx = c.edx;
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x00442cea, DriverSwitch_DrawHudIcon_Frame3, "regs(edx:u32) -> (eax, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32")
