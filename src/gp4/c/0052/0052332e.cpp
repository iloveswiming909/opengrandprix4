#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kPaused = 0x00679b4e;  // g_bSession_PausedFlag

// The registers are kept (pushal/popal).
static __declspec(noinline) void ResetSceneScripts(gp4::Regs* r)
{
    gp4::Regs saved = *r;
    gp4::call_regs(0x004e5050, saved);
    r->eflags = saved.eflags;
}

// A linked race goes on without the player's car only while both cars stand in their garages.
static bool StaysPaused()
{
    return GP4_GLOBAL(uint8_t, 0x007aafd4) != 0                                                      // driverStatusEnabled
           && (GP4_GLOBAL(uint8_t, 0x008914e3) & GP4_GLOBAL(uint8_t, 0x007a90fc)) != 0xff            // in the garages
           && GP4_GLOBAL(uint32_t, 0x0066d828) != 0 && GP4_GLOBAL(uint32_t, 0x0066d820) != 0;  // player's car
}

// Goes on with a session after the menu of the pit garage.
// FUNCTION: GP4 0x0052332e
void __cdecl Session_ResumeAfterPitGarageMenu(gp4::Regs* r)
{
    gp4::call_regs(0x005204d0, *r);  // ReplayData_ClearPeriodicSnapsAndInputRing
    gp4::call_regs(0x0050ea5b, *r);  // TyreMarks_RebuildAllSegRecordsAndResetWindows
    gp4::call_regs(0x00521d6f, *r);  // PitLcd_ReturnToParentScreen
    gp4::call_regs(0x00410abf, *r);  // CarSetup_ReapplyPlayerCarsAfterGarage
    if (StaysPaused()) {
        GP4_GLOBAL(uint16_t, kPaused) = 0xffff;
    } else {
        GP4_GLOBAL(uint16_t, kPaused) = 0;
        gp4::call_regs(0x00524ef2, *r);  // View_ReapplyForCurrentMode
        gp4::call_regs(0x00520007, *r);  // Replay_SelectPauseKeyByGearControls
        gp4::call_regs(0x005212a5, *r);  // Sound_StopAllAndResume
    }
    ResetSceneScripts(r);
    gp4::call_regs(0x00523247, *r);  // Session_RunAllViewsAndRenderFirstFrame
}
GP4_IMPL(0x0052332e, Session_ResumeAfterPitGarageMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+rows_00520584+fill_005204d0+links_00521d6f; model=0x50ea5b+0x410abf+0x524ef2+0x5212a5+0x4e5050+0x523247; gfields={0x007aafd4:u8{=0,0xff,0xff,0xff}, 0x008914e3:u8{=0,0xff,0xff}, 0x007a90fc:u8{=0,0xff,0xff}, 0x0066d828:u32{=0,1,1,1}, 0x0066d820:u32{=0,1,1,1}}")
