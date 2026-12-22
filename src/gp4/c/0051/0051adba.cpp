#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051adba
// Tail wrapper: `call 0x00408351 ; ret` (eax = byte at esi + 0x202).
void __cdecl AudioBridge_GetCarSlotIndex_ESI_RetEAX(gp4::Regs* r) {
    gp4::call_regs(0x00408351, *r);
}
GP4_IMPL(0x0051adba, AudioBridge_GetCarSlotIndex_ESI_RetEAX, "regs(esi:ptr[0x20a]:bytes) -> (eax)")
