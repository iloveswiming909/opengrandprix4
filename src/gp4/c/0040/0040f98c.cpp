#include <gp4/gp4.h>
#include <gp4/flags.h>

// One simulation step without input: driving aids, step, check sum for the link.
// FUNCTION: GP4 0x0040f98c
void __cdecl NetLinkStep_CarsTickAndChecksum(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    gp4::call_regs(0x0040fa3b, regs);  // DrvAid_CopyMaskToAllCarsIfPending
    gp4::call_regs(0x004362cd, regs);  // Sim_Step
    gp4::call_regs(0x0044552d, regs);  // NetLink_CalcCarSyncChecksum
    r->eflags = regs.eflags;
}
GP4_IMPL(0x0040f98c, NetLinkStep_CarsTickAndChecksum, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x40fa3b+0x4362cd+0x44552d")
