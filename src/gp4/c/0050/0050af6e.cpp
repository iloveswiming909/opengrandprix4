#include <gp4/gp4.h>

// Sums three table bytes per output: out[k] = T[(A[k]<<8)|B[3k]] + T[(A[k+1]<<8)|B[3k+1]] + ... with the
// 16-bit index built from a high byte (0x009e1668..a) and a low byte (0x008752d0..8); three bytes stored
// at 0x009e1710..2. The original wraps it in pushal/popal, so no register changes.
static inline uint8_t sum3(const uint8_t* lo) {
    const uint8_t* table = reinterpret_cast<const uint8_t*>(0x0096a3d8);
    const uint8_t* hi = reinterpret_cast<const uint8_t*>(0x009e1668);
    return static_cast<uint8_t>(table[(hi[0] << 8) | lo[0]] + table[(hi[1] << 8) | lo[1]] +
                                table[(hi[2] << 8) | lo[2]]);
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050af6e
void __cdecl Light_CalcSunDirInViewSpace_NoReader(gp4::Regs* /*r: pushal/popal keeps every register*/) {
    const uint8_t* lo = reinterpret_cast<const uint8_t*>(0x008752d0);
    uint8_t* out = reinterpret_cast<uint8_t*>(0x009e1710);
    out[0] = sum3(lo);
    out[1] = sum3(lo + 3);
    out[2] = sum3(lo + 6);
}
GP4_IMPL(0x0050af6e, Light_CalcSunDirInViewSpace_NoReader, "regs() -> (ecx, edx); globals=fuzz:i32")
