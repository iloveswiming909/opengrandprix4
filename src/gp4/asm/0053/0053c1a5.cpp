#include <gp4/gp4.h>
#include <gp4/flags.h>

// Menu-item draw step (pushal wrapper): queues the item's rectangle (words +4, +6, +8, +0xa), then
// prints a time of day: the item's variable (pointer at +0xe) plus the minutes at +0x26 is split
// into hours and minutes, formatted "hh<sep>mm" into 0x00823100, followed by text 0x43 or 0x44
// (am/pm) and drawn. popal restores every register; the flags are those of the last callee.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053c1a5
void __cdecl MenuDraw_TimeOfDayFromVarMinutes(gp4::Regs* r) {
    const uint32_t item = r->esi;

    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.ebx = GP4_FIELD(uint16_t, item, 4);
    c.eax = GP4_FIELD(uint16_t, item, 6);
    c.ebp = GP4_FIELD(uint16_t, item, 8);
    c.ecx = GP4_FIELD(uint16_t, item, 0x0a);
    gp4::call_regs(0x00549db9, c);
    gp4::call_regs(0x00531b3d, c);
    gp4::call_regs(0x0054d70a, c);
    gp4::call_regs(0x0054cbca, c);
    c.ebx = GP4_FIELD(uint32_t, item, 0x0e);
    gp4::call_regs(0x00539944, c);

    const uint32_t total = c.eax + GP4_FIELD(uint32_t, item, 0x26);
    uint32_t hours = total / 60u;
    const uint32_t minutes = total % 60u;
    uint32_t text = 0x43u;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(hours, 12u));
    if (hours >= 12u) {
        text = 0x44u;
        if (hours != 12u) {
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(hours, 12u));
            hours -= 12u;
        }
    }

    c.eax = hours;
    c.edx = minutes;
    c.esi = text;
    c.edi = 0x00823100u;
    c.ebx = 0x4016u;
    c.ecx = (c.ecx & 0xffffff00u) | 2u;
    gp4::call_regs(0x0054dad5, c);
    const uint8_t separator = GP4_GLOBAL(uint8_t, 0x0082974c);
    *reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(c.edi)) = separator;
    c.edi += 1u;
    c.eax = minutes;
    c.ebx = (c.ebx & 0xffff0000u) | 0x4016u;
    c.ecx = (c.ecx & 0xffffff00u) | 2u;
    gp4::call_regs(0x0054dad5, c);
    gp4::call_regs(0x0054d798, c);
    c.esi = 0x00823100u;
    gp4::call_regs(0x0054d211, c);

    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x0053c1a5, MenuDraw_TimeOfDayFromVarMinutes, "regs(esi:ptr[0x40]:{*bytes, 0xe:ptr[8]:{0:u32{=0,1,59,60}}, 0x26:u32{=0,59,600,660,720,779,780,1439}}) -> (cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=list_00549db9+pool_00549db9+textout_0054d211+script_all_00835846")
