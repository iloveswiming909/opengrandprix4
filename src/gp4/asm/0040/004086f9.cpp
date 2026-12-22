#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004086f9
void __cdecl Car_ClearParticleEffectBits_ESI(gp4::Regs* r) {
    uint8_t* record = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->esi));
    GP4_FIELD(uint8_t, record, 0x86) = 0;
    GP4_FIELD(uint8_t, record, 0x87) = 0;
}
GP4_IMPL(0x004086f9, Car_ClearParticleEffectBits_ESI, "regs(esi:ptr[0x8f]:bytes) -> ()")
