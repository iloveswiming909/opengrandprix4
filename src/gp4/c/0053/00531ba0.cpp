#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_nHotLapMenu_LapCount GP4_GLOBAL(uint32_t, 0x00827d75)

// Draw routine of the hot lap menu item showing "<n> Lap available" / "<n> Laps available"
// (texts 244h/245h), centred on the item record in esi (after gp4-decomp's note, deoka31).
// pushal/popal wrapper: only flags and memory change.
// FUNCTION: GP4 0x00531ba0
void __cdecl HotLapMenu_DrawLapsAvailableText_ESI(gp4::Regs* regs) {
    gp4::Regs r = *regs;
    const uint32_t menu = r.esi;
    r.eax = 0x1f1f;
    gp4::call_regs(0x0054cc96, r);

    r.ebx = GP4_FIELD(uint16_t, menu, 4);
    r.eax = GP4_FIELD(uint16_t, menu, 6);
    r.ebp = GP4_FIELD(uint16_t, menu, 8);
    r.ecx = GP4_FIELD(uint16_t, menu, 0xa);
    gp4::call_regs(0x00549db9, r);
    gp4::call_regs(0x00531b3d, r);
    gp4::call_regs(0x0054cbd1, r);

    r.ebx = GP4_FIELD(uint16_t, menu, 4);
    r.ebp = GP4_FIELD(uint16_t, menu, 8);
    r.ebx = (r.ebx + r.ebp) >> 1;
    const uint32_t centre = r.ebx;
    r.eax = g_nHotLapMenu_LapCount;
    r.edi = 0x00823100;
    r.ebx &= 0xffff00ffu;
    gp4::call_regs(0x0054dad5, r);
    gp4::call_regs(0x0054da9d, r);
    r.esi = 0x244;
    if (g_nHotLapMenu_LapCount != 1) {
        r.esi = 0x245;
    }
    gp4::call_regs(0x0054d798, r);
    r.ebx = centre;
    r.esi = 0x00823100;
    gp4::cdecl_<0x0054d707, void>();
    gp4::call_regs(0x0054d211, r);

    r.eax = 0x7fff;
    gp4::call_regs(0x0054cc96, r);
    regs->eflags = gp4::flags::merge(regs->eflags, r.eflags);
}
GP4_IMPL(0x00531ba0, HotLapMenu_DrawLapsAvailableText_ESI, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:ptr[0x10]:bytes, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=script_0054d798+list_00549db9; gfields={0x00827d75:u32{=0,1,2,10,0xffffffff}, 0x00836156:ptr[0x40]:u8{=0x20,0x41,0x42,0}, 0x0083615a:ptr[0x40]:u8{=0x20,0x41,0x42,0}}")
