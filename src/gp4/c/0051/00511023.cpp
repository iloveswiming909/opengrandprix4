#include <gp4/gp4.h>
#include <gp4/flags.h>

// Prepares a race session between the empty menu commands 12 and 13.
// FUNCTION: GP4 0x00511023
void __cdecl GameFlow_PrepareRaceSessionBetweenStubs(gp4::Regs* r)
{
    r->eax = (r->eax & 0xffff0000u) | 0x12u;
    gp4::call_regs(0x00531f9c, *r);  // DispatchCommand_ByOpcodeTable
    gp4::call_regs(0x00553ee7, *r);  // PrepareRaceSession
    r->eax = (r->eax & 0xffff0000u) | 0x13u;
    gp4::call_regs(0x00531f9c, *r);  // DispatchCommand_ByOpcodeTable
}
GP4_IMPL(0x00511023, GameFlow_PrepareRaceSessionBetweenStubs, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x553ee7")
