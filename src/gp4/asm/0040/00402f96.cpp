#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00402f96
void __cdecl Car_GetTyreType_RetEAX_Unused(gp4::Regs* r) {
    uint8_t* record = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->esi));
    r->eax = record[0x7f];
}
GP4_IMPL(0x00402f96, Car_GetTyreType_RetEAX_Unused, "regs(esi:ptr[0x87]:bytes) -> (eax)")
