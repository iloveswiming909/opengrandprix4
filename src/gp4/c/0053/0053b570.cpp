#include <gp4/gp4.h>
#include <gp4/flags.h>

#define trackIndex GP4_GLOBAL(uint32_t, 0x007ad894)

// Draws "<track name> (<eax> Laps)", centred on the menu item esi (text ids 0xa7c + track, 0xc1 "(",
// 0xc4 "Laps", 0xc2 ")"). pushal/popal restore every register; the flags are those the last callee leaves
// (after gp4-decomp's note, deoka31).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053b570
void __cdecl MenuDraw_PrintTrackNameAndLaps_EAX(gp4::Regs* r) {
    const uint32_t record = r->esi;
    const uint32_t laps = r->eax;

    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    c.eax = (laps & ~0xffu) | 1u;
    gp4::call_regs(0x0054cb4a, c);
    c.edi = 0x00823100u;
    gp4::call_regs(0x0054dc18, c);
    const uint32_t nameId = trackIndex + 0xa7cu;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(trackIndex, 0xa7cu));
    c.esi = nameId;
    gp4::call_regs(0x0054d798, c);
    gp4::call_regs(0x0054da9d, c);
    c.esi = 0xc1u;
    gp4::call_regs(0x0054d798, c);
    c.eax = laps;
    c.ebx &= ~0xff00u;
    gp4::call_regs(0x0054dad5, c);
    gp4::call_regs(0x0054da9d, c);
    c.esi = 0xc4u;
    gp4::call_regs(0x0054d798, c);
    c.esi = 0xc2u;
    gp4::call_regs(0x0054d798, c);
    gp4::call_regs(0x0054dc27, c);

    c.esi = record;
    c.ebx = GP4_FIELD(uint16_t, record, 4);
    c.eax = GP4_FIELD(uint16_t, record, 6);
    c.ebp = GP4_FIELD(uint16_t, record, 8);
    c.ecx = GP4_FIELD(uint16_t, record, 0xa);
    gp4::call_regs(0x0054d70a, c);
    c.ebx = (c.ebx + c.ebp) >> 1;
    c.esi = 0x00823100u;
    gp4::call_regs(0x0054d707, c);
    gp4::call_regs(0x0054d211, c);
    c.eax &= ~0xffu;
    gp4::call_regs(0x0054cb4a, c);

    r->eflags = c.eflags;
}
GP4_IMPL(0x0053b570, MenuDraw_PrintTrackNameAndLaps_EAX, "regs(eax:u32{0,1,58,99,0xffff}, ebx:u32, ecx:u32, edx:u32, esi:ptr[0x10]:bytes) -> (cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=textout_0054d211+trk_007ad894+cname_00838236+script_0053b570")
