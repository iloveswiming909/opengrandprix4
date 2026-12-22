#include <gp4/gp4.h>

#define currentView GP4_GLOBAL(int32_t, 0x00645950)

// Twin of 0x0050c30a with the block chosen by the record in edi: the tile code is the word at +0x8a (view 1) or
// +0x13e, mapped through 0x0050bfe4 to a texture-cache block. eax packs two points (x0,y0,x1,y1 as bytes; x0/x1
// unsigned, y0/y1 signed, scaled <<6 and <<3). Steps the segment by (dx,dy)/max(|dx|,|dy|)>>8 (min 1), stores |dx|,
// |dy| and dy/steps in 0x967998/0x96799c/0x9679a0, and when the start and end cell codes differ and the start column
// is 2..0xfe, remaps the bytes of the dword at block[cell - 2] through the lookup tables 0x948658 / 0x948758.
// pushal/popal: registers kept.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050c3ea
void __cdecl TyreMarks_DrawLineIntoFarRow_EDI(gp4::Regs* r) {
    const uint32_t c = r->eax;
    const uint32_t record = r->edi;
    gp4::Regs t = *r;
    t.eax = (currentView == 1) ? *reinterpret_cast<const uint16_t*>(record + 0x8a)
                               : *reinterpret_cast<const uint16_t*>(record + 0x13e);
    gp4::call_regs(0x0050bfe4, t);
    const uint32_t table = t.eax;

    int32_t x0 = static_cast<int32_t>(c & 0xffu) << 6;
    int32_t y0 = static_cast<int32_t>(static_cast<int8_t>(c >> 8)) << 3;
    int32_t dx = static_cast<int32_t>((c >> 16) & 0xffu) * 64 - x0;
    int32_t dy = static_cast<int32_t>(static_cast<int8_t>(c >> 24)) * 8 - y0;

    int32_t adx = dx < 0 ? -dx : dx;
    GP4_GLOBAL(int32_t, 0x00967998) = adx;
    int32_t ady = dy < 0 ? -dy : dy;
    GP4_GLOBAL(int32_t, 0x0096799c) = ady;
    uint32_t steps = static_cast<uint32_t>(adx < ady ? ady : adx) >> 8;
    if (static_cast<int32_t>(steps) < 1) steps = 1;

    int32_t rem;
    int32_t stepX = gp4::idiv64(dx, static_cast<int32_t>(steps), &rem);
    int32_t stepY = gp4::idiv64(dy, static_cast<int32_t>(steps), &rem);
    GP4_GLOBAL(int32_t, 0x009679a0) = stepY;

    uint32_t cell0 = ((((uint32_t)x0 >> 8) & 0xffu) | ((((uint32_t)y0 >> 8) & 0xffu) << 8)) & 0x1fffu;
    uint32_t x1 = static_cast<uint32_t>(x0 + stepX);
    uint32_t y1 = static_cast<uint32_t>(y0 + stepY);
    uint32_t cell1 = (((x1 >> 8) & 0xffu) | (((y1 >> 8) & 0xffu) << 8)) & 0x1fffu;

    if (cell0 != cell1 && (cell0 & 0xffu) >= 2 && (cell0 & 0xffu) <= 0xfe) {
        uint8_t* p = reinterpret_cast<uint8_t*>(cell0 + table - 2);
        const uint8_t b0 = p[0], b1 = p[1], b2 = p[2];
        p[0] = GP4_ARRAY(uint8_t, 0x00948658)[b0];
        p[1] = GP4_ARRAY(uint8_t, 0x00948758)[b1];
        p[2] = GP4_ARRAY(uint8_t, 0x00948658)[b2];
    }
}
GP4_IMPL(0x0050c3ea, TyreMarks_DrawLineIntoFarRow_EDI, "regs(eax:u32, edi:ptr[0x150]:{0x8a:u16[0..0x1ff], 0x13e:u16[0..0x1ff]}) -> (eax); globals=fuzz:i32; gfields={0x00645950:u32{=0,1}, 0x0073d250:ptr[0x24000]:bytes, 0x00948658*128/4:u32}")
