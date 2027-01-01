#include <gp4/gp4.h>
#include <gp4/flags.h>

// Menu item handler for the events edx = 1 and edx = 5: event 1 clears bit 7 of the flag byte at
// esi + 0x1f and returns edx = 0 (flags of that `and`); event 5 runs the menu redraw 0x0053d600 with edx
// saved around it (push/pop), leaving the registers and flags it produces; any other event only leaves
// the flags of `cmp edx, 5`.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054e95c
void __cdecl IconBar_Handler3_SystemInfo(gp4::Regs* r) {
    const uint32_t event = r->edx;
    if (event == 1u) {
        const uint8_t cleared = static_cast<uint8_t>(GP4_FIELD(uint8_t, r->esi, 0x1f) & 0x7fu);
        GP4_FIELD(uint8_t, r->esi, 0x1f) = cleared;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic8(cleared));
        r->edx = 0u;
    } else if (event == 5u) {
        gp4::Regs c = *r;
        c.eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(event, 5u));
        gp4::call_regs(0x0053d600, c);
        c.edx = event;
        *r = c;
    } else {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(event, 5u));
    }
}
GP4_IMPL(0x0054e95c, IconBar_Handler3_SystemInfo, "regs(edx:u32{1,5,5,2,0,0xffffffff}, esi:ptr[0x40]:bytes) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32; model=0x53d600")
