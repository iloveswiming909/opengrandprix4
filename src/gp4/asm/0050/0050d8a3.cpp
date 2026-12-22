#include <gp4/gp4.h>

// Hand-written routine (pushal/popal wrapper, called from 0x0050e321 when byte 0x0073d241 is 0).
// Sibling of 0x0050d530 at double resolution: picks the table entry index from word
// 0x009e1b20[0x43e] (or [0x440] when word [ebx+0xcc] is negative); 0xffff means nothing to do.
// Two scaled positions are computed from the words at ebx+0x1c0/0x60 (+0x50 when bit 0x200 of
// ebx+0x1a8/0x48 is set), multiplied by the dword 0x0073d198 into 47.17 fixed point, the integer
// part clamped to [-0x60, 0xde]. A quarter of their 64-bit difference is the per-row step stored
// at 0x0073d238/0x0073d23c. Four rows of the buffer at edi (rows 0x300, 0x200, 0x100, 0x000),
// two bytes each, starting at the column of the second position and stepping by that slope, get
// their low 5 bits darkened by a shade read through the entry's 256-byte table. Then the same for
// the words at ebx+0x1c2/0x62 (bit 0x100), source columns offset by 0x7d. popal restores every
// register.

static uint64_t scaled(uint32_t value, uint32_t bias, int32_t* clamped) {
    const int64_t prod = (int64_t)(int32_t)value * (int64_t)GP4_GLOBAL(int32_t, 0x0073d198);
    const uint64_t sum = (uint64_t)prod + bias;
    int32_t hi = (int32_t)(uint32_t)(sum >> 15);
    const uint32_t lo = (uint32_t)sum << 17;
    if (hi < -0x60) hi = -0x60;
    if (hi > 0xde) hi = 0xde;
    *clamped = hi;
    return ((uint64_t)(uint32_t)hi << 32) | lo;
}

static void shade_rows(uint8_t* dst, const uint8_t* src, const uint8_t* shades, uint64_t pos,
                       uint64_t step) {
    uint8_t* row = dst + 0x400;
    for (int r = 0; r < 4; ++r) {
        row -= 0x100;
        const int32_t col = (int32_t)(uint32_t)(pos >> 32);
        uint8_t* px = row + col;
        const uint8_t* s = src;
        for (int k = 0; k < 2; ++k) {
            const uint8_t amount = (uint8_t)(0x10 - shades[*s]);
            const uint8_t old = *px;
            uint8_t low = (uint8_t)((old & 0x1f) - amount);
            if ((int8_t)low < 0) low = 0;
            *px = (uint8_t)(low | (old & 0xe0));
            s += 2;
            ++px;
        }
        src += 0x800;
        pos += step;
    }
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050d8a3
void __cdecl TyreMarks_MidRow_ShadeTrackEdges_EBX_EDI(gp4::Regs* r) {
    uint8_t* rec = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->ebx));
    uint8_t* dst = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->edi));
    const uint16_t* slots = GP4_ARRAY(uint16_t, 0x009e1b20);
    const uint32_t entry = (GP4_FIELD(int16_t, rec, 0xcc) < 0) ? slots[0x440] : slots[0x43e];
    if (entry == 0xffffu)
        return;
    uint8_t* tables = GP4_ARRAY(uint8_t, 0x006975ec);
    const uint8_t* data = reinterpret_cast<const uint8_t*>(
        static_cast<uintptr_t>(GP4_FIELD(uint32_t, tables, entry))) + 0x10000;
    const uint8_t* shades = reinterpret_cast<const uint8_t*>(
        static_cast<uintptr_t>(GP4_FIELD(uint32_t, tables, entry + 0xc))) + 0x300;
    int32_t a, b;

    uint32_t v = GP4_FIELD(uint16_t, rec, 0x1c0);
    if (GP4_FIELD(uint16_t, rec, 0x1a8) & 0x200) v += 0x50;
    uint64_t p = scaled(0u - v, 0x202000u, &a);
    v = GP4_FIELD(uint16_t, rec, 0x60);
    if (GP4_FIELD(uint16_t, rec, 0x48) & 0x200) v += 0x50;
    uint64_t q = scaled(0u - v, 0x200000u, &b);
    uint64_t d = (uint64_t)((int64_t)(p - q) >> 2);
    GP4_GLOBAL(uint32_t, 0x0073d238) = (uint32_t)d;
    GP4_GLOBAL(uint32_t, 0x0073d23c) = (uint32_t)(d >> 32);
    shade_rows(dst, data, shades, q, d);

    v = GP4_FIELD(uint16_t, rec, 0x1c2);
    if (GP4_FIELD(uint16_t, rec, 0x1a8) & 0x100) v += 0x50;
    p = scaled(v, 0x1f8000u, &a);
    v = GP4_FIELD(uint16_t, rec, 0x62);
    if (GP4_FIELD(uint16_t, rec, 0x48) & 0x100) v += 0x50;
    q = scaled(v, 0x1f8000u, &b);
    d = (uint64_t)((int64_t)(p - q) >> 2);
    GP4_GLOBAL(uint32_t, 0x0073d238) = (uint32_t)d;
    GP4_GLOBAL(uint32_t, 0x0073d23c) = (uint32_t)(d >> 32);
    shade_rows(dst, data + 0x7d, shades, q, d);
}
GP4_IMPL(0x0050d8a3, TyreMarks_MidRow_ShadeTrackEdges_EBX_EDI, "regs(ebx:ptr[0x1d0]:bytes, edi:ptr[0x560]+0x70:bytes) -> (); gfields={0x009e239c:u16{=0,4,0xffff}, 0x009e23a0:u16{=0,4,0xffff}, 0x006975ec*5/4:ptr[0x11900]:bytes, 0x0073d198:i32[-300..300]}")
