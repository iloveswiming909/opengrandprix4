#include <gp4/gp4.h>
#include <gp4/flags.h>

// Draws the X axis labels of the datalog graph: the distance followed by text 0x16 at each grid step
// (after gp4-decomp's note, deoka31). esi: rectangle of four words at +4.
// FUNCTION: GP4 0x00542b72
void __cdecl DatalogGraph_DrawXAxisLabels_ItemDraw(gp4::Regs* r) {
    const uint16_t* rect = reinterpret_cast<const uint16_t*>(r->esi);
    gp4::Regs c = *r;
    c.ebx = rect[2];
    c.eax = rect[3];
    c.ebp = rect[4];
    c.ecx = rect[5];
    gp4::call_regs(0x00549db9, c);
    gp4::call_regs(0x00531b3d, c);
    gp4::call_regs(0x0054cd42, c);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(c.eax, 2));
    c.eax += 2;
    gp4::call_regs(0x0054cbd1, c);
    c.eax = 0;
    gp4::call_regs(0x0054cb71, c);
    c.eax = (c.eax & 0xffffff00u) | 1;
    gp4::call_regs(0x0054cb4a, c);
    gp4::call_regs(0x00542c43, c);

    uint32_t tick = 0;
    for (;;) {
        c.ecx = tick;
        const uint32_t offset = tick - GP4_GLOBAL(uint32_t, 0x008310c0);
        c.eax = offset;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(offset, GP4_GLOBAL(uint32_t, 0x008310c8)));
        if ((int32_t)offset > GP4_GLOBAL(int32_t, 0x008310c8)) {
            break;
        }
        const uint32_t step = c.ebx;
        const int32_t scaled = (int32_t)(offset * 0x278u);
        const int64_t product = (int64_t)scaled * (int64_t)GP4_GLOBAL(int32_t, 0x0083137b);
        const int32_t range = GP4_GLOBAL(int32_t, 0x008310c4);
        int32_t pos;
        if (range != 0) {
            int32_t rem;
            pos = gp4::idiv64(product, range, &rem);
            c.edx = (uint32_t)rem;
        } else {
            pos = 0;
            c.edx = (uint32_t)(product >> 32);
        }
        pos = (pos >> 0xe) + 0x64;
        c.eax = (uint32_t)pos;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32((uint32_t)pos, 0x28));
        if (pos >= 0x28) {
            c.ebx = (uint32_t)pos;
            gp4::call_regs(0x0054cbca, c);
            const uint32_t x = c.ebx;
            c.eax = c.ecx;
            c.edi = 0x00823100u;
            c.ebx &= 0xffff00ffu;
            gp4::call_regs(0x0054dad5, c);
            c.esi = 0x16;
            gp4::call_regs(0x0054d798, c);
            c.esi = 0x00823100u;
            c.ebx = x;
            gp4::call_regs(0x0054d211, c);
        }
        c.ebx = step;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(tick, step));
        tick += step;
        c.ecx = tick;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(tick, GP4_GLOBAL(uint32_t, 0x008310c4)));
        if (tick > GP4_GLOBAL(uint32_t, 0x008310c4)) {
            break;
        }
    }
    gp4::call_regs(0x0054cd61, c);
    c.eax = 1;
    gp4::call_regs(0x0054cb71, c);
    c.eax &= 0xffffff00u;
    gp4::call_regs(0x0054cb4a, c);
    r->eflags = c.eflags;
}
GP4_IMPL(0x00542b72, DatalogGraph_DrawXAxisLabels_ItemDraw, "regs(esi:ptr[0x40]:{4:u16[0..640],6:u16[0..480],8:u16[0..640],0xa:u16[0..480]}) -> (eax, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=list_00549db9+script_0054d798+bounds_00542c43; gfields={0x008310c0:i32[-200..200], 0x008310c8:i32[-16..300], 0x0083589e:ptr[0x40]:u8{0,0,0x20,0x41,0x42}}")
