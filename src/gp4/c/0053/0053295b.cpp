#include <gp4/gp4.h>
#include <gp4/flags.h>

// Menu command 2F: the qualifying results. The registers pass through.
// FUNCTION: GP4 0x0053295b
void __cdecl FUN_0053295b(gp4::Regs* r)
{
    gp4::call_regs(0x005489d7, *r);  // ResultsMenu_Op2F_QualifyingResults
}
GP4_IMPL(0x0053295b, FUN_0053295b, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x5489d7")
