#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004045d3
void __cdecl Car_GetWorldXZ_ESI_RetEAX_EDX(gp4::Regs* r) {
    const uint32_t* record = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(r->esi));
    r->eax = record[0];
    r->edx = record[1];
}
GP4_IMPL(0x004045d3, Car_GetWorldXZ_ESI_RetEAX_EDX, "regs(esi:ptr[0xc]:bytes) -> (eax, edx)")
