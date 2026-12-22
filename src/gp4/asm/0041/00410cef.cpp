#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00410cef
void __cdecl Car_GetFFBSignedForceFlag_ESI_RetEAX(gp4::Regs* r) {
    const uint8_t* body = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(r->esi));
    const bool flagSet = (body[0xcf] & 4u) != 0u;

    // test byte [esi+0xcf], 4: CF = OF = AF = 0, SF = 0; the result is 0 or 4,
    // so ZF = clear and PF = set only for the zero result.
    const uint32_t flags = flagSet ? 0u : 0x44u;

    r->eax = flagSet ? 0xffffffffu : 0u;
    r->eflags = (r->eflags & ~0x8d5u) | flags;
}
GP4_IMPL(0x00410cef, Car_GetFFBSignedForceFlag_ESI_RetEAX, "regs(esi:ptr[0xd7]:bytes) -> (eax, cf, pf, af, zf, sf, of)")
