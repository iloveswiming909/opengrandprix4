#include <gp4/gp4.h>
#include <gp4/types/CarDynamicData.h>

static inline uint32_t parityFlag(uint32_t value) {
    value &= 0xffu;
    value ^= value >> 4;
    value ^= value >> 2;
    value ^= value >> 1;
    return ((value & 1u) == 0u) ? 4u : 0u;
}

// Arithmetic flags of `cmp left, right`.
static inline uint32_t subFlags(uint32_t left, uint32_t right) {
    const uint32_t result = left - right;
    return (left < right ? 1u : 0u)
        | parityFlag(result)
        | (((left ^ right ^ result) & 0x10u) != 0u ? 0x10u : 0u)
        | (result == 0u ? 0x40u : 0u)
        | ((result & 0x80000000u) != 0u ? 0x80u : 0u)
        | ((((left ^ right) & (left ^ result)) & 0x80000000u) != 0u ? 0x800u : 0u);
}

// Car record fields used here.

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004327cd
// Initialises the car record at esi: +0x162 |= 1, +0x7b |= 0x40, +0xfe &= ~0x20, +0x82 |= 1,
// word +0x1e0 = word +0x60, dword +0x274 = [0x0066d814]. Then, when the sign bit of byte
// [0x007c2ea9] is clear, runs 0x0043260e; otherwise sets +0x7b |= 8 and, for the car held in
// [0x00679d2c], also copies [0x00679b18] to [0x0066d854], clears [0x0066d848] and copies the word
// [0x0088f6a0] to the word [0x0066d884]. pushal/popal preserve every GPR; the flags are those of
// the last flag writer: 0x0043260e, or "cmp esi, [0x00679d2c]".
void __cdecl PitStop_OnCarStoppedInBox_ESI(gp4::Regs* r) {
    CarDynamicData* car = reinterpret_cast<CarDynamicData*>(static_cast<uintptr_t>(r->esi));

    car->flags_0x162 |= 1u;
    car->flags_0x7B |= 0x40u;
    car->flags_0x0FE &= 0xdfu;
    car->flagsLeds |= 1u;
    car->unk_1e0 = car->fuelLaps;
    const uint32_t now = GP4_GLOBAL(uint32_t, 0x0066d814);
    car->timer274 = now;

    const uint32_t selector = GP4_GLOBAL(uint8_t, 0x007c2ea9);
    uint32_t flags;
    if ((selector & 0x80u) == 0u) {
        // "test byte [0x7c2ea9], 0xff" with the sign clear: CF = OF = AF = 0, ZF/PF from the byte
        gp4::Regs call = *r;
        call.eax = now;
        call.eflags = (r->eflags & ~0x8d5u) | parityFlag(selector) | (selector == 0u ? 0x40u : 0u);
        gp4::call_regs(0x0043260e, call);
        flags = call.eflags & 0x8d5u;
    } else {
        car->flags_0x7B |= 8u;
        const uint32_t current = GP4_GLOBAL(uint32_t, 0x00679d2c);
        if (r->esi == current) {
            GP4_GLOBAL(uint32_t, 0x0066d854) = GP4_GLOBAL(uint32_t, 0x00679b18);
            GP4_GLOBAL(uint32_t, 0x0066d848) = 0u;
            GP4_GLOBAL(uint16_t, 0x0066d884) = GP4_GLOBAL(uint16_t, 0x0088f6a0);
        }
        flags = subFlags(r->esi, current);
    }

    r->eflags = (r->eflags & ~0x8d5u) | flags;
}
GP4_IMPL(0x004327cd, PitStop_OnCarStoppedInBox_ESI, "regs(esi:ptr[0x27c]:bytes) -> (cf, pf, af, zf, sf, of); globals=layout=state_0043260e+state_004327cd")
