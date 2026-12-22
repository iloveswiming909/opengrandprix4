#include <gp4/gp4.h>

// eax packs two points (x0,y0,x1,y1 as bytes; x0/x1 unsigned, y0/y1 signed, scaled <<6 and <<3). Steps the segment
// by (dx,dy)/max(|dx|,|dy|)>>8 (min 1), stores |dx|, |dy| and dy/steps in 0x967998/0x96799c/0x9679a0, and when the
// start and end cell codes (hi bytes, masked 0x1fff) differ and the start column is 2..0xfe, remaps the bytes of
// the dword at table[cell - 2] through the two lookup tables 0x948658 / 0x948758. pushal/popal: registers kept.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050c30a
void __cdecl TyreMarks_DrawLineIntoSegRecord_EDI(gp4::Regs* r) {
    const uint32_t c = r->eax;
    const uint32_t record = r->edi;
    const uint32_t table = 0x0073d45cu + (uint32_t)(*(uint16_t*)(record + 0x7a)) * 64u;

    int32_t x0 = (int32_t)(c & 0xffu) << 6;
    int32_t y0 = (int32_t)(int8_t)(c >> 8) << 3;
    int32_t dx = (int32_t)((c >> 16) & 0xffu) * 64 - x0;
    int32_t dy = (int32_t)(int8_t)(c >> 24) * 8 - y0;

    int32_t adx = dx < 0 ? -dx : dx;
    GP4_GLOBAL(int32_t, 0x00967998) = adx;
    int32_t ady = dy < 0 ? -dy : dy;
    GP4_GLOBAL(int32_t, 0x0096799c) = ady;
    uint32_t steps = (uint32_t)(adx < ady ? ady : adx) >> 8;
    if ((int32_t)steps < 1) steps = 1;

    int32_t rem;
    int32_t stepX = gp4::idiv64(dx, (int32_t)steps, &rem);
    int32_t stepY = gp4::idiv64(dy, (int32_t)steps, &rem);
    GP4_GLOBAL(int32_t, 0x009679a0) = stepY;

    uint32_t cell0 = ((((uint32_t)x0 >> 8) & 0xffu) | ((((uint32_t)y0 >> 8) & 0xffu) << 8)) & 0x1fffu;
    uint32_t x1 = (uint32_t)(x0 + stepX);
    uint32_t y1 = (uint32_t)(y0 + stepY);
    uint32_t cell1 = (((x1 >> 8) & 0xffu) | (((y1 >> 8) & 0xffu) << 8)) & 0x1fffu;

    if (cell0 != cell1 && (cell0 & 0xffu) >= 2 && (cell0 & 0xffu) <= 0xfe) {
        uint8_t* p = reinterpret_cast<uint8_t*>(cell0 + table - 2);
        const uint8_t b0 = p[0], b1 = p[1], b2 = p[2];
        p[0] = GP4_ARRAY(uint8_t, 0x00948658)[b0];
        p[1] = GP4_ARRAY(uint8_t, 0x00948758)[b1];
        p[2] = GP4_ARRAY(uint8_t, 0x00948658)[b2];
    }
}
GP4_IMPL(0x0050c30a, TyreMarks_DrawLineIntoSegRecord_EDI, "regs(eax:u32, edi:ptr[0x82]:{0x7a:u16[0..3]}) -> (eax, edx); globals=fuzz:i32; gfields={0x0073d45c*2112/4:u32, 0x00948658*128/4:u32}")
