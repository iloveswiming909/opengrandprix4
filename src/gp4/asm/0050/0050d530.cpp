#include <gp4/gp4.h>

// Hand-written routine (pushal/popal wrapper, called from 0x0050e4c4). Picks the table entry
// index from word 0x009e1b20[0x43e] (or [0x440] when word [ebx+0xcc] is negative); 0xffff means
// nothing to do. Otherwise two scaled positions are computed from the words at ebx+0x1c0/0x60
// (+0x50 when bit 0x200 of ebx+0x1a8/0x48 is set) and ebx+0x1c2/0x62 (bit 0x100), each
// multiplied by the dword 0x0073d198 into 48.16 fixed point, the integer part clamped to
// [-0x30, 0x6f]. The 64-bit difference of each pair is stored at 0x0073d238/0x0073d23c, and one
// byte of the buffer at edi (indexed by the second clamped value) gets its low 5 bits darkened by
// a shade read through the entry's 256-byte table. popal restores every register.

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

static void shade(uint8_t* pixel, const uint8_t* src, const uint8_t* table) {
    const uint8_t amount = (uint8_t)(0x10 - table[*src]);
    const uint8_t old = *pixel;
    uint8_t low = (uint8_t)((old & 0x1f) - amount);
    if ((int8_t)low < 0) low = 0;
    *pixel = (uint8_t)(low | (old & 0xe0));
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050d530
void __cdecl TyreMarks_SegRecord_ShadeTrackEdges_EBX_EDI(gp4::Regs* r) {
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
    uint64_t d = p - q;
    GP4_GLOBAL(uint32_t, 0x0073d238) = (uint32_t)d;
    GP4_GLOBAL(uint32_t, 0x0073d23c) = (uint32_t)(d >> 32);
    shade(dst + b, data, shades);

    v = GP4_FIELD(uint16_t, rec, 0x1c2);
    if (GP4_FIELD(uint16_t, rec, 0x1a8) & 0x100) v += 0x50;
    p = scaled(v, 0x1fc000u, &a);
    v = GP4_FIELD(uint16_t, rec, 0x62);
    if (GP4_FIELD(uint16_t, rec, 0x48) & 0x100) v += 0x50;
    q = scaled(v, 0x1fc000u, &b);
    d = p - q;
    GP4_GLOBAL(uint32_t, 0x0073d238) = (uint32_t)d;
    GP4_GLOBAL(uint32_t, 0x0073d23c) = (uint32_t)(d >> 32);
    shade(dst + b, data + 0x7f, shades);
}
GP4_IMPL(0x0050d530, TyreMarks_SegRecord_ShadeTrackEdges_EBX_EDI, "regs(ebx:ptr[0x1d0]:bytes, edi:ptr[0xa8]+0x30:bytes) -> (); gfields={0x009e239c:u16{=0,4,0xffff}, 0x009e23a0:u16{=0,4,0xffff}, 0x006975ec*5/4:ptr[0x10100]:bytes, 0x0073d198:i32[-300..300]}")
