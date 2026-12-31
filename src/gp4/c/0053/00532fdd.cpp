#include <gp4/gp4.h>

// Forwards to LinkMenu_Op56_RunLinkMenu. The registers pass through.
// FUNCTION: GP4 0x00532fdd
void __cdecl Menu_Op56_RunLinkMenu(gp4::Regs* r) {
    gp4::call_regs(0x00534ff0, *r);  // LinkMenu_Op56_RunLinkMenu
}
GP4_IMPL(0x00532fdd, Menu_Op56_RunLinkMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=surfcopy_00549d55+texttable_00835846; model=0x509b50+0x52e1bc+0x53c8af+0x53c8c8+0x549e2c+0x54a2c3+0x54acd3+0x54ad3c+0x54faff+0x54fb87")
