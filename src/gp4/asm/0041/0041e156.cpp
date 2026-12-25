#include <gp4/gp4.h>
#include <gp4/types/Rec300_006380d8.h>


static inline uint32_t addFlags(uint32_t a, uint32_t b, uint32_t sum) {
    uint32_t parity = sum & 0xffu;
    parity ^= parity >> 4;
    parity ^= parity >> 2;
    parity ^= parity >> 1;
    return (sum < a ? 0x001u : 0u)
        | ((parity & 1u) == 0u ? 0x004u : 0u)
        | (((a ^ b ^ sum) & 0x10u) ? 0x010u : 0u)
        | (sum == 0 ? 0x040u : 0u)
        | ((sum & 0x80000000u) ? 0x080u : 0u)
        | ((((a ^ sum) & (b ^ sum)) & 0x80000000u) ? 0x800u : 0u);
}

// Loads the three dwords at +0x4c of the body in ebx into g_nRotVec_Body_X.., runs the Q14
// matrix steps 0x00401adc and 0x00401893, then adds the pair of dwords at esi to
// g_nRotVec_World_X / g_nRotVec_World_Z.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_nRotVec_Body_X, g_nRotVec_World_X, g_nRotVec_World_Z.
// FUNCTION: GP4 0x0041e156
void __cdecl Wheel_CalcContactPointWorldXZ_EBX_ESI(gp4::Regs* r) {
    const Rec300_006380d8* body = reinterpret_cast<const Rec300_006380d8*>(r->ebx);
    const int32_t* offset = reinterpret_cast<const int32_t*>(r->esi);

    GP4_GLOBAL(int32_t, 0x00623e18) = static_cast<int32_t>(body->unk_04c);
    GP4_GLOBAL(int32_t, 0x00623e1c) = static_cast<int32_t>(body->unk_050);
    GP4_GLOBAL(int32_t, 0x00623e20) = static_cast<int32_t>(body->unk_054);
    gp4::call_regs(0x00401adc, *r);
    gp4::call_regs(0x00401893, *r);

    const uint32_t first = GP4_GLOBAL(uint32_t, 0x00623e30) + (uint32_t)offset[0];
    GP4_GLOBAL(uint32_t, 0x00623e30) = first;

    const uint32_t lhs = GP4_GLOBAL(uint32_t, 0x00623e38);
    const uint32_t rhs = (uint32_t)offset[1];
    const uint32_t second = lhs + rhs;
    GP4_GLOBAL(uint32_t, 0x00623e38) = second;

    r->eax = second;
    r->eflags = (r->eflags & ~0x8d5u) | addFlags(lhs, rhs, second);
}
GP4_IMPL(0x0041e156, Wheel_CalcContactPointWorldXZ_EBX_ESI, "regs(ebx:ptr[0x5c]:bytes, esi:ptr[8]:bytes) -> (eax, edx, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32")
