#include <gp4/gp4.h>
#include <gp4/flags.h>

#define trackIndex GP4_GLOBAL(uint32_t, 0x007ad894)
#define g_bCarSetupTrk_SetupType GP4_GLOBAL(uint8_t, 0x0081d1d4)

// Draws the car setup screen's info text for the item record in esi (words +4, +6, +8, +0xa = x0, y, x1, y1):
// "setup is for <type>" and, 0x1a lines lower, "Racing at - <circuit> - <country>". pushal/popal wrapper:
// only the flags of the last draw escape.
// Name: provisional, behaviour-only.
// FUNCTION: GP4 0x00528cf2
void __cdecl FUN_00528cf2(gp4::Regs* r) {
    const uint32_t item = r->esi;
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    c.eax = 4u;
    gp4::call_regs(0x0054cb71, c);
    c.eax = 0x7fffu;
    gp4::call_regs(0x0054cc96, c);
    c.eax = (c.eax & 0xffffff00u) | 1u;
    gp4::call_regs(0x0054cb4a, c);

    c.ebx = GP4_FIELD(uint16_t, item, 4);
    c.eax = GP4_FIELD(uint16_t, item, 6);
    c.ebp = GP4_FIELD(uint16_t, item, 8);
    c.ecx = GP4_FIELD(uint16_t, item, 0xa);
    gp4::call_regs(0x00531b3d, c);
    gp4::call_regs(0x00549db9, c);
    c.ebx = (c.ebx + c.ebp) >> 1;

    gp4::Regs saved = c;
    c.esi = 0xb32u;
    c.edi = 0x00823200u;
    gp4::call_regs(0x0054d798, c);
    c.esi = g_bCarSetupTrk_SetupType + 0x1adu;
    gp4::call_regs(0x0054d798, c);
    saved.eflags = c.eflags;
    c = saved;

    c.eax += 7u;
    gp4::call_regs(0x0054cbd1, c);
    c.esi = 0x00823200u;
    gp4::call_regs(0x0054d707, c);
    gp4::call_regs(0x0054d211, c);
    saved.eflags = c.eflags;
    c = saved;

    c.esi = 0xb33u;
    c.edi = 0x00823200u;
    gp4::call_regs(0x0054d798, c);
    c.eax += 0x1au;
    gp4::call_regs(0x0054cbd1, c);
    c.esi = trackIndex + 0xa7cu;
    gp4::call_regs(0x0054d1ad, c);
    gp4::call_regs(0x0054d7c0, c);
    c.esi = 0xb3u;
    gp4::call_regs(0x0054d798, c);
    c.esi = trackIndex + 0xac0u;
    gp4::call_regs(0x0054d1ad, c);
    gp4::call_regs(0x0054d7c0, c);

    saved = c;
    gp4::call_regs(0x004fd620, c);
    saved.eflags = c.eflags;
    c = saved;

    c.esi = 0x00823200u;
    gp4::call_regs(0x0054d707, c);
    gp4::call_regs(0x0054d211, c);
    c.eax &= 0xffffff00u;
    gp4::call_regs(0x0054cb4a, c);

    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x00528cf2, FUN_00528cf2, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, ebp:u32, esi:ptr[0x20]:{4:u16[0..300], 6:u16[0..300], 8:u16[0..300], 0xa:u16[0..300]}, edi:u32) -> (cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=list_00549db9+script_0054d798+script_all_00835846+textout_0054d211; gfields={0x007ad894:u32[0..16], 0x0081d1d4:u8{=0,1,2,3}, 0x007c2f28:i32, 0x00b2dd0c:nptr[0x100]:bytes, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=1,1,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}}")
