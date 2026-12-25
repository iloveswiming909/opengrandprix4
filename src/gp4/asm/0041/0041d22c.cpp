#include <gp4/gp4.h>
#include <gp4/types/CarDynamicData.h>
#include <gp4/x87.h>


static inline uint32_t parityFlag(uint32_t value) {
    value &= 0xffu;
    value ^= value >> 4;
    value ^= value >> 2;
    value ^= value >> 1;
    return (value & 1u) == 0u ? 4u : 0u;
}

// Flags of the 32-bit `add left, right` whose result is `result`.
static inline uint32_t addFlags(uint32_t left, uint32_t right, uint32_t result) {
    return (result < left ? 1u : 0u)
        | parityFlag(result)
        | ((left ^ right ^ result) & 0x10u)
        | (result == 0u ? 0x40u : 0u)
        | ((result >> 24) & 0x80u)
        | ((((left ^ result) & (right ^ result)) & 0x80000000u) >> 20);
}

// Turns the vector (0, esi.Position08 - [0x00637fe4], 0) through the matrix of the body at
// 0x00622cf8 and rounds the result into the dwords at 0x00638040 (x, y, z); then rotates the
// sign-extended word triple at esi+0x58 (scaled by 32) through the matrix of the body at
// 0x00622e98 and adds the rounded result to those dwords. edx is left holding 0x00622e98, eax the
// last rounded value; the flags are those of the final `add [0x00638048], eax`.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0041d22c
void __cdecl CarPhys_PosWorldToGround_ESI(gp4::Regs* r) {
    CarDynamicData* record = reinterpret_cast<CarDynamicData*>(static_cast<uintptr_t>(r->esi));
    uint8_t* first = GP4_ARRAY(uint8_t, 0x00622cf8);
    uint8_t* second = GP4_ARRAY(uint8_t, 0x00622e98);

    GP4_GLOBAL(int32_t, 0x00623e30) = 0;
    GP4_GLOBAL(int32_t, 0x00623e34) = static_cast<int32_t>(static_cast<uint32_t>(record->posZ) - GP4_GLOBAL(uint32_t, 0x00637fe4));
    GP4_GLOBAL(int32_t, 0x00623e38) = 0;

    GP4_FIELD(double, first, 0xa0) = static_cast<double>(GP4_GLOBAL(int32_t, 0x00623e30));
    GP4_FIELD(double, first, 0xa8) = static_cast<double>(GP4_GLOBAL(int32_t, 0x00623e34));
    GP4_FIELD(double, first, 0xb0) = static_cast<double>(GP4_GLOBAL(int32_t, 0x00623e38));

    gp4::Regs call = *r;
    call.st_in = 0;
    call.st_out = 0;
    call.edx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(first));
    gp4::call_regs(0x00401e2e, call);

    GP4_GLOBAL(int32_t, 0x00638040) = gp4::x87::fistp32(GP4_FIELD(double, first, 0xb8));
    GP4_GLOBAL(int32_t, 0x00638044) = gp4::x87::fistp32(GP4_FIELD(double, first, 0xc0));
    GP4_GLOBAL(int32_t, 0x00638048) = gp4::x87::fistp32(GP4_FIELD(double, first, 0xc8));

    GP4_GLOBAL(int32_t, 0x00623e18) = static_cast<int32_t>(static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(record->massCentroidX))) << 5);
    GP4_GLOBAL(int32_t, 0x00623e1c) = static_cast<int32_t>(static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(record->massCentroidY))) << 5);
    GP4_GLOBAL(int32_t, 0x00623e20) = static_cast<int32_t>(static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(record->massCentroidZ))) << 5);

    GP4_FIELD(double, second, 0xb8) = static_cast<double>(GP4_GLOBAL(int32_t, 0x00623e18));
    GP4_FIELD(double, second, 0xc0) = static_cast<double>(GP4_GLOBAL(int32_t, 0x00623e1c));
    GP4_FIELD(double, second, 0xc8) = static_cast<double>(GP4_GLOBAL(int32_t, 0x00623e20));

    call = *r;
    call.st_in = 0;
    call.st_out = 0;
    call.edx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(second));
    gp4::call_regs(0x00401f02, call);

    GP4_GLOBAL(int32_t, 0x00623e24) = gp4::x87::fistp32(GP4_FIELD(double, second, 0xa0));
    GP4_GLOBAL(int32_t, 0x00623e28) = gp4::x87::fistp32(GP4_FIELD(double, second, 0xa8));
    GP4_GLOBAL(int32_t, 0x00623e2c) = gp4::x87::fistp32(GP4_FIELD(double, second, 0xb0));

    GP4_GLOBAL(uint32_t, 0x00638040) += GP4_GLOBAL(uint32_t, 0x00623e24);
    GP4_GLOBAL(uint32_t, 0x00638044) += GP4_GLOBAL(uint32_t, 0x00623e28);

    const uint32_t last = GP4_GLOBAL(uint32_t, 0x00623e2c);
    const uint32_t before = GP4_GLOBAL(uint32_t, 0x00638048);
    const uint32_t sum = before + last;
    GP4_GLOBAL(uint32_t, 0x00638048) = sum;

    r->eax = last;
    r->edx = 0x00622e98u;
    r->eflags = (r->eflags & ~0x8d5u) | addFlags(before, last, sum);
}
GP4_IMPL(0x0041d22c, CarPhys_PosWorldToGround_ESI, "regs(esi:ptr[0x64]:bytes) -> (eax, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=view_00609860")
