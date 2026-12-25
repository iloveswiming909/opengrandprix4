#include <gp4/gp4.h>
#include <gp4/types/CarDynamicData.h>


static inline uint32_t parityFlag(uint32_t value) {
    value &= 0xffu;
    value ^= value >> 4;
    value ^= value >> 2;
    value ^= value >> 1;
    return (value & 1u) == 0u ? 4u : 0u;
}

// When bit 4 of the byte at +0x230 is set: eax = (eax + (int16)(word(+0x170) - word(+0xe))) >> 1
// (arithmetic), edx = that sign-extended difference, and g_nSteer_InputQ14 is cleared. Flags are those
// of the final "sar eax, 1" (OF = 0, AF = 0), or of the "test byte ptr [esi+0x230], 0x10".
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_nSteer_InputQ14.
// FUNCTION: GP4 0x00413666
void __cdecl FUN_00413666(gp4::Regs* r) {
    const CarDynamicData* rec = reinterpret_cast<const CarDynamicData*>(static_cast<uintptr_t>(r->esi));
    const uint32_t masked = rec->flags_0x230 & 0x10u;
    uint32_t flags = parityFlag(masked) | (masked == 0u ? 0x40u : 0u);

    if (masked != 0u) {
        const int16_t difference = static_cast<int16_t>(
            static_cast<uint16_t>(static_cast<int16_t>(rec->unk_170)) - static_cast<uint16_t>(rec->unk_00e));
        const uint32_t edx = static_cast<uint32_t>(static_cast<int32_t>(difference));
        const uint32_t sum = r->eax + edx;
        const uint32_t result = static_cast<uint32_t>(static_cast<int32_t>(sum) >> 1);
        GP4_GLOBAL(uint32_t, 0x00638d20) = 0u;
        r->eax = result;
        r->edx = edx;
        flags = (sum & 1u) | parityFlag(result) | (result == 0u ? 0x40u : 0u) | (result & 0x80000000u ? 0x80u : 0u);
    }

    r->eflags = (r->eflags & ~0x8d5u) | flags;
}
GP4_IMPL(0x00413666, FUN_00413666, "regs(eax:u32, esi:ptr[0x238]:bytes) -> (eax, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32")
