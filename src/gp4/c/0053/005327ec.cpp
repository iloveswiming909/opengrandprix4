#include <gp4/gp4.h>

// Loads esi with the address of the byte buffer at 0x00843fc5 and returns eax = 0; no flags are
// touched.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005327ec
void __cdecl SoundMenu_GetMenuDef_RetESI(gp4::Regs* r) {
    r->esi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(GP4_ARRAY(uint8_t, 0x00843fc5)));
    r->eax = 0u;
}
GP4_IMPL(0x005327ec, SoundMenu_GetMenuDef_RetESI, "regs() -> (eax, esi)")
