#include <gp4/gp4.h>
#include <gp4/flags.h>

// Renderer pass driver (pushal/popal wrapper): 0x005106a4 and 0x00510676 snapshot the view state into the block at
// 0x00a69878, then the pit-start pair [0x00891504] / [0x00891500] and the word [0x00868558] are stored in
// 0x00a69878 / 0x00a6987c / 0x00a69880 and the scene routine 0x0049dbb0 runs. popal restores every register; the
// flags are those the scene routine leaves.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00510bf3
void __cdecl Frame_RenderRaceFrame_Bridge(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    gp4::call_regs(0x005106a4, c);
    gp4::call_regs(0x00510676, c);
    c.eax = GP4_GLOBAL(uint32_t, 0x00891504);
    GP4_GLOBAL(uint32_t, 0x00a69878) = c.eax;
    c.eax = GP4_GLOBAL(uint32_t, 0x00891500);
    GP4_GLOBAL(uint32_t, 0x00a6987c) = c.eax;
    c.eax = GP4_GLOBAL(uint16_t, 0x00868558);
    GP4_GLOBAL(uint32_t, 0x00a69880) = c.eax;
    gp4::call_regs(0x0049dbb0, c);
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x00510bf3, Frame_RenderRaceFrame_Bridge, "regs(ebp:u32, edi:u32, esi:u32, edx:u32, ecx:u32, ebx:u32, eax:u32) -> (cf, pf, af, zf, sf, of); globals=fuzz:i32; model=0x49dbb0+0x510676+0x5106a4")
