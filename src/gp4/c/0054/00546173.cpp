#include <gp4/gp4.h>

// `call 0x0054d1ad ; call 0x005461e9 ; ret`: esi = the text id becomes the string pointer from the text
// table (0x0054d1ad), then 0x005461e9 draws the string at the cursor pair 0x831560/64 (through
// 0x508470 or 0x5465bb depending on the byte at 0x7ab53c). Registers and flags are whatever the second
// call leaves.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00546173
void __cdecl Print_TextByIdRight_ESI(gp4::Regs* r) {
    gp4::call_regs(0x0054d1ad, *r);
    gp4::call_regs(0x005461e9, *r);
}
GP4_IMPL(0x00546173, Print_TextByIdRight_ESI, "regs(esi:u32[0..7]) -> (eax, ecx, edx, esi, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=cursor_00545f09+surf_0054654a+script_00545efe")
