#include <gp4/gp4.h>
#include <gp4/types/CarDynamicData.h>

static inline uint32_t parityFlag(uint32_t value) {
    value &= 0xffu;
    value ^= value >> 4;
    value ^= value >> 2;
    value ^= value >> 1;
    return (value & 1u) == 0u ? 4u : 0u;
}

// Arithmetic flags (CF/PF/AF/ZF/SF/OF) of `left + right` whose result is `result`.
static inline uint32_t addFlags(uint32_t left, uint32_t right, uint32_t result) {
    return (result < left ? 1u : 0u) | parityFlag(result) | ((left ^ right ^ result) & 0x10u)
        | (result == 0u ? 0x40u : 0u) | ((result >> 24) & 0x80u)
        | ((~(left ^ right) & (left ^ result) & 0x80000000u) >> 20);
}

// (a * b) >> 14 taken from the 64-bit product (imul + shrd eax, edx, 14).
static inline uint32_t scaledProduct(int32_t a, int32_t b) {
    const int64_t product = static_cast<int64_t>(a) * static_cast<int64_t>(b);
    return static_cast<uint32_t>(static_cast<uint64_t>(product) >> 14);
}


// Blends eax with the word at +0xb4 using a 14-bit weight: weight = 0x4000 (flag +0xe5 & 4), or
// 0x4000 * byte(+0x178) / 100 (flag +0x78 & 0x20), scaled by g_nSteerHelp_AutoSteerShareQ14 >> 14; the result is
// eax * (0x4000 - weight) >> 14 plus word(+0xb4) * weight >> 14. Without flag +0xe5 & 1 eax is
// returned unchanged, without flags +0xe5 & 4 and +0x78 & 0x20 it is 0x4000; those early exits leave
// the flags of the failing "test" (ZF and PF). ebp, ebx and edx are saved and restored; the flags
// are otherwise those of the final "add eax, edx".
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_nSteerHelp_AutoSteerShareQ14.
// FUNCTION: GP4 0x00435893
void __cdecl SteerHelp_BlendWithAutoSteer_EAX_RetEAX(gp4::Regs* r) {
    const CarDynamicData* state = reinterpret_cast<const CarDynamicData*>(static_cast<uintptr_t>(r->esi));
    const int32_t input = static_cast<int32_t>(r->eax);

    if ((state->flags_0x0E5 & 1u) == 0u) {
        r->eflags = (r->eflags & ~0x8d5u) | 0x44u;
        return;
    }
    int32_t weight = 0x4000;
    if ((state->flags_0x0E5 & 4u) == 0u) {
        if ((state->drivingAids & 0x20u) == 0u) {
            r->eax = 0x4000u;
            r->eflags = (r->eflags & ~0x8d5u) | 0x44u;
            return;
        }
        weight = static_cast<int32_t>(0x4000u * static_cast<uint32_t>(state->steerHelp)) / 100;
    }
    const int32_t scaledWeight = static_cast<int32_t>(scaledProduct(weight, GP4_GLOBAL(int32_t, 0x00603554)));
    const uint32_t complement = 0x4000u - static_cast<uint32_t>(scaledWeight);
    const uint32_t base = scaledProduct(static_cast<int32_t>(complement), input);
    const uint32_t blend = scaledProduct(static_cast<int16_t>(state->steerAfterSH), scaledWeight);
    const uint32_t result = blend + base;

    r->eax = result;
    r->eflags = (r->eflags & ~0x8d5u) | addFlags(blend, base, result);
}
GP4_IMPL(0x00435893, SteerHelp_BlendWithAutoSteer_EAX_RetEAX, "regs(eax:i32, esi:ptr[0x180]:bytes) -> (eax, cf, pf, af, zf, sf, of); globals=fuzz:i32")
