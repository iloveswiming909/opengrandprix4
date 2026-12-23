#include <gp4/gp4.h>
#include <gp4/flags.h>

// Draw routine of the cockpit view angle slider item of the graphics detail menu (record in esi):
// the slider and, unless bit 4 of the item flags is set, 0x6400 divided by the variable's value
// (0 stays 0) as a number followed by the item's text (after gp4-decomp's note, deoka31).
// pushal/popal wrapper: only flags and memory change.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00530608
void __cdecl GfxDetailMenu_DrawCockpitAngleSlider_ESI(gp4::Regs* regs) {
    gp4::Regs r = *regs;
    const uint32_t menu = r.esi;
    r.eax = 0;
    gp4::call_regs(0x0054cb71, r);

    r.eax = 0x7fff;
    if (GP4_FIELD(uint8_t, menu, 0x1f) & 0x20) {
        r.eax = 0x318;
    }
    gp4::call_regs(0x0054cc96, r);
    gp4::call_regs(0x0053a8f9, r);

    if ((GP4_FIELD(uint8_t, menu, 0x1f) & 0x10) == 0) {
        r.ebx = GP4_FIELD(uint16_t, menu, 4);
        r.ebp = GP4_FIELD(uint16_t, menu, 8);
        r.ebx = (r.ebx + r.ebp) >> 1;
        const uint32_t centre = r.ebx;
        r.ebx = GP4_FIELD(uint32_t, menu, 0xe);
        gp4::call_regs(0x00539944, r);
        r.ebx = r.eax;
        r.eax = 0x6400;
        r.edx = 0;
        if (r.ebx > r.edx) {
            const uint32_t value = r.eax;
            r.eax = value / r.ebx;
            r.edx = value % r.ebx;
        } else {
            r.eax = r.ebx;
            r.edx = 0;
        }
        r.edi = 0x00823100;
        r.ebx &= 0xffff00ffu;
        gp4::call_regs(0x0054dad5, r);
        r.esi = GP4_FIELD(uint32_t, menu, 0x12);
        gp4::call_regs(0x0054d798, r);
        r.ebx = centre;
        r.esi = 0x00823100;
        gp4::cdecl_<0x0054d707, void>();
        gp4::call_regs(0x0054d211, r);
    }

    r.eax = 1;
    gp4::call_regs(0x0054cb71, r);
    r.eax = 0x7fff;
    gp4::call_regs(0x0054cc96, r);
    regs->eflags = gp4::flags::merge(regs->eflags, r.eflags);
}
GP4_IMPL(0x00530608, GfxDetailMenu_DrawCockpitAngleSlider_ESI, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:ptr[0x40]:{*bytes, 0xd:u8, 0xe:ptr[8]:bytes, 0x12:u32{=0,1,2,3,5,6,7}, 0x1f:u8{=0,8,0x10,0x20,0x28,0x30}}, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=script_0054d798+list_00549db9")
