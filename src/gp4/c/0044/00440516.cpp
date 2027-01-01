#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kPrecomputing = 0x00622424;  // g_bCarPerfTab_PrecomputeActive
static const uint32_t kDriveCutTime = 0x00602fbc;  // g_nGearShift_DriveCutTime

// Builds the performance tables of the reference car, with gear changes that take no time.
// FUNCTION: GP4 0x00440516
void __cdecl CarPerfTab_PrecomputeInSimMode(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    GP4_GLOBAL(uint8_t, kPrecomputing) = 0x80;
    gp4::call_regs(0x00412772, regs);  // CarPhys_InitAllForSession
    const uint32_t driveCutTime = GP4_GLOBAL(uint32_t, kDriveCutTime);
    GP4_GLOBAL(uint32_t, kDriveCutTime) = 0;
    GP4_GLOBAL(uint8_t, 0x00622426) = 0;  // g_bCarPerfTab_UseHeavyVariant
    gp4::call_regs(0x0044054e, regs);  // CarPerfTab_ResetRefCarAndBuildAll
    GP4_GLOBAL(uint32_t, kDriveCutTime) = driveCutTime;
    GP4_GLOBAL(uint8_t, kPrecomputing) = 0;
    r->eflags = regs.eflags;
}
GP4_IMPL(0x00440516, CarPerfTab_PrecomputeInSimMode, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x412772+0x44054e; gfields={0x00602fbc:u32}")
