#include <gp4/gp4.h>

// (value * g_nPhys_StepDt) >> 16 (low 32 bits of the 64-bit product shifted), clamped in magnitude to
// the unsigned limit g_nCarDamage_ImpulseLimit, then shifted left by 8.
static inline uint32_t scaledClamp(int32_t value) {
    const int64_t product = static_cast<int64_t>(value) * static_cast<int64_t>(GP4_GLOBAL(int32_t, 0x0060384c));
    uint32_t scaled = static_cast<uint32_t>(static_cast<uint64_t>(product) >> 16);
    if (static_cast<int32_t>(scaled) < 0) {
        uint32_t magnitude = 0u - scaled;
        if (!(magnitude < GP4_GLOBAL(uint32_t, 0x00607ac4))) {
            magnitude = GP4_GLOBAL(uint32_t, 0x00607ac4);
        }
        scaled = 0u - magnitude;
    } else if (!(scaled < GP4_GLOBAL(uint32_t, 0x00607ac4))) {
        scaled = GP4_GLOBAL(uint32_t, 0x00607ac4);
    }
    return scaled << 8;
}

// While g_nRigidBody_ObjContactPointCount is set: the three scaled and clamped vector components g_nCarBody_ObjContactAccelX/04/08
// (<< 8) go to g_nCarDamage_ImpactVec_X/d8/dc, the angle of the vector (g_nRigidBody_ObjContactPointMean_X, g_nRigidBody_ObjContactPointMean_Z) from
// 0x00401315 selects the first of the 20 ascending bounds at 0x00629f44 that it is below (0 when
// none), and 0x004389a5 is run for the matching entry of 0x00629fe4 on the record in esi with
// g_bCarDamage_SingleThreshold = 0xff and g_nCarDamage_ImpactScaleQ14 temporarily g_nCarDamage_ObjContactScaleQ14. pushal/popal keep every register;
// the flags are those of that call (g_nRigidBody_ObjContactPointCount compared with zero when it is clear).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_bCarDamage_SingleThreshold, g_nCarBody_ObjContactAccelX, g_nCarDamage_ImpactScaleQ14, g_nCarDamage_ImpactVec_X, g_nCarDamage_ImpulseLimit, g_nCarDamage_ObjContactScaleQ14, g_nPhys_StepDt, g_nRigidBody_ObjContactPointCount, g_nRigidBody_ObjContactPointMean_X, g_nRigidBody_ObjContactPointMean_Z.
// FUNCTION: GP4 0x00421dc7
void __cdecl CarDamage_ApplyObjectContactImpact_ESI(gp4::Regs* r) {
    uint32_t flags = 0x44u;
    if (GP4_GLOBAL(uint32_t, 0x00609840) != 0) {
        GP4_GLOBAL(uint32_t, 0x00629dd4) = scaledClamp(GP4_GLOBAL(int32_t, 0x00607b00));
        GP4_GLOBAL(uint32_t, 0x00629dd8) = scaledClamp(GP4_GLOBAL(int32_t, 0x00607b04));
        GP4_GLOBAL(uint32_t, 0x00629ddc) = scaledClamp(GP4_GLOBAL(int32_t, 0x00607b08));

        gp4::Regs c = *r;
        c.st_in = 0;
        c.st_out = 0;
        c.eax = GP4_GLOBAL(uint32_t, 0x00609844);
        c.edx = GP4_GLOBAL(uint32_t, 0x0060984c);
        gp4::call_regs(0x00401315, c);
        const uint16_t angle = static_cast<uint16_t>(c.eax);

        uint32_t index = 0;
        for (;;) {
            if (angle < GP4_ARRAY(uint16_t, 0x00629f44)[index]) {
                break;
            }
            ++index;
            if (index == 0x14u) {
                index = 0;
                break;
            }
        }

        GP4_GLOBAL(uint8_t, 0x00629f30) = 0xff;
        const uint32_t saved = GP4_GLOBAL(uint32_t, 0x00629f40);
        GP4_GLOBAL(uint32_t, 0x00629f40) = GP4_GLOBAL(uint32_t, 0x00629f3c);
        c.ebx = index;
        c.eax = GP4_ARRAY(uint32_t, 0x00629fe4)[index];
        gp4::call_regs(0x004389a5, c);
        GP4_GLOBAL(uint32_t, 0x00629f40) = saved;
        GP4_GLOBAL(uint8_t, 0x00629f30) = 0;
        flags = c.eflags & 0x8d5u;
    }
    r->eflags = (r->eflags & ~0x8d5u) | flags;
}
GP4_IMPL(0x00421dc7, CarDamage_ApplyObjectContactImpact_ESI, "regs(esi:rec[0x66fef0,0x41c,0..21]) -> (cf, pf, af, zf, sf, of); globals=fuzz:i32")
