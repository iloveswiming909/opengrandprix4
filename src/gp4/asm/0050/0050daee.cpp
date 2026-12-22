#include <gp4/gp4.h>

// Hand-written routine (pushal/popal wrapper, called from 0x0050e938). Picks the table entry
// from word 0x009e1b20[0x43d] (or [0x43f] when word [ebx+0xcc] is negative); 0xffff means nothing
// to do. Otherwise the darkening amount 6 - (byte [ebx+0x6b] & 0x7f) is stored at 0x00948b5c,
// two scaled positions are computed from the words at ebx+0x176 and ebx+0x16 (clamped, times the
// dword 0x0073d198, 46.18 fixed point, integer part clamped to [-0xc0, 0x1bc]); their difference
// / 32 is the per-row step stored at 0x0073d238/0x0073d23c. A 24x32 dword block of the image at
// edi (rows of 0x100 bytes, walked upwards, shifted horizontally by the stepped position) has the
// entry's darkened bytes subtracted, then each byte's top 3 bits reduced by a second shade map
// (+0x80) and floored to 0x00948b5e. popal restores every register.

static uint64_t scaled(int32_t value) {
    const int64_t prod = (int64_t)value * (int64_t)GP4_GLOBAL(int32_t, 0x0073d198);
    const uint64_t sum = ((uint64_t)prod + 0x140000u) << 18;
    int32_t hi = (int32_t)(uint32_t)(sum >> 32);
    const uint32_t lo = (uint32_t)sum;
    if (hi < -0xc0) hi = -0xc0;
    if (hi > 0x1bc) hi = 0x1bc;
    return ((uint64_t)(uint32_t)hi << 32) | lo;
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050daee
void __cdecl TyreMarks_NearRow_DrawDryRacingLine_EBX_EDI(gp4::Regs* r) {
    uint8_t* rec = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->ebx));
    uint8_t* image = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->edi));
    const uint16_t* slots = GP4_ARRAY(uint16_t, 0x009e1b20);
    const uint32_t entry = (GP4_FIELD(int16_t, rec, 0xcc) < 0) ? slots[0x43f] : slots[0x43d];
    if (entry == 0xffffu)
        return;
    uint8_t* tables = GP4_ARRAY(uint8_t, 0x006975ec);
    uint8_t* src = reinterpret_cast<uint8_t*>(
        static_cast<uintptr_t>(GP4_FIELD(uint32_t, tables, entry)));

    uint8_t& dark = GP4_GLOBAL(uint8_t, 0x00948b5c);
    dark = (uint8_t)(6 - (GP4_FIELD(uint8_t, rec, 0x6b) & 0x7f));

    int32_t a = GP4_FIELD(int16_t, rec, 0x176);
    if (a > 0x71c) a = 0x71c;
    if (a < -0x700) a = -0x700;
    const uint64_t first = scaled(a);
    int32_t b = GP4_FIELD(int16_t, rec, 0x16);
    if (b > 0x700) b = 0x700;
    if (b < -0x71c) b = -0x71c;
    uint64_t pos = scaled(b);

    const uint64_t step = (uint64_t)((int64_t)(first - pos) >> 5);
    GP4_GLOBAL(uint32_t, 0x0073d238) = (uint32_t)step;
    GP4_GLOBAL(uint32_t, 0x0073d23c) = (uint32_t)(step >> 32);

    const uint8_t shade = GP4_GLOBAL(uint8_t, 0x00948b5d);
    const uint8_t floor = GP4_GLOBAL(uint8_t, 0x00948b5e);

    uint8_t* row = image + 0x2000;
    uint8_t* srow = src + 0x10;
    for (int y = 0; y < 0x20; ++y) {
        row -= 0x100;
        const int32_t shift = (int32_t)(uint32_t)(pos >> 32);
        for (int x = 0; x < 0x18; ++x) {
            uint32_t sub = GP4_FIELD(uint32_t, srow, x * 4);
            if (dark != 0) {
                uint32_t out = 0;
                for (int k = 0; k < 4; ++k) {
                    uint8_t v = (uint8_t)((uint8_t)(sub >> (8 * k)) - dark);
                    if (v & 0x80) v = 0;
                    out |= (uint32_t)v << (8 * k);
                }
                sub = out;
            }
            uint8_t* pixel = row + shift + x * 4;
            const uint32_t val = GP4_FIELD(uint32_t, pixel, 0) - sub;
            const uint32_t map = GP4_FIELD(uint32_t, srow, 0x80 + x * 4);
            uint32_t out = 0;
            for (int k = 0; k < 4; ++k) {
                uint8_t m = (uint8_t)((uint8_t)(map >> (8 * k)) - shade);
                if (m & 0x80) m = 0;
                m = (uint8_t)(m << 5);
                const uint8_t p = (uint8_t)(val >> (8 * k));
                uint8_t q = (uint8_t)(p - m);
                if (p < m || q < floor)
                    q = (uint8_t)((q & 0x1f) | floor);
                out |= (uint32_t)q << (8 * k);
            }
            GP4_FIELD(uint32_t, pixel, 0) = out;
        }
        srow += 0x100;
        pos += step;
    }
}
GP4_IMPL(0x0050daee, TyreMarks_NearRow_DrawDryRacingLine_EBX_EDI, "regs(ebx:ptr[0x180]:{*bytes, 0x16:i16[-2000..2000], 0x176:i16[-2000..2000], 0xcc:i16[-5..5]}, edi:ptr[0x2200]+0xd0:bytes) -> (); gfields={0x009e239a:u16{=0,4,8,0xffff}, 0x009e239e:u16{=0,4,8,0xffff}, 0x006975ec*3/4:ptr[0x2000]:bytes, 0x0073d198:i32[-4096..4096], 0x00948b5d:u8[0..12], 0x00948b5e:u8[0..255]}")
