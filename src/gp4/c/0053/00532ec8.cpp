#include <gp4/gp4.h>
#include <gp4/flags.h>

// Menu command 52: the graphics menu. The registers pass through.
// FUNCTION: GP4 0x00532ec8
void __cdecl Menu_Op52_RunGraphicsMenu(gp4::Regs* r)
{
    gp4::call_regs(0x0052fa3d, *r);  // GfxMenu_RunGraphicsMenuAndApply
}
GP4_IMPL(0x00532ec8, Menu_Op52_RunGraphicsMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x52fa3d")
