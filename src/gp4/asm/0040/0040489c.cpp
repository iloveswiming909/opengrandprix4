#include <gp4/gp4.h>
#include <gp4/types/CarDynamicData.h>


// Length of the vector (+0xa4, +0xa8): the sum of the two 64-bit squares goes through the integer
// square root 0x0040113f and the result is stored at +0x98. The first square's high half is left
// in ebp, the sum's high half in edx; ebx and ecx are saved and restored.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0040489c
void __cdecl Car_CalcSpeedFromVelocityVector(gp4::Regs* r) {
    CarDynamicData* body = reinterpret_cast<CarDynamicData*>(static_cast<uintptr_t>(r->esi));

    const int64_t squareA = static_cast<int64_t>(body->speedX) * static_cast<int64_t>(body->speedX);
    const uint32_t lowA = static_cast<uint32_t>(squareA);
    const uint32_t highA = static_cast<uint32_t>(static_cast<uint64_t>(squareA) >> 32);

    const int64_t squareB = static_cast<int64_t>(body->speedY) * static_cast<int64_t>(body->speedY);
    const uint32_t lowB = static_cast<uint32_t>(squareB);
    const uint32_t highB = static_cast<uint32_t>(static_cast<uint64_t>(squareB) >> 32);

    const uint32_t low = lowB + lowA;
    const uint32_t carry = (low < lowB) ? 1u : 0u;
    const uint32_t high = highB + highA + carry;

    gp4::Regs callee = *r;
    callee.st_in = 0;
    callee.st_out = 0;
    callee.eax = low;
    callee.edx = high;
    gp4::call_regs(0x0040113f, callee);

    body->speed = callee.eax;

    r->eax = callee.eax;
    r->edx = high;
    r->ebp = highA;
    r->eflags = (r->eflags & ~0x8d5u) | (callee.eflags & 0x8d5u);
}
GP4_IMPL(0x0040489c, Car_CalcSpeedFromVelocityVector, "regs(esi:ptr[0xb0]:bytes) -> (eax, edx, ebp, cf, pf, af, zf, sf, of)")
