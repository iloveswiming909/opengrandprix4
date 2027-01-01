#include <gp4/gp4.h>
#include <gp4/flags.h>

// Moves the tyre mark windows of the main track and the pit lane with the current view. When neither needed a refresh of
// its own, the changed segments are drawn again.
// FUNCTION: GP4 0x0050f609
void __cdecl TyreMarks_UpdateWindowsOrRefresh_PerView(gp4::Regs* r)
{
    gp4::call_regs(0x0050edb6, *r);  // TyreMarks_SlideSlotWindowsForCurrentView
    const uint32_t main = (r->eax << 1) | (r->eflags & gp4::flags::CF);
    r->eax = main;
    gp4::call_regs(0x0050fa26, *r);  // TyreMarks_Pit_SlideSlotWindowsForCurrentView
    r->eax = (main << 1) | (r->eflags & gp4::flags::CF);
    const uint32_t refreshed = r->eax & 3;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(refreshed));
    if (refreshed == 0)
        gp4::call_regs(0x0050f626, *r);  // TyreMarks_RefreshDirtySegs_MainAndPit
}
GP4_IMPL(0x0050f609, TyreMarks_UpdateWindowsOrRefresh_PerView, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x50edb6+0x50fa26+0x50f626")
