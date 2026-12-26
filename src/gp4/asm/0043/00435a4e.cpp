#include <gp4/gp4.h>
#include <gp4/types/CarDynamicData.h>


static inline uint32_t parityFlag(uint32_t value) {
    uint32_t parity = value & 0xffu;
    parity ^= parity >> 4;
    parity ^= parity >> 2;
    parity ^= parity >> 1;
    return (parity & 1u) == 0u ? 4u : 0u;
}

// flags of "add reg32, reg32": CF, PF, AF, ZF, SF, OF
static inline uint32_t addFlags(uint32_t a, uint32_t b, uint32_t sum) {
    return (sum < a ? 0x001u : 0u)
        | parityFlag(sum)
        | (((a ^ b ^ sum) & 0x10u) ? 0x010u : 0u)
        | (sum == 0 ? 0x040u : 0u)
        | ((sum & 0x80000000u) ? 0x080u : 0u)
        | ((((a ^ sum) & (b ^ sum)) & 0x80000000u) ? 0x800u : 0u);
}

// Q14 fixed-point blend: the dword at +0x2a8 moves toward the word at +0xda by a factor
// t = min(factor * g_nSimTimeStep_RelRefQ14 >> 14, 0x4000) / 0x4000, where factor is g_nSpeedChgSmooth_RateQ14, or
// g_nSpeedChgSmooth_RateQ14_CB08 when bit 3 of the byte at +0xcb is set.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_nSimTimeStep_RelRefQ14, g_nSpeedChgSmooth_RateQ14, g_nSpeedChgSmooth_RateQ14_CB08.
// FUNCTION: GP4 0x00435a4e
void __cdecl Car_SmoothSpeedChange2A8_ESI(gp4::Regs* r) {
    CarDynamicData* body = reinterpret_cast<CarDynamicData*>(r->esi);

    int32_t factor = GP4_GLOBAL(int32_t, 0x006033f0);
    if ((body->unk_0cb & 8) != 0) {
        factor = GP4_GLOBAL(int32_t, 0x006033f4);
    }
    const int64_t p0 = (int64_t)factor * (int64_t)GP4_GLOBAL(int32_t, 0x00603858);
    int32_t t = (int32_t)(uint32_t)(uint64_t)(p0 >> 14);
    if (t > 0x4000) {
        t = 0x4000;
    }

    const int64_t p1 = (int64_t)(int32_t)static_cast<int16_t>(body->unk_0da) * (int64_t)t;
    const uint32_t scaledTarget = (uint32_t)(uint64_t)(p1 >> 14);

    const int32_t rest = (int32_t)(0x4000u - (uint32_t)t);
    const int64_t p2 = (int64_t)rest * (int64_t)static_cast<int32_t>(body->unk_2a8);
    const uint32_t scaledOld = (uint32_t)(uint64_t)(p2 >> 14);
    const uint32_t sum = scaledOld + scaledTarget;

    body->unk_2a8 = (int32_t)sum;
    r->eax = sum;
    r->ecx = (uint32_t)t;
    r->edx = (uint32_t)(uint64_t)(p2 >> 32);
    r->ebp = scaledTarget;
    r->eflags = (r->eflags & ~0x8d5u) | addFlags(scaledOld, scaledTarget, sum);
}
GP4_IMPL(0x00435a4e, Car_SmoothSpeedChange2A8_ESI, "regs(esi:ptr[0x2b0]:bytes) -> (eax, ecx, edx, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32")
