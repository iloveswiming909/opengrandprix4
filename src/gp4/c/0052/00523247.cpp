#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kView = 0x00645950;  // currentView

static __declspec(noinline) void LoadView(gp4::Regs* r)
{
    gp4::call_regs(0x0051006c, *r);  // ViewCtx_LoadSlotToLive_CF
}

static void RunView(gp4::Regs* r)
{
    r->eax = GP4_GLOBAL(uint32_t, kView);
    LoadView(r);
    gp4::call_regs(0x00524ef2, *r);  // View_ReapplyForCurrentMode
    gp4::call_regs(0x00524568, *r);  // View_UpdatePerFrame_KeysAndRequests
    gp4::call_regs(0x005249bb, *r);  // View_RunOneShotIfViewChanged
    gp4::call_regs(0x0052718b, *r);  // View_UpdateCameraAndLightVectors
    GP4_GLOBAL(uint32_t, 0x0073d1c0) = 0xffffffff;  // g_dwTyreMarks_MainWindowCentreSegPtr
    GP4_GLOBAL(uint32_t, 0x0073d1c4) = 0xffffffff;  // g_dwTyreMarks_PitWindowCentrePos
    gp4::call_regs(0x0050f609, *r);  // TyreMarks_UpdateWindowsOrRefresh_PerView
    gp4::call_regs(0x00551732, *r);
    r->eax = GP4_GLOBAL(uint32_t, kView);
    gp4::call_regs(0x00510309, *r);  // ViewCtx_StoreLiveToSlot
}

// Is there another view after the one that has just run? A second view on the screen counts as view 2.
static bool HasView(int view)
{
    if (GP4_GLOBAL(uint32_t, 0x00a53ad0) != 0 && view <= 2) {  // g_dwView_SecondViewActive
        return true;
    }
    return view <= GP4_GLOBAL(int32_t, 0x0064594c);  // g_nView_Count
}

// Runs every view once and draws the first frame after a pause.
// FUNCTION: GP4 0x00523247
void __cdecl Session_RunAllViewsAndRenderFirstFrame(gp4::Regs* r)
{
    GP4_GLOBAL(uint32_t, kView) = 1;
    do {
        RunView(r);
        ++GP4_GLOBAL(uint32_t, kView);
        r->eax = GP4_GLOBAL(uint32_t, kView);
    } while (HasView(static_cast<int>(r->eax)));
    GP4_GLOBAL(uint32_t, kView) = 1;
    r->eax = 1;
    LoadView(r);
    gp4::call_regs(0x0055176b, *r);  // Frame_RenderRaceFrameAndRain
    gp4::call_regs(0x005235a2, *r);  // Hud_UpdateOverlaysPerFrame
    if (GP4_GLOBAL(uint8_t, 0x007c2e82) != 0xff         // g_bSave_IsReplayOnlyFile
        && GP4_GLOBAL(uint8_t, 0x0088fdd6) != 0xff) {  // g_bSession_IsResumedEntry
        gp4::call_regs(0x00521229, *r);                 // Frame_PaceAndPresent
    }
    gp4::call_regs(0x00520007, *r);  // Replay_SelectPauseKeyByGearControls
    gp4::call_regs(0x005212a5, *r);  // Sound_StopAllAndResume
}
GP4_IMPL(0x00523247, Session_RunAllViewsAndRenderFirstFrame, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x524ef2+0x524568+0x5249bb+0x52718b+0x50f609+0x551732+0x55176b+0x5235a2+0x521229+0x5212a5; gfields={0x00a53ad0:u32{=0,0,1}, 0x0064594c:u32{=1,1,2,3}, 0x007c2e82:u8{=0,0,0xff}, 0x0088fdd6:u8{=0,0,0xff}}")
