#include <gp4/gp4.h>
#include <gp4/flags.h>

// Updates the camera of the view and the light vectors that depend on it.
// FUNCTION: GP4 0x0052718b
void __cdecl View_UpdateCameraAndLightVectors(gp4::Regs* r)
{
    const uint32_t ebp = r->ebp;
    gp4::call_regs(0x005270f5, *r);  // View_UpdateCameraForViewMode
    gp4::call_regs(0x0050adac, *r);  // Light_CalcSunDirVector
    gp4::call_regs(0x0050ae8a, *r);  // Light_CalcToCameraDirVector
    gp4::call_regs(0x0050b974, *r);  // Light_CalcHalfVector_NoReader
    gp4::call_regs(0x0050af6e, *r);  // Light_CalcSunDirInViewSpace_NoReader
    r->ebp = ebp;
}
GP4_IMPL(0x0052718b, View_UpdateCameraAndLightVectors, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x5270f5+0x50adac+0x50ae8a+0x50b974+0x50af6e")
