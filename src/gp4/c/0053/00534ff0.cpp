#include <gp4/gp4.h>
#include <gp4/flags.h>

// Menu command 56, the link menu: refreshes the items, marks the menu for a full redraw and runs it.
// FUNCTION: GP4 0x00534ff0
void __cdecl LinkMenu_Op56_RunLinkMenu(gp4::Regs* r)
{
    gp4::call_regs(0x005350e1, *r);  // LinkMenu_RefreshItemStates
    r->eax = 0x008479ae;             // g_abLinkMenu_Def
    GP4_GLOBAL(uint8_t, 0x008479ae + 0x0d) = 1;
    gp4::call_regs(0x00534ffe, *r);  // the link menu's loop
}
GP4_IMPL(0x00534ff0, LinkMenu_Op56_RunLinkMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+idx_00535239+sel_0053aab9+mode_007aafd3; model=0x53c8af+0x53c8c8+0x54acd3+0x54ad3c+0x5353a5+0x53f64d+0x53f0d6; gfields={0x007aafd3:u8{=0,0,0,0xff}, 0x007ab4b8:u32{=1,1,1,0}, 0x007ab4bc:u8{=0,0x41}, 0x007ab4b4:u32{=0,1,2,2,3,3,4,4}, 0x007ab1a0:u8{=0,0xff}}")
