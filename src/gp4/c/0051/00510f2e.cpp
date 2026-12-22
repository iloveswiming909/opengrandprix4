#include <gp4/gp4.h>

// Derives a clamped divisor-based value: 0x100 * [0x88f63c] / (max(12, [0x7ad8b8] >> 8) << 8),
// clamped to 2..0x4b, stored in 0x007a9784 (and returned in eax).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00510f2e
int __cdecl ScreenFade_CalcStepCountFromTimeStep() {
    uint32_t divisor = GP4_GLOBAL(uint32_t, 0x007ad8b8) >> 8;
    if ((int32_t)divisor < 0xc) {
        divisor = 0xc;
    }
    uint32_t rem;
    int32_t value = (int32_t)gp4::div64((uint64_t)GP4_GLOBAL(uint32_t, 0x0088f63c) * 0x100u, divisor << 8, &rem);
    if (value < 2) {
        value = 2;
    }
    if (value > 0x4b) {
        value = 0x4b;
    }
    GP4_GLOBAL(int32_t, 0x007a9784) = value;
    return value;
}
GP4_IMPL(0x00510f2e, ScreenFade_CalcStepCountFromTimeStep, "cdecl() -> i32; globals=fuzz:i32")
