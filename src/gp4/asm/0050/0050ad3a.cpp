#include <gp4/gp4.h>
#include <gp4/flags.h>

// |v| * 15 / 2048 capped at 120, with the sign of v restored (the x87-free fixed-point scale of one vector
// component). Returns the value and leaves the absolute value of v in *absOut.
static inline uint32_t scaleComponent(uint32_t v, uint32_t* absOut) {
    uint32_t a = v;
    if (static_cast<int32_t>(v) < 0) {
        a = 0u - v;
    }
    *absOut = a;
    uint32_t s = ((a << 4) - a) >> 11;
    if (static_cast<int32_t>(s) > 0x78) {
        s = 0x78;
    }
    if (static_cast<int32_t>(v) < 0) {
        s = 0u - s;
    }
    return s;
}

// Scales the three signed components in eax, ebx and ecx (|v| * 15 >> 11, at most 120, sign kept). ebp ends holding
// the original ecx, edx the absolute value of the original ecx; the flags come from the final sign test (or the
// negation) of the ecx component.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050ad3a
void __cdecl Vec_ScaleToByte120_EAX_EBX_ECX(gp4::Regs* r) {
    uint32_t absX, absY, absZ;
    const uint32_t z = r->ecx;
    const uint32_t outX = scaleComponent(r->eax, &absX);
    const uint32_t outY = scaleComponent(r->ebx, &absY);
    uint32_t outZ = scaleComponent(z, &absZ);
    uint32_t fl = gp4::flags::logic32(z);
    if (static_cast<int32_t>(z) < 0) {
        // the last writer is the neg of the shifted value, which has already been computed
        const uint32_t before = outZ == 0 ? 0u : (0u - outZ);
        fl = gp4::flags::neg32(before);
    }
    r->eflags = gp4::flags::merge(r->eflags, fl);
    r->eax = outX;
    r->ebx = outY;
    r->ecx = outZ;
    r->edx = absZ;
    r->ebp = z;
}
GP4_IMPL(0x0050ad3a, Vec_ScaleToByte120_EAX_EBX_ECX, "regs(eax:i32, ebx:i32, ecx:i32) -> (eax, ebx, ecx, edx, ebp, cf, pf, af, zf, sf, of)")
