#include <gp4/gp4.h>
#include <gp4/flags.h>

// Menu item draw wrapper (`pushal ... popal`, so every register comes back and only the flags of
// the last callee remain). esi = a menu item record. Calls 0x0054cb71 (eax = 0), sets the colour
// 0x7fff (0x5298 when bit 5 of the item byte +0x1f is set), draws the slider bar 0x0053a805, then,
// unless bit 4 of that byte is set, formats the item's variable with 2 decimals into the menu
// number buffer, appends the item's unit text and prints it at the cursor. Finally the colour is
// reset to 0x7fff and 0x0054cb71 runs with eax = 1.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053a72d
void __cdecl MenuDraw_SliderWithNumber_2Dec(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;

    c.eax = 0u;
    gp4::call_regs(0x0054cb71, c);

    const uint32_t item = c.esi;
    c.eax = 0x7fffu;
    const uint32_t colourBit = GP4_FIELD(uint8_t, item, 0x1f) & 0x20u;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic8(colourBit));
    if (colourBit != 0u) {
        c.eax = 0x5298u;
    }
    gp4::call_regs(0x0054cc96, c);
    gp4::call_regs(0x0053a805, c);

    const uint32_t hidden = GP4_FIELD(uint8_t, c.esi, 0x1f) & 0x10u;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic8(hidden));
    if (hidden == 0u) {
        const uint32_t word4 = GP4_FIELD(uint16_t, c.esi, 4);
        const uint32_t word8 = GP4_FIELD(uint16_t, c.esi, 8);
        const uint32_t half = (word4 + word8) >> 1;
        c.ebp = word8;
        // shr ebx, 1: CF = the bit shifted out, OF = the old sign bit (always clear here)
        uint32_t shr = gp4::flags::logic32(half);
        if (((word4 + word8) & 1u) != 0u) shr |= gp4::CF;
        c.eflags = gp4::flags::merge(c.eflags, shr);
        c.ebx = GP4_FIELD(uint32_t, c.esi, 0xe);
        gp4::call_regs(0x00539944, c);

        c.edi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(GP4_ARRAY(char, 0x00823100)));
        c.ebx = (c.ebx & 0xffff0000u) | 0x4016u;
        c.ecx = (c.ecx & 0xffffff00u) | 3u;
        c.edx = 2u;
        gp4::call_regs(0x0054db64, c);

        c.esi = GP4_FIELD(uint32_t, c.esi, 0x12);
        gp4::call_regs(0x0054d798, c);
        c.ebx = half;
        c.esi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(GP4_ARRAY(char, 0x00823100)));
        gp4::call_regs(0x0054d707, c);
        gp4::call_regs(0x0054d211, c);
    }
    c.eax = 0x7fffu;
    gp4::call_regs(0x0054cc96, c);
    c.eax = 1u;
    gp4::call_regs(0x0054cb71, c);

    // popal: registers back, flags from the last callee
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x0053a72d, MenuDraw_SliderWithNumber_2Dec, "regs(ebx:u32, ecx:u32, edx:u32, esi:u32{=0x843040,0x843066,0x84308c,0x8430b2,0x8430d8,0x8430fe,0x843128,0x843152,0x84317c,0x8431a6,0x8431d0,0x8431fa,0x843224}) -> (cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=menu_0084300a+list_00549db9+script_0054d798; gfields={0x00843052:u32{=0,1,2,3}, 0x00843078:u32{=0,1,2,3}, 0x0084309e:u32{=0,1,2,3}, 0x008430c4:u32{=0,1,2,3}, 0x008430ea:u32{=0,1,2,3}, 0x00843110:u32{=0,1,2,3}, 0x0084313a:u32{=0,1,2,3}, 0x00843164:u32{=0,1,2,3}, 0x0084318e:u32{=0,1,2,3}, 0x008431b8:u32{=0,1,2,3}, 0x008431e2:u32{=0,1,2,3}, 0x0084320c:u32{=0,1,2,3}, 0x00843236:u32{=0,1,2,3}}")
