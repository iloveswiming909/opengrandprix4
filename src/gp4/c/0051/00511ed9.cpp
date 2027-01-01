#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kResumeStage = 0x007c2e70;  // g_wGameFlow_ResumeStageFromSave
static const uint32_t kQuickLapsMode = 0x007c2e75;  // quickLapsMode
static const uint32_t kMenuReached = 0x007a8e0f;    // g_bGameFlow_MainMenuReached
enum { kCmdLoadTrackFiles = 0x0c, kCmdAfterSession = 0x30, kCmdChooseTrack = 0x59, kBack = 1 };

static __declspec(noinline) void RunCommand(gp4::Regs* r, uint32_t opcode)
{
    r->eax = (r->eax & 0xffff0000u) | opcode;
    gp4::call_regs(0x00531f9c, *r);  // DispatchCommand_ByOpcodeTable
}

// Chooses the track and the drivers, then prepares the session. Returns false when the player goes back or the track files
// are missing.
static bool PrepareSession(gp4::Regs* r, bool chooseTrack)
{
    for (;;) {
        if (chooseTrack || GP4_GLOBAL(uint8_t, kMenuReached) == 0) {
            RunCommand(r, kCmdChooseTrack);
            if (r->eax == kBack) {
                return false;
            }
        }
        RunCommand(r, kCmdLoadTrackFiles);
        if (GP4_GLOBAL(uint16_t, 0x007a93e4) & 0x8000) {  // g_wMenuOp_ResultFlags
            return false;
        }
        if (GP4_GLOBAL(uint8_t, kMenuReached) != 0) {
            break;
        }
        gp4::call_regs(0x00511fcd, *r);  // Menu_RunQuicklapsDriverSelect
        if (r->eax != kBack) {
            break;
        }
        chooseTrack = false;
    }
    gp4::call_regs(0x00511023, *r);             // GameFlow_PrepareRaceSessionBetweenStubs
    gp4::call_regs(0x0051103b, *r);             // GameFlow_InitEventTablesUnlessResumed
    GP4_GLOBAL(uint8_t, 0x007c2e7f) = 0;        // g_nQualiSessionsCompleted
    GP4_GLOBAL(uint8_t, 0x007c2eae) = 0;        // g_bSession_StartedFlag
    GP4_GLOBAL(uint32_t, 0x007c2e98) = 10;      // g_nSession_LapLimitPerCar
    GP4_GLOBAL(uint16_t, 0x007c2ea0) = 0x4000;  // g_wSession_TimeLimitMinutes: no limit
    GP4_GLOBAL(uint8_t, 0x007c2ea9) = 0;        // sessionType: practice
    gp4::call_regs(0x00520054, *r);             // Field_BuildCarListFromEntries
    gp4::call_regs(0x0051d0d7, *r);             // TexLoad_LoadRainMapAndSetFailFlag
    gp4::call_regs(0x0043bd97, *r);             // Session_PrepareSetupsBeforePracticeOrQuali
    return true;
}

// Quick laps mode: chooses track and driver and runs the session until the player leaves, or goes on with a session from a
// saved game. The registers are kept (pushal/popal).
// FUNCTION: GP4 0x00511ed9
void __cdecl GameFlow_RunQuicklapsMode(gp4::Regs* r)
{
    GP4_GLOBAL(uint8_t, 0x007c2e8c) = 0;  // g_bGameFlow_IsChampionship_NoReader
    gp4::Regs regs = *r;
    bool ready = true;
    if (GP4_GLOBAL(uint16_t, kResumeStage) == 0) {
        GP4_GLOBAL(uint8_t, kQuickLapsMode) = 0xff;
        GP4_GLOBAL(uint16_t, kResumeStage) = 0;
        ready = PrepareSession(&regs, false);
    }
    while (ready) {
        gp4::call_regs(0x005112af, regs);  // Session_RunWithPauseMenus_CF
        const uint32_t sessionFlags = regs.eflags;
        gp4::call_regs(0x005117d3, regs);  // Session_CleanUpAfterSession
        if ((sessionFlags & gp4::flags::CF) || (GP4_GLOBAL(uint8_t, 0x007c2eab) & 0x80)) {  // g_bSession_LeftViaPauseMenu
            break;
        }
        RunCommand(&regs, kCmdAfterSession);
        if (regs.eax == 0) {
            break;
        }
        ready = PrepareSession(&regs, true);
    }
    GP4_GLOBAL(uint8_t, kQuickLapsMode) = 0;
}
GP4_IMPL(0x00511ed9, GameFlow_RunQuicklapsMode, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+state_0066d8c0; model=0x5331fb+0x532360+0x511fcd+0x511023+0x520054+0x51d0d7+0x43bd97+0x5112af+0x5117d3+0x532a19; gfields={0x007c2e70:u16{=0,0,0,1,7}, 0x007a8e0f:u8{=0,0,0xff}}")
