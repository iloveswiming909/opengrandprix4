#include <gp4/gp4.h>

// Hand-written routine (pushal/popal wrapper, called from 0x0050e938). Picks the table entry
// from word 0x009e1b20[0x43d] (or [0x43f] when word [ebx+0xcc] is negative); 0xffff means
// nothing to do. Otherwise two 4x32 strips are blended into the 8bpp image at edi (rows of
// 0x100 bytes, walked upwards from +0x2000): per row, one dword of the entry's bitmap at esi
// (offset +0 for the first strip, +0x7c for the second) is subtracted from the low 5 bits of
// each destination byte (8-bit saturate at 0) and recombined with the destination's top 3 bits
// (mask 0xe0e0e0e0). The horizontal shift is a 46.18 fixed-point position: a record word
// (capped at 0x71c, +0x50 when a flag bit is set), optionally negated, times the dword
// 0x0073d198, biased, integer part clamped to [-0xc0, 0x1bc]; the per-row step
// ((first - second) >> 5) is stored at 0x0073d238/0x0073d23c.
// Strip 1: fields 0x1c0/0x60, flag 0x200 on words 0x1a8/0x48, negated, biases 0x200000/0x202000.
// Strip 2: fields 0x1c2/0x62, flag 0x100 on words 0x1a8/0x48, not negated, bias 0x1f0000.
// popal restores every register.

static uint64_t scaled(int32_t value, uint32_t bias) {
    const int64_t prod = (int64_t)value * (int64_t)GP4_GLOBAL(int32_t, 0x0073d198);
    const uint64_t sum = ((uint64_t)prod + bias) << 18;
    int32_t hi = (int32_t)(uint32_t)(sum >> 32);
    const uint32_t lo = (uint32_t)sum;
    if (hi < -0xc0) hi = -0xc0;
    if (hi > 0x1bc) hi = 0x1bc;
    return ((uint64_t)(uint32_t)hi << 32) | lo;
}

static uint32_t field_step(uint8_t* rec, uint32_t off, uint32_t flag_off, uint32_t flag_bit) {
    uint32_t v = GP4_FIELD(uint16_t, rec, off);
    if (v > 0x71c) v = 0x71c;
    if (GP4_FIELD(uint16_t, rec, flag_off) & flag_bit) v += 0x50;
    return v;
}

static void strip(uint8_t* image, const uint8_t* src, uint64_t pos, uint64_t step) {
    uint8_t* row = image + 0x2000;
    for (int y = 0; y < 0x20; ++y) {
        row -= 0x100;
        const int32_t shift = (int32_t)(uint32_t)(pos >> 32);
        uint8_t* pixel = row + shift;
        const uint32_t dst = GP4_FIELD(uint32_t, pixel, 0);
        const uint32_t s = *reinterpret_cast<const uint32_t*>(src);
        uint32_t out = dst & 0xe0e0e0e0u;
        for (int k = 0; k < 4; ++k) {
            uint8_t v = (uint8_t)(((uint8_t)(dst >> (8 * k)) & 0x1f) - (uint8_t)(s >> (8 * k)));
            if (v & 0x80) v = 0;
            out |= (uint32_t)v << (8 * k);
        }
        GP4_FIELD(uint32_t, pixel, 0) = out;
        src += 0x100;
        pos += step;
    }
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050dd18
void __cdecl TyreMarks_NearRow_ShadeTrackEdges_EBX_EDI(gp4::Regs* r) {
    uint8_t* rec = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->ebx));
    uint8_t* image = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->edi));
    const uint16_t* slots = GP4_ARRAY(uint16_t, 0x009e1b20);
    const uint32_t entry = (GP4_FIELD(int16_t, rec, 0xcc) < 0) ? slots[0x43f] : slots[0x43d];
    if (entry == 0xffffu)
        return;
    uint8_t* tables = GP4_ARRAY(uint8_t, 0x006975ec);
    const uint8_t* src = reinterpret_cast<const uint8_t*>(
        static_cast<uintptr_t>(GP4_FIELD(uint32_t, tables, entry)));

    const uint64_t first = scaled(-(int32_t)field_step(rec, 0x1c0, 0x1a8, 0x200), 0x200000);
    uint64_t pos = scaled(-(int32_t)field_step(rec, 0x60, 0x48, 0x200), 0x202000);
    uint64_t step = (uint64_t)((int64_t)(first - pos) >> 5);
    GP4_GLOBAL(uint32_t, 0x0073d238) = (uint32_t)step;
    GP4_GLOBAL(uint32_t, 0x0073d23c) = (uint32_t)(step >> 32);
    strip(image, src, pos, step);

    const uint64_t first2 = scaled((int32_t)field_step(rec, 0x1c2, 0x1a8, 0x100), 0x1f0000);
    pos = scaled((int32_t)field_step(rec, 0x62, 0x48, 0x100), 0x1f0000);
    step = (uint64_t)((int64_t)(first2 - pos) >> 5);
    GP4_GLOBAL(uint32_t, 0x0073d238) = (uint32_t)step;
    GP4_GLOBAL(uint32_t, 0x0073d23c) = (uint32_t)(step >> 32);
    strip(image, src + 0x7c, pos, step);
}
GP4_IMPL(0x0050dd18, TyreMarks_NearRow_ShadeTrackEdges_EBX_EDI, "regs(ebx:ptr[0x1d0]:{*bytes, 0x48:u16{=0,0x100,0x200,0x300}, 0x60:u16[0..2000], 0x62:u16[0..2000], 0xcc:i16[-5..5], 0x1a8:u16{=0,0x100,0x200,0x300}, 0x1c0:u16[0..2000], 0x1c2:u16[0..2000]}, edi:ptr[0x2200]+0xd0:bytes) -> (); gfields={0x009e239a:u16{=0,4,8,0xffff}, 0x009e239e:u16{=0,4,8,0xffff}, 0x006975ec*3/4:ptr[0x2000]:bytes, 0x0073d198:i32[-4096..4096]}")
