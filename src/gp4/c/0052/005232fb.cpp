#include <gp4/gp4.h>
#include <gp4/flags.h>

// Updates view 1 and draws the frame after the replay position has changed.
// FUNCTION: GP4 0x005232fb
void __cdecl View_UpdateAndRenderView1AfterReplay(gp4::Regs* r)
{
    gp4::call_regs(0x00524568, *r);  // View_UpdatePerFrame_KeysAndRequests
    gp4::call_regs(0x005249bb, *r);  // View_RunOneShotIfViewChanged
    gp4::call_regs(0x0052718b, *r);  // View_UpdateCameraAndLightVectors
    gp4::call_regs(0x00552cd0, *r);  // Particles_UpdateAndSpawn_PerFrame
    gp4::call_regs(0x0050f609, *r);  // TyreMarks_UpdateWindowsOrRefresh_PerView
    gp4::call_regs(0x00551732, *r);
    r->eax = 1;
    gp4::call_regs(0x00510309, *r);  // ViewCtx_StoreLiveToSlot
    gp4::call_regs(0x0055176b, *r);  // Frame_RenderRaceFrameAndRain
    gp4::call_regs(0x005235a2, *r);  // Hud_UpdateOverlaysPerFrame
}
GP4_IMPL(0x005232fb, View_UpdateAndRenderView1AfterReplay, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x524568+0x5249bb+0x52718b+0x552cd0+0x50f609+0x551732+0x55176b+0x5235a2")
