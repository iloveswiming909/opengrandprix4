#include <gp4/gp4.h>
#include <gp4/flags.h>

// Per frame in the axis chooser: polls the axes, updates the seen min/max, copies the current device's
// six pairs into the bar items, and if a joystick button is down selects the menu entry whose key code
// matches it (unless that entry has flag 0x20). All registers are preserved; the flags are those of
// the last flag writer on each path.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005349aa
void __cdecl ControlsMenu_AxisChooser_PerFrameUpdate(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.edx = GP4_GLOBAL(uint32_t, 0x007a93c8);
    gp4::call_regs(0x00534896, c);
    c.edx = GP4_GLOBAL(uint32_t, 0x007a93c8);
    gp4::call_regs(0x00534169, c);

    uint32_t item = 0x008522a9;
    int i = 25;
    do {
        item = GP4_FIELD(uint32_t, item, 0);
    } while (--i != 0);
    const uint32_t* pair;
    if (GP4_GLOBAL(uint32_t, 0x0082816c) == 0) {
        pair = GP4_ARRAY(const uint32_t, 0x00828174);
    } else {
        pair = GP4_ARRAY(const uint32_t, 0x008281a4);
        c.edx >>= 6;
    }
    i = 6;
    do {
        const uint32_t low = pair[0];
        GP4_FIELD(uint32_t, item, 0x22) = low;
        GP4_FIELD(uint32_t, item, 0x2a) = low;
        const uint32_t high = pair[1];
        GP4_FIELD(uint32_t, item, 0x26) = high;
        GP4_FIELD(uint32_t, item, 0x2e) = high;
        item = GP4_FIELD(uint32_t, item, 0);
        pair += 2;
    } while (--i != 0);
    c.edi = reinterpret_cast<uint32_t>(pair);
    c.ecx = 0;
    c.eax = 0x3f000000;
    c.esi = 0x008522a9;
    gp4::call_regs(0x0053e612, c);

    uint32_t buttons = GP4_GLOBAL(uint32_t, 0x007a979c);
    c.ebx = 0x00828237;
    if (GP4_GLOBAL(uint32_t, 0x0082816c) == 1) {
        buttons >>= 16;
        c.ebx = 0x0082824d;
    }
    buttons &= 0xffff;
    uint32_t arith = gp4::flags::logic32(0);
    if (buttons != 0) {
        uint32_t bit = 0;
        while (((buttons >> bit) & 1) == 0) {
            ++bit;
        }
        const uint32_t key = GP4_FIELD(uint8_t, c.ebx, bit);
        item = 0x008522a9;
        i = 3;
        do {
            item = GP4_FIELD(uint32_t, item, 0);
        } while (--i != 0);
        uint32_t left = 0x16;
        while (left > 0 && GP4_FIELD(uint32_t, item, 0x26) != key) {
            item = GP4_FIELD(uint32_t, item, 0);
            --left;
        }
        if (left != 0) {
            const uint32_t blocked = GP4_FIELD(uint8_t, item, 0x1f) & 0x20;
            arith = gp4::flags::logic8(blocked);
            if (blocked == 0) {
                GP4_GLOBAL(uint8_t, 0x00828234) = static_cast<uint8_t>(key);
                gp4::stdcall_<0x00503630, void>(key & 0xff);
                c.eax = key;
                c.ecx = left;
                c.esi = item;
                gp4::call_regs(0x0053cb41, c);
                c.eax = 0x01fffffc;
                c.esi = 0x008522a9;
                gp4::call_regs(0x0053e612, c);
                arith = c.eflags;
            }
        }
    }
    GP4_GLOBAL(uint8_t, 0x0082fd5f) = 0xff;
    r->eflags = gp4::flags::merge(r->eflags, arith);
}
GP4_IMPL(0x005349aa, ControlsMenu_AxisChooser_PerFrameUpdate, "regs() -> (eax, ecx, edx, cf, pf, af, zf, sf, of); globals=layout=keys_0052bf0f; gfields={0x00828237*44:u8[0..3], 0x0082fd34:ptr[8]:{0:u32{=0}}, 0x0085238f:u32[0..3],0x00852388:u8{=0,0x40,0x20},0x00ae6af8:u32{=0,1,2}, 0x00ae69a4:ptr[16]:com=IDirectInputDevice8A, 0x00ae69a8:ptr[16]:com=IDirectInputDevice8A, 0x00ae6758*320:u8{=0,0,0x80}, 0x00828174*24/4:u32[0..0xffff],0x007a93c8:u32{=0xfff,0x3f}, 0x0082816c:u32{=0,1,2}, 0x007a979c:u32{=0,1,2,4,0x10,0x10000,0x20000,0x100000,0x8000,0x80000000}}")
