#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00405da5
void __cdecl TrackSeg_GetLinkedSeg_EDI_RetEAX(gp4::Regs* r) {
    uint8_t* record = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->edi));
    r->eax = GP4_FIELD(uint32_t, record, 0x44);
}
GP4_IMPL(0x00405da5, TrackSeg_GetLinkedSeg_EDI_RetEAX, "regs(edi:ptr[0x4c]:bytes) -> (eax)")
