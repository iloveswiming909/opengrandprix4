#include <gp4/gp4.h>
#include <gp4/flags.h>

// Menu command 24: the controls menu. The registers pass through.
// FUNCTION: GP4 0x005325b6
void __cdecl FUN_005325b6(gp4::Regs* r)
{
    gp4::call_regs(0x0052b4c3, *r);  // Controls_RunControlsMenu
}
GP4_IMPL(0x005325b6, FUN_005325b6, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x52b4c3")
