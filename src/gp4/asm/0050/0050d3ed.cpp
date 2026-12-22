#include <gp4/gp4.h>

// Dry racing line for one tyre-mark segment record (hand-written routine,
// pushal/popal wrapper, called from 0x0050e4c4; popal restores every register).
// Picks the brush entry from word 0x009e1b20[0x43e], or [0x440] when the turn
// word at ebx+0xcc is negative (the reference lap's turn direction); 0xffff
// means nothing to draw. The words at ebx+0x176 and ebx+0x16, scaled by the
// dword 0x0073d198 into 48.16 fixed point, give two columns with the integer
// part clamped to [-0x30, 0x6f]; their 64-bit difference is stored at
// 0x0073d238/0x0073d23c as the per-row column step. Then 24 pixels of the
// buffer at edi starting at the second column are darkened: one channel by
// 6-(ebx+0x6b & 0x7f), one level bits by 0x948b5d, with 0x948b5e as the
// minimum level, shades read through the brush's 256-byte table.
// (after gp4-decomp's note, deoka31)

static uint64_t scaled(uint32_t value, uint32_t bias, int32_t* clamped) {
    const int64_t prod = (int64_t)(int32_t)value * (int64_t)GP4_GLOBAL(int32_t, 0x0073d198);
    const uint64_t sum = (uint64_t)prod + bias;
    int32_t hi = (int32_t)(uint32_t)(sum >> 16);
    const uint32_t lo = (uint32_t)sum << 16;
    if (hi < -0x30) hi = -0x30;
    if (hi > 0x6f) hi = 0x6f;
    *clamped = hi;
    return ((uint64_t)(uint32_t)hi << 32) | lo;
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050d3ed
void __cdecl TyreMarks_SegRecord_DrawDryRacingLine_EBX_EDI(gp4::Regs* r) {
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

    int32_t first_hi;
    int32_t column;
    const uint64_t p = scaled((uint32_t)(int32_t)GP4_FIELD(int16_t, rec, 0x176), 0x140000u, &first_hi);
    const uint64_t q = scaled((uint32_t)(int32_t)GP4_FIELD(int16_t, rec, 0x16), 0x140000u, &column);
    const uint64_t d = p - q;
    GP4_GLOBAL(uint32_t, 0x0073d238) = (uint32_t)d;
    GP4_GLOBAL(uint32_t, 0x0073d23c) = (uint32_t)(d >> 32);
    (void)first_hi;

    const uint8_t colour = GP4_GLOBAL(uint8_t, 0x00948b5c);
    const uint8_t level = GP4_GLOBAL(uint8_t, 0x00948b5d);
    const uint8_t min_level = GP4_GLOBAL(uint8_t, 0x00948b5e);
    const uint8_t* texel = data + 0x10;
    uint8_t* pixel = dst;
    for (int row = 0; row < 0x18; ++row) {
        uint8_t amount = (uint8_t)(0x10 - shades[*texel]);
        amount = (uint8_t)(amount - colour);
        if ((int8_t)amount < 0) amount = 0;
        uint8_t value = (uint8_t)(pixel[column] - amount);
        uint8_t level_amount = (uint8_t)(0x10 - shades[texel[0x80]]);
        level_amount = (uint8_t)(level_amount - level);
        if ((int8_t)level_amount < 0) level_amount = 0;
        level_amount = (uint8_t)(level_amount << 5);
        const uint8_t before = value;
        value = (uint8_t)(value - level_amount);
        if (before < level_amount || value < min_level)
            value = (uint8_t)((value & 0x1f) | min_level);
        pixel[column] = value;
        texel += 4;
        ++pixel;
    }
}
GP4_IMPL(0x0050d3ed, TyreMarks_SegRecord_DrawDryRacingLine_EBX_EDI, "regs(ebx:ptr[0x17e]:bytes, edi:ptr[0xb8]+0x30:bytes) -> (); gfields={0x009e239c:u16{=0,4,0xffff}, 0x009e23a0:u16{=0,4,0xffff}, 0x006975ec*5/4:ptr[0x10100]:bytes, 0x0073d198:i32[-300..300], 0x00948b5d:u8[0..31], 0x00948b5e:u8[0..31]}")
