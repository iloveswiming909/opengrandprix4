#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0040826a
void __cdecl Car_GetEngineTemp_ESI_RetEAX(gp4::Regs* r) {
    uint8_t* record = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->esi));
    r->eax = GP4_FIELD(uint32_t, record, 0x244);
}
GP4_IMPL(0x0040826a, Car_GetEngineTemp_ESI_RetEAX, "regs(esi:ptr[0x24c]:bytes) -> (eax)")
