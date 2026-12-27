#include <gp4/gp4.h>

// Older, unreferenced copy of Cam_CalcYawPitchFromLookVector_RetAX_DX (0x0050ab86) with the cosine table
// look-up inlined and a 64-bit product shifted by 14 (SHRD) (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0050aae4
void __cdecl Cam_Dead_CalcYawPitchFromLookVector_OldCopy(gp4::Regs* r) {
    const int32_t x = static_cast<int32_t>(GP4_GLOBAL(uint32_t, 0x009630b4));
    const int32_t z = static_cast<int32_t>(GP4_GLOBAL(uint32_t, 0x009630bc));

    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    c.eax = static_cast<uint32_t>(x);
    c.edx = static_cast<uint32_t>(z);
    gp4::call_regs(0x00401315, c);
    const uint32_t first = c.eax;

    uint16_t angle = static_cast<uint16_t>(first);
    if (static_cast<int16_t>(angle) < 0) {
        angle = static_cast<uint16_t>(0u - angle);
    }
    if (angle >= 0x4000u) {
        angle = static_cast<uint16_t>(0x8000u - angle);
    }

    int32_t other;
    uint16_t folded;
    if (angle < 0x2000u) {
        folded = angle;
        other = z;
    } else {
        folded = static_cast<uint16_t>(0x4000u - angle);
        other = x;
    }
    if (static_cast<int16_t>(folded) < 0) {
        folded = static_cast<uint16_t>(0u - folded);
    }
    const uint32_t offset = static_cast<uint32_t>(folded >> 2) & 0xfffeu;
    const int16_t cosine = *reinterpret_cast<const int16_t*>(
        reinterpret_cast<const uint8_t*>(GP4_ARRAY(int16_t, 0x007c5c5c)) + offset);
    const int64_t product = static_cast<int64_t>(cosine) * static_cast<int64_t>(GP4_GLOBAL(int32_t, 0x009630b8));
    c.eax = static_cast<uint32_t>(static_cast<uint64_t>(product) >> 14);
    uint32_t along = angle < 0x2000u ? static_cast<uint32_t>(GP4_GLOBAL(uint32_t, 0x009630bc))
                                     : static_cast<uint32_t>(GP4_GLOBAL(uint32_t, 0x009630b4));
    if (static_cast<int32_t>(along) < 0) {
        along = 0u - along;
    }
    c.edx = along;
    (void)other;
    gp4::call_regs(0x00401315, c);
    c.edx = (c.edx & 0xffff0000u) | (c.eax & 0xffffu);
    c.eax = first;
    *r = c;
}
GP4_IMPL(0x0050aae4, Cam_Dead_CalcYawPitchFromLookVector_OldCopy,
         "regs() -> (eax, edx, cf, pf, af, zf, sf, of); gfields={0x009630b4:i32[-0x7fffffff..0x7fffffff], 0x009630b8:i32[-0x7fffffff..0x7fffffff], 0x009630bc:i32[-0x7fffffff..0x7fffffff], 0x007c5c5c*2049/2:i16[-16384..16384]}")
