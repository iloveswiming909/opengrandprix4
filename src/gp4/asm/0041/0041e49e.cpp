#include <gp4/gp4.h>
#include <gp4/types/CarDynamicData.h>


static inline uint32_t parityFlag8(uint32_t value) {
    uint32_t parity = value & 0xffu;
    parity ^= parity >> 4;
    parity ^= parity >> 2;
    parity ^= parity >> 1;
    return (parity & 1u) == 0u ? 4u : 0u;
}

static inline uint32_t additionFlags32(uint32_t left, uint32_t right) {
    const uint32_t result = left + right;
    return (result < left ? 1u : 0u)
        | parityFlag8(result)
        | (((left ^ right ^ result) & 0x10u) != 0u ? 0x10u : 0u)
        | (result == 0u ? 0x40u : 0u)
        | ((result & 0x80000000u) != 0u ? 0x80u : 0u)
        | ((~(left ^ right) & (left ^ result) & 0x80000000u) != 0u ? 0x800u : 0u);
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0041e49e
// If bit 2 of +0x71 is clear and the signed word at +0x9a is at least [0x6039f0]: flag the record
// (+0x81 |= 0x10, +0x21c |= 0x20), store table[word 0x7ad89e] + [0x66d844] at +0x50 and the
// deadline [0x66d814] + [0x602acc] at +0x2a0 (eax = [0x602acc], flags of that add). Otherwise
// +0x273 |= 2 and +0x232 &= 0xfd (flags of the AND); eax is the sign-extended word when the first
// test passed (the movsx runs before the compare).
void __cdecl CarRules_CheckJumpStartHold_ESI(gp4::Regs* r) {
    CarDynamicData* rec = reinterpret_cast<CarDynamicData*>(static_cast<uintptr_t>(r->esi));

    if ((rec->flags_0x71 & 4u) == 0u) {
        const int32_t word = rec->unk_09a;
        r->eax = static_cast<uint32_t>(word);
        if (word >= GP4_GLOBAL(int32_t, 0x006039f0)) {
            rec->flagsDamage2 = static_cast<uint8_t>(rec->flagsDamage2 | 0x10u);
            (*reinterpret_cast<uint8_t*>(const_cast<void*>(static_cast<const void*>(&rec->unk_21c)))) = static_cast<uint8_t>((*reinterpret_cast<uint8_t*>(const_cast<void*>(static_cast<const void*>(&rec->unk_21c)))) | 0x20u);

            const uint32_t index = GP4_GLOBAL(uint16_t, 0x007ad89e);
            rec->timer_0x050 = GP4_ARRAY(uint32_t, 0x00602ab8)[index] + GP4_GLOBAL(uint32_t, 0x0066d844);

            const uint32_t delay = GP4_GLOBAL(uint32_t, 0x00602acc);
            const uint32_t now = GP4_GLOBAL(uint32_t, 0x0066d814);
            rec->timer2A0 = now + delay;

            r->eax = delay;
            r->eflags = (r->eflags & ~0x8d5u) | additionFlags32(now, delay);
            return;
        }
    }

    rec->unk_273 = static_cast<uint8_t>(rec->unk_273 | 2u);
    const uint32_t cleared = rec->unk_232 & 0xfdu;
    rec->unk_232 = static_cast<uint8_t>(cleared);

    // AND: CF = OF = AF = 0, PF/ZF/SF from the byte
    const uint32_t flags = parityFlag8(cleared)
        | (cleared == 0u ? 0x40u : 0u)
        | (cleared & 0x80u);
    r->eflags = (r->eflags & ~0x8d5u) | flags;
}
GP4_IMPL(0x0041e49e, CarRules_CheckJumpStartHold_ESI, "regs(esi:ptr[0x2ac]:bytes) -> (eax, cf, pf, af, zf, sf, of); globals=fuzz:i32")
