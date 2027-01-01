#include <gp4/gp4.h>
#include <gp4/flags.h>

// Calculates the sun direction and builds the light tables from it.
// FUNCTION: GP4 0x0050ad28
void __cdecl Light_RebuildSunVectorAndTables(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    gp4::call_regs(0x0050adac, regs);  // Light_CalcSunDirVector
    gp4::call_regs(0x0050b842, regs);  // Light_BuildCos4Table_2048_NoReader
    gp4::call_regs(0x0050b748, regs);  // Light_BuildPowerAndSpecularTables
    r->eflags = regs.eflags;
}
GP4_IMPL(0x0050ad28, Light_RebuildSunVectorAndTables, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x50adac+0x50b842+0x50b748")
