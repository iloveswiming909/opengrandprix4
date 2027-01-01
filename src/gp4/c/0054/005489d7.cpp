#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kScrollList = 0x008222c8;  // g_anScrollList_QualiQuicklaps
static const uint32_t kNumRows = 0x00831a61;     // g_nResults_NumRows
enum { kNumCars = 22 };

// Gives the results of all cars to the 3D menu scene; the registers are kept (pushal/popal).
static __declspec(noinline) void ShowResults(gp4::Regs* r)
{
    gp4::Regs saved = *r;
    GP4_GLOBAL(uint32_t, kNumRows) = kNumCars;
    gp4::call_regs(0x004ff220, saved);
    GP4_GLOBAL(uint32_t, kNumRows) = 0;
    r->eflags = saved.eflags;
}

// Results screen of a qualifying session, a scrolling list. Returns the menu result in eax.
// FUNCTION: GP4 0x005489d7
void __cdecl ResultsMenu_Op2F_QualifyingResults(gp4::Regs* r)
{
    r->eax = 0x2fa;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
    gp4::call_regs(0x00548b68, *r);  // Results_SortEntriesByQualiBestLap
    gp4::call_regs(0x00548e9a, *r);  // Results_SetNumQualiRows
    r->eax <<= 4;                    // 16 pixels a row
    GP4_GLOBAL(uint32_t, kScrollList + 4) = r->eax;
    GP4_GLOBAL(uint32_t, kScrollList) = 0;
    ShowResults(r);
    r->esi = 0x0084c330;             // g_abQualifyingResultsScreen_Def
    gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
}
GP4_IMPL(0x005489d7, ResultsMenu_Op2F_QualifyingResults, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+neg22_00520023+sort_00548b68+drv_005117d3+tabs_0043ced2+scan_00548e9a; model=0x4ff220+0x53c8af; gfields={0x007ad8b2:u8{=0,0xff}}")
