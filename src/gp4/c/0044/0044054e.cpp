#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kReferenceCar = 0x0066fef0;  // carDynamicDataArray
enum { kTwoSegments = 0x2c0, kCarLateral = 0x18, kCarSegOffset = 0xc };

// Puts a reference car on the third segment of the track and builds its tables of acceleration and braking against speed.
// FUNCTION: GP4 0x0044054e
void __cdecl CarPerfTab_ResetRefCarAndBuildAll(gp4::Regs* r)
{
    r->edi = GP4_GLOBAL(uint32_t, 0x00891504) + kTwoSegments;  // g_dwTrackSeg_MainFirstSegPtr
    r->esi = kReferenceCar;
    GP4_GLOBAL(uint32_t, 0x0066d820) = 0;  // playerDynamicData
    gp4::call_regs(0x00409162, *r);  // Car_ClearAndSetDefaults
    r->eax = 0;
    r->ecx = 0;
    r->edx = 0;
    gp4::call_regs(0x004094e3, *r);  // Car_PlaceOnSegAndInitTrackState_ESI_EDI
    gp4::call_regs(0x0044109d, *r);  // CarPerfTab_PrepareRefCar0_RetESI
    GP4_FIELD(uint16_t, r->esi, kCarLateral) = 0;
    GP4_FIELD(uint32_t, r->esi, kCarSegOffset) = 0;
    gp4::call_regs(0x004405a4, *r);  // CarPerfTab_BuildAccelTable_FullThrottle
    gp4::call_regs(0x004407d3, *r);  // CarPerfTab_BuildDecelTable_Braking
    gp4::call_regs(0x0044099f, *r);  // CarPerfTab_BuildDecelTable_Coasting
}
GP4_IMPL(0x0044054e, CarPerfTab_ResetRefCarAndBuildAll, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x409162+0x4094e3+0x44109d+0x4405a4+0x4407d3+0x44099f; gfields={0x00891504:u32{=0x008943a0,0x00895000}}")
