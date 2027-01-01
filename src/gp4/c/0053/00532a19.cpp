#include <gp4/gp4.h>
#include <gp4/flags.h>

// Menu command 30: the quick laps results. The registers pass through.
// FUNCTION: GP4 0x00532a19
void __cdecl FUN_00532a19(gp4::Regs* r)
{
    gp4::call_regs(0x00548a22, *r);  // ResultsMenu_Op30_QuicklapsResults_RetEAX
}
GP4_IMPL(0x00532a19, FUN_00532a19, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x548a22")
