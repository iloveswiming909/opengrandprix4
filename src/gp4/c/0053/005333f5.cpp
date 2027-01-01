#include <gp4/gp4.h>
#include <gp4/flags.h>

// Shows the final qualifying results: sorts the entries by best lap, then runs the menu 0x0084d428.
// FUNCTION: GP4 0x005333f5
void __cdecl Menu_Op62_RunQualifyingEndMenu(gp4::Regs* r)
{
    gp4::call_regs(0x00548b68, *r);  // Results_SortEntriesByQualiBestLap
    gp4::call_regs(0x00548e9a, *r);  // Results_SetNumQualiRows
    r->eax = 0x318;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
    r->esi = 0x0084d428;
    gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
}
GP4_IMPL(0x005333f5, Menu_Op62_RunQualifyingEndMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+neg22_00520023+sort_00548b68+drv_005117d3+tabs_0043ced2+scan_00548e9a; model=0x53c8af")
