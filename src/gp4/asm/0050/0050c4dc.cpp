#include <gp4/gp4.h>
#include <gp4/flags.h>

#define currentView GP4_GLOBAL(int32_t, 0x00645950)

// Twin of 0x0050c3ea/0x0050c30a that walks the whole segment, not one stamp: the record in edi gives the
// middle-row slot word at +0x9c (view 1) or +0x138, mapped through 0x0050bf6f to a row inside the mid bank
// at [0x73d254]. eax packs two points (x0,y0,x1,y1 as bytes; x unsigned, y signed, scaled <<7 and <<5). It
// steps the DDA max(|dx|,|dy|)>>8 times (min 1), keeps |dx|, |dy|, dy/steps and the countdown in
// 0x967998/0x96799c/0x9679a0/0x9e7d60, and whenever the 13-bit cell code (column | row<<8) changes it stamps
// the previous cell's dword at bank[cell-2] - columns 2..0xfe only - remapping its four bytes through
// 0x948658 (step 1) and 0x948758 (step 2) in the order 1,2,2,1. The final cell is left unstamped.
// pushal/popal: registers kept.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050c4dc
void __cdecl TyreMarks_DrawLineIntoMidRow_EDI(gp4::Regs* r) {
    const uint32_t c = r->eax;
    const uint32_t record = r->edi;
    gp4::Regs t = *r;
    t.eax = (currentView == 1) ? *reinterpret_cast<const uint16_t*>(record + 0x9c)
                               : *reinterpret_cast<const uint16_t*>(record + 0x138);
    gp4::call_regs(0x0050bf6f, t);
    uint8_t* const bank = reinterpret_cast<uint8_t*>(t.eax);

    const int32_t x0 = static_cast<int32_t>(c & 0xffu) << 7;
    const int32_t y0 = static_cast<int32_t>(static_cast<int8_t>(c >> 8)) << 5;
    const int32_t dx = static_cast<int32_t>((c >> 16) & 0xffu) * 128 - x0;
    const int32_t dy = static_cast<int32_t>(static_cast<int8_t>(c >> 24)) * 32 - y0;

    const int32_t adx = dx < 0 ? -dx : dx;
    GP4_GLOBAL(int32_t, 0x00967998) = adx;
    const int32_t ady = dy < 0 ? -dy : dy;
    GP4_GLOBAL(int32_t, 0x0096799c) = ady;
    int32_t steps = static_cast<int32_t>(static_cast<uint32_t>(adx < ady ? ady : adx) >> 8);
    if (steps < 1) steps = 1;

    int32_t rem;
    const int32_t stepX = gp4::idiv64(dx, steps, &rem);
    const int32_t stepY = gp4::idiv64(dy, steps, &rem);
    GP4_GLOBAL(int32_t, 0x009679a0) = stepY;
    GP4_GLOBAL(int32_t, 0x009e7d60) = steps;

    uint32_t x = static_cast<uint32_t>(x0);
    uint32_t y = static_cast<uint32_t>(y0);
    uint32_t prev = (((x >> 8) & 0xffu) | (((y >> 8) & 0xffu) << 8)) & 0x1fffu;
    uint32_t cf = 0;
    do {
        x += static_cast<uint32_t>(stepX);
        y += static_cast<uint32_t>(stepY);
        const uint32_t cell = (((x >> 8) & 0xffu) | (((y >> 8) & 0xffu) << 8)) & 0x1fffu;
        if (cell != prev) {
            const uint32_t col = prev & 0xffu;
            if (col >= 2 && col <= 0xfe) {
                uint8_t* const p = bank + prev - 2;
                const uint8_t b0 = p[0], b1 = p[1], b2 = p[2], b3 = p[3];
                cf = b0 & 1u;
                p[0] = GP4_ARRAY(uint8_t, 0x00948658)[b0];
                p[1] = GP4_ARRAY(uint8_t, 0x00948758)[b1];
                p[2] = GP4_ARRAY(uint8_t, 0x00948758)[b2];
                p[3] = GP4_ARRAY(uint8_t, 0x00948658)[b3];
            } else {
                cf = (col < 2) ? 1u : 0u;
            }
            prev = cell;
        } else {
            cf = 0;
        }
    } while (--GP4_GLOBAL(int32_t, 0x009e7d60) != 0);

    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::dec32(1u, cf));
}
GP4_IMPL(0x0050c4dc, TyreMarks_DrawLineIntoMidRow_EDI, "regs(eax:u32, edi:ptr[0x140]:{0x9c:u16[0..0x1ff], 0x138:u16[0..0x1ff]}) -> (eax, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32; gfields={0x00645950:u32{=0,1}, 0x0073d254:ptr[0x24000]:bytes, 0x00948658*128/4:u32}")
