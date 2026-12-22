#include <gp4/gp4.h>

static inline uint32_t parityFlag(uint32_t value) {
    value &= 0xffu;
    value ^= value >> 4;
    value ^= value >> 2;
    value ^= value >> 1;
    return (value & 1u) == 0u ? 4u : 0u;
}

// Adds g_nSimTimeStep_fx16 to the accumulator g_nEngineTemp_SubStepAccum, then peels 0xa00 off it while it is
// positive, counting the peeled steps in g_nEngineTemp_SubStepCount. eax ends as the remainder and edx as the
// count; the flags are those of the last "cmp eax, 0" (CF = AF = OF = 0).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_nEngineTemp_SubStepAccum, g_nEngineTemp_SubStepCount, g_nSimTimeStep_fx16.
// FUNCTION: GP4 0x00434e54
void __cdecl EngineTemp_CountSubStepsThisTick(gp4::Regs* r) {
    uint32_t count = 0u;
    int32_t value = static_cast<int32_t>(GP4_GLOBAL(uint32_t, 0x0063b840) + GP4_GLOBAL(uint32_t, 0x00603854));
    while (value > 0) {
        count++;
        value -= 0xa00;
    }
    GP4_GLOBAL(int32_t, 0x0063b840) = value;
    GP4_GLOBAL(uint32_t, 0x00602a94) = count;

    r->eax = static_cast<uint32_t>(value);
    r->edx = count;
    r->eflags = (r->eflags & ~0x8d5u)
        | parityFlag(static_cast<uint32_t>(value)) | (value == 0 ? 0x40u : 0u)
        | ((static_cast<uint32_t>(value) >> 24) & 0x80u);
}
GP4_IMPL(0x00434e54, EngineTemp_CountSubStepsThisTick, "regs() -> (eax, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32; maxinsn=8000000")
