#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004080d1
void __cdecl Car_IsSteeringHelpBlocked_FlagE6_08Clear_CF(gp4::Regs* r) {
    uint8_t* record = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->esi));
    const uint8_t bit = GP4_FIELD(uint8_t, record, 0xe6) & 0x08u;
    // test sets PF/ZF from the masked byte, then clc (bit set) or stc (bit clear)
    const uint32_t flags = bit != 0u ? 0u : 0x45u;
    r->eflags = (r->eflags & ~0x8d5u) | flags;
}
GP4_IMPL(0x004080d1, Car_IsSteeringHelpBlocked_FlagE6_08Clear_CF, "regs(esi:ptr[0xee]:bytes) -> (cf, pf, af, zf, sf, of)")
