#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_wDriverSwitch_BlinkPhase GP4_GLOBAL(uint16_t, 0x00679b58)
#define DAT_00852de8 GP4_GLOBAL(uint16_t, 0x00852de8)

// Advances the blink phase and draws HUD icon frame 0 or 2, chosen by bit 80h.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00442cf5
void __cdecl DriverSwitch_BlinkHudIcon_Frame0or2(gp4::Regs* r) {
    gp4::Regs c = *r;
    uint16_t phase = (uint16_t)(g_wDriverSwitch_BlinkPhase + DAT_00852de8);
    g_wDriverSwitch_BlinkPhase = phase;
    c.edx = (c.edx & 0xffff0000u) | phase;
    c.eax = (phase & 0x80) ? 2u : 0u;
    gp4::call_regs(0x0051f293, c);
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x00442cf5, DriverSwitch_BlinkHudIcon_Frame0or2, "regs(ecx:u32, edx:u32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32")
