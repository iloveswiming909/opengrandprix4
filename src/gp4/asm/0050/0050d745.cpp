#include <gp4/gp4.h>

// Dry racing line for the mid tyre-mark row (hand-written routine, pushal/popal
// wrapper, called from 0x0050e321). Picks the brush entry from word
// 0x009e1b20[0x43e] (or [0x440] when word [ebx+0xcc] is negative); 0xffff
// means nothing to draw. The words at ebx+0x176 and ebx+0x16, scaled by the
// dword 0x0073d198 into 47.17 fixed point, give two columns with the integer
// part clamped to [-0x60, 0xde]; a quarter of their 64-bit difference is the
// per-row column step stored at 0x0073d238/0x0073d23c. Four rows of the
// buffer at edi (rows of 0x100 bytes, walked upwards), 48 pixels each, get
// their bytes adjusted by the colour/level shades read through the entry's
// 256-byte table. popal restores every register.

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

static void draw_row(uint8_t* px, const uint8_t* tex, const uint8_t* shades, uint8_t colour,
                     uint8_t level, uint8_t min_level) {
    for (int k = 0; k < 0x30; ++k) {
        uint8_t c = (uint8_t)(0x10 - shades[tex[0]]);
        c = (uint8_t)(c - colour);
        if ((int8_t)c < 0) c = 0;
        uint8_t v = (uint8_t)(*px - c);
        uint8_t c2 = (uint8_t)(0x10 - shades[tex[0x80]]);
        c2 = (uint8_t)(c2 - level);
        if ((int8_t)c2 < 0) c2 = 0;
        uint8_t sub = (uint8_t)(c2 << 5);
        int borrow = (v < sub);
        v = (uint8_t)(v - sub);
        if (borrow || v < min_level) v = (uint8_t)((v & 0x1f) | min_level);
        *px = v;
        tex += 2;
        ++px;
    }
}

// FUNCTION: GP4 0x0050d745
void __cdecl TyreMarks_MidRow_DrawDryRacingLine_EBX_EDI(gp4::Regs* r) {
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
    GP4_GLOBAL(uint8_t, 0x00948b5c) =
        (uint8_t)(6 - (GP4_FIELD(uint8_t, rec, 0x6b) & 0x7f));

    int32_t a, b;
    const uint64_t p = scaled((uint32_t)(int32_t)GP4_FIELD(int16_t, rec, 0x176), 0x140000u, &a);
    const uint64_t q = scaled((uint32_t)(int32_t)GP4_FIELD(int16_t, rec, 0x16), 0x140000u, &b);
    const uint64_t d = (uint64_t)((int64_t)(p - q) >> 2);
    GP4_GLOBAL(uint32_t, 0x0073d238) = (uint32_t)d;
    GP4_GLOBAL(uint32_t, 0x0073d23c) = (uint32_t)(d >> 32);

    const uint8_t colour = GP4_GLOBAL(uint8_t, 0x00948b5c);
    const uint8_t level = GP4_GLOBAL(uint8_t, 0x00948b5d);
    const uint8_t min_level = GP4_GLOBAL(uint8_t, 0x00948b5e);
    const uint8_t* tex = data + 0x10;
    uint64_t pos = q;
    for (int row = 0; row < 4; ++row) {
        uint8_t* rowbase = dst + 0x300 - 0x100 * row;
        int32_t col = (int32_t)(uint32_t)(pos >> 32);
        uint8_t* px = rowbase + col;
        draw_row(px, tex, shades, colour, level, min_level);
        tex += 0x800;
        pos += d;
    }
}
GP4_IMPL(0x0050d745, TyreMarks_MidRow_DrawDryRacingLine_EBX_EDI, "regs(ebx:ptr[0x1d0]:bytes, edi:ptr[0x560]+0x70:bytes) -> (); gfields={0x009e239c:u16{=0,4,0xffff}, 0x009e23a0:u16{=0,4,0xffff}, 0x006975ec*5/4:ptr[0x10100]:bytes, 0x0073d198:i32[-300..300], 0x00948b5d:u8[0..31], 0x00948b5e:u8[0..31]}")
