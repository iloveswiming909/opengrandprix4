#include <gp4/gp4.h>

// Returns the constant table address from 0x00418914 in eax and sets ebx = 0x10.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051adaf
void __cdecl AudioBridge_GetSoundEventTable_RetEAX_EBX(gp4::Regs* r) {
    r->eax = gp4::cdecl_<0x00418914, uint32_t>();
    r->ebx = 0x10u;
}
GP4_IMPL(0x0051adaf, AudioBridge_GetSoundEventTable_RetEAX_EBX, "regs() -> (eax, ebx)")
