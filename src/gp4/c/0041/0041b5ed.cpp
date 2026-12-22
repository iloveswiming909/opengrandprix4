#include <gp4/gp4.h>

static inline uint32_t parityFlag(uint32_t value) {
    uint32_t parity = value & 0xffu;
    parity ^= parity >> 4;
    parity ^= parity >> 2;
    parity ^= parity >> 1;
    return (parity & 1u) == 0u ? 4u : 0u;
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0041b5ed
void __cdecl CarPhys_Dead_IsCurCarFocusCar_ZF(gp4::Regs* r) {
    // eax is saved and restored; only the flags escape
    const uint32_t left = GP4_GLOBAL(uint32_t, 0x00601a74);
    const uint32_t right = GP4_GLOBAL(uint32_t, 0x00679d30);
    uint32_t flags;
    if (left != right) {
        // cmp flags survive
        const uint32_t result = left - right;
        flags = parityFlag(result)
            | (((left ^ right ^ result) & 0x10u) != 0u ? 0x10u : 0u)
            | ((result & 0x80000000u) != 0u ? 0x80u : 0u)
            | (((left ^ right) & (left ^ result) & 0x80000000u) != 0u ? 0x800u : 0u)
            | (left < right ? 1u : 0u);
    } else {
        // equal: or eax, eax overwrites the flags
        flags = parityFlag(left)
            | (left == 0u ? 0x40u : 0u)
            | ((left & 0x80000000u) != 0u ? 0x80u : 0u);
    }
    r->eflags = (r->eflags & ~0x8d5u) | flags;
}
GP4_IMPL(0x0041b5ed, CarPhys_Dead_IsCurCarFocusCar_ZF, "regs() -> (cf, pf, af, zf, sf, of); globals=fuzz:i32")
