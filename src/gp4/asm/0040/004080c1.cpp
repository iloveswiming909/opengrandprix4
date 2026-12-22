#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004080c1
void __cdecl Car_GetFrozenTyreLapsAtPitStop_ESI(gp4::Regs* r) {
    uint8_t* record = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->esi));
    r->eax = GP4_FIELD(uint8_t, record, 0x226);
}
GP4_IMPL(0x004080c1, Car_GetFrozenTyreLapsAtPitStop_ESI, "regs(esi:ptr[0x22e]:bytes) -> (eax)")
