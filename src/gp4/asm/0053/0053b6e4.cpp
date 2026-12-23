#include <gp4/gp4.h>
#include <gp4/flags.h>

// "You were online for: H hours M minutes S seconds" (after gp4-decomp's note, deoka31). pushal/popal wrapper:
// queues the background copy rect from the item record in esi, subtracts the link start time from the local
// time, builds the sentence in the number text buffer (zero hours/minutes left out, singular ids for 1) and
// prints it. Only the flags of the last callee survive.
// FUNCTION: GP4 0x0053b6e4
void __cdecl MenuDraw_OnlineDurationText(gp4::Regs* r) {
    const uint8_t* item = reinterpret_cast<const uint8_t*>(r->esi);

    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    c.ebx = *reinterpret_cast<const uint16_t*>(item + 4);
    c.eax = *reinterpret_cast<const uint16_t*>(item + 6);
    c.ebp = *reinterpret_cast<const uint16_t*>(item + 8);
    c.ecx = *reinterpret_cast<const uint16_t*>(item + 0xa);
    gp4::call_regs(0x00549db9, c);
    gp4::call_regs(0x0054a1d7, c);
    gp4::call_regs(0x0054cbd1, c);
    gp4::call_regs(0x0052accd, c);
    c.eax = (c.eax & 0xffff0000u) | GP4_GLOBAL(uint16_t, 0x0081d364);
    c.ebx = (c.ebx & 0xffff0000u) | GP4_GLOBAL(uint16_t, 0x0081d366);
    gp4::call_regs(0x0052b09d, c);

    c.edi = 0x00823100u;
    const uint32_t seconds = c.edx;
    const uint32_t hoursMinutes = c.ecx;
    c.esi = 0x31cu;
    gp4::call_regs(0x0054d798, c);

    c.ecx = hoursMinutes;
    c.eax = (c.ecx >> 8) & 0xffu;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.eax));
    if (c.eax != 0) {
        c.ebx &= ~0xff00u;
        gp4::call_regs(0x0054dad5, c);
        gp4::call_regs(0x0054da9d, c);
        c.esi = 0x3au;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 1u));
        if (c.eax == 1u) c.esi = 0x40u;
        gp4::call_regs(0x0054d798, c);
        gp4::call_regs(0x0054da9d, c);
    }

    c.eax = c.ecx & 0xffu;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.eax));
    if (c.eax != 0) {
        c.ebx &= ~0xff00u;
        gp4::call_regs(0x0054dad5, c);
        gp4::call_regs(0x0054da9d, c);
        c.esi = 0x3bu;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 1u));
        if (c.eax == 1u) c.esi = 0x41u;
        gp4::call_regs(0x0054d798, c);
        gp4::call_regs(0x0054da9d, c);
    }

    c.esi = 0x31du;
    gp4::call_regs(0x0054d798, c);

    c.edx = seconds;
    c.eax = (c.edx >> 8) & 0xffu;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.eax));
    c.ebx &= ~0xff00u;
    gp4::call_regs(0x0054dad5, c);
    gp4::call_regs(0x0054da9d, c);
    c.esi = 0x3cu;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(static_cast<uint8_t>(c.eax), 1u));
    if (static_cast<uint8_t>(c.eax) == 1u) c.esi = 0x42u;
    gp4::call_regs(0x0054d798, c);
    c.esi = 0x31eu;
    gp4::call_regs(0x0054d798, c);
    c.esi = 0x00823100u;
    gp4::call_regs(0x0054d211, c);

    r->eflags = c.eflags;
}
GP4_IMPL(0x0053b6e4, MenuDraw_OnlineDurationText, "regs(edx:u32, edi:u32, esi:ptr[0x10]:bytes) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=script_all_00835846+list_00549db9+pool_00549db9+textout_0054d211; gfields={0x0081d364:u16{=0,1,0x0100,0x0101,0x1700,0x0010,0x3b3b}, 0x0081d366:u16{=0,1,0x0100,0x0101,0x0a00}}")
