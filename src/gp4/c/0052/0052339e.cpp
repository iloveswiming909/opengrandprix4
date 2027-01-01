#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kExitToGarage = 0x80 };
static const uint32_t kExitReason = 0x007c2ead;   // g_bSession_ExitReasonBits
static const uint32_t kResumeStage = 0x007c2e70;  // g_wGameFlow_ResumeStageFromSave

static __declspec(noinline) void UpdateTeamFlag(gp4::Regs* r)
{
    gp4::Regs saved = *r;  // pushal/popal
    gp4::call_regs(0x0048caf0, saved);
    r->eflags = saved.eflags;
}

static __declspec(noinline) void ResetScene(gp4::Regs* r)
{
    gp4::Regs saved = *r;  // pushal/popal
    gp4::call_regs(0x004e50d0, saved);
    r->eflags = saved.eflags;
}

static void StartFresh(gp4::Regs* r)
{
    gp4::call_regs(0x00523060, *r);  // Session_InitFreshStart
    r->eax = 1;
    gp4::call_regs(0x00510309, *r);  // ViewCtx_StoreLiveToSlot
    ResetScene(r);
    gp4::call_regs(0x004085f9, *r);  // NetSync_ResetIfSessionState2
}

// Goes on with a session that was interrupted. Returns false when it has to start from the beginning.
static bool Resume(gp4::Regs* r)
{
    if (GP4_GLOBAL(uint8_t, 0x007c2eae) == 0) {  // g_bSession_StartedFlag
        return false;
    }
    const uint8_t exitReason = GP4_GLOBAL(uint8_t, kExitReason);
    GP4_GLOBAL(uint8_t, kExitReason) = 0;
    if (GP4_GLOBAL(uint16_t, kResumeStage) == 0) {
        if ((exitReason & kExitToGarage) == 0) {
            return false;
        }
        gp4::call_regs(0x0052332e, *r);  // Session_ResumeAfterPitGarageMenu
        return true;
    }
    GP4_GLOBAL(uint16_t, kResumeStage) = 0;
    if (GP4_GLOBAL(uint8_t, 0x0088f635) == 0) {  // g_bSession_ResumeFromLoadedSave
        gp4::call_regs(0x00523202, *r);          // Session_ResumeAfterEscMenu
        return true;
    }
    GP4_GLOBAL(uint8_t, 0x007ad88e) = 0;  // g_bTvDirector_EnabledFlags
    if (GP4_GLOBAL(uint8_t, 0x007aafd4) != 0 && GP4_GLOBAL(uint8_t, 0x007c2e91) == 0xff) {  // driverStatusEnabled
        return false;
    }
    gp4::call_regs(0x005231b7, *r);  // Session_ResumeLoadedSavegame
    return true;
}

// Enters the frame loop of a session: goes on after a menu or a loaded game, or starts from the beginning.
// FUNCTION: GP4 0x0052339e
void __cdecl Session_PrepareEntry_FreshOrResume(gp4::Regs* r)
{
    gp4::call_regs(0x00522f14, *r);  // Session_ResetFrameStateOnEntry
    if (!Resume(r)) {
        StartFresh(r);
    }
    UpdateTeamFlag(r);
}
GP4_IMPL(0x0052339e, Session_PrepareEntry_FreshOrResume, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x4e50d0+0x522f14+0x5231b7+0x523202+0x52332e+0x523060+0x4085f9+0x48caf0; gfields={0x007c2eae:u8{=0,0xff,0xff,0xff,0xff}, 0x007c2ead:u8{=0,0x80,0x80,0x7f}, 0x007c2e70:u16{=0,1,6}, 0x0088f635:u8{=0,0xff,0xff}, 0x007aafd4:u8{=0,0xff,0xff}, 0x007c2e91:u8{=0,0xff}}")
