#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kView = 0x00645950;  // currentView

static __declspec(noinline) bool LoadView(gp4::Regs* r)
{
    gp4::call_regs(0x0051006c, *r);  // ViewCtx_LoadSlotToLive_CF
    return (r->eflags & gp4::flags::CF) == 0;
}

static __declspec(noinline) void LoadFirstView(gp4::Regs* r)
{
    GP4_GLOBAL(uint32_t, kView) = 1;
    r->eax = 1;
    gp4::call_regs(0x0051006c, *r);
}

static __declspec(noinline) void UpdateMessages(gp4::Regs* r)
{
    gp4::call_regs(0x00517393, *r);  // HudMsg_UpdateViaCppBridge_Thunk
}

// Is there another view after the one that has just run? A second view on the screen counts as view 2.
static bool HasView(int view)
{
    if (GP4_GLOBAL(uint32_t, 0x00a53ad0) != 0 && view <= 2) {  // g_dwView_SecondViewActive
        return true;
    }
    return view <= GP4_GLOBAL(int32_t, 0x0064594c);  // g_nView_Count
}

// One frame of a session or a replay: updates every view, then draws. Returns CF set when the replay skips the picture.
// FUNCTION: GP4 0x00523770
void __cdecl Replay_StepAllViewsAndRender_CF(gp4::Regs* r)
{
    GP4_GLOBAL(uint32_t, kView) = 1;
    do {
        r->eax = GP4_GLOBAL(uint32_t, kView);
        if (!LoadView(r)) {
            break;
        }
        gp4::call_regs(0x0051ae76, *r);  // Cockpit_AdjustViewAngleByPlusMinusKeys
        if (GP4_GLOBAL(uint8_t, 0x007aafd4) == 0) {  // driverStatusEnabled
            gp4::call_regs(0x00520c5b, *r);          // ReplaySnap_SaveOrRestorePeriodicAtNow
        }
        gp4::call_regs(0x00524568, *r);  // View_UpdatePerFrame_KeysAndRequests
        gp4::call_regs(0x005249bb, *r);  // View_RunOneShotIfViewChanged
        gp4::call_regs(0x0052718b, *r);  // View_UpdateCameraAndLightVectors
        if (GP4_GLOBAL(uint8_t, 0x007aafd4) != 0) {
            gp4::call_regs(0x005234b7, *r);  // View_LinkQualiPitWaitSkipsFrame_CF
            if (!(r->eflags & gp4::flags::CF)) {
                LoadFirstView(r);
                r->eflags &= ~gp4::flags::CF;
                return;
            }
        } else if (GP4_GLOBAL(uint32_t, kView) == 1) {
            gp4::call_regs(0x0052386c, *r);  // Replay_ShouldSkipFrameDisplay_CF
            if (r->eflags & gp4::flags::CF) {
                LoadFirstView(r);
                r->eflags |= gp4::flags::CF;
                return;
            }
        }
        gp4::call_regs(0x00552cd0, *r);  // Particles_UpdateAndSpawn_PerFrame
        gp4::call_regs(0x0050f609, *r);  // TyreMarks_UpdateWindowsOrRefresh_PerView
        gp4::call_regs(0x00551732, *r);
        r->eax = GP4_GLOBAL(uint32_t, kView);
        gp4::call_regs(0x00510309, *r);  // ViewCtx_StoreLiveToSlot
        ++GP4_GLOBAL(uint32_t, kView);
        r->eax = GP4_GLOBAL(uint32_t, kView);
    } while (HasView(static_cast<int>(r->eax)));
    LoadFirstView(r);
    UpdateMessages(r);
    gp4::call_regs(0x005235a2, *r);  // Hud_UpdateOverlaysPerFrame
    gp4::call_regs(0x0055176b, *r);  // Frame_RenderRaceFrameAndRain
    r->eflags &= ~gp4::flags::CF;
}
GP4_IMPL(0x00523770, Replay_StepAllViewsAndRender_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x51ae76+0x524568+0x5249bb+0x52718b+0x5234b7+0x552cd0+0x50f609+0x551732+0x517393+0x5235a2+0x55176b+0x520c5b+0x52386c; gfields={0x00853efc*3/4:u32{=0x0066fef0,0x0066fef0,0x0067030c,0x0066fef0,0}, 0x00a53ad0:u32{=0,0,1}, 0x0064594c:u32{=1,1,2,3}, 0x007aafd4:u8{=0,0xff}}")
