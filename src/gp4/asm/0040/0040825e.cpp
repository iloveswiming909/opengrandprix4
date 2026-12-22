#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0040825e
void __cdecl Car_GetTrackSegPtr_ESI_RetEAX(gp4::Regs* r) {
    uint8_t* record = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->esi));
    r->eax = GP4_FIELD(uint32_t, record, 0x1c);
}
GP4_IMPL(0x0040825e, Car_GetTrackSegPtr_ESI_RetEAX, "regs(esi:ptr[0x24]:bytes) -> (eax)")
