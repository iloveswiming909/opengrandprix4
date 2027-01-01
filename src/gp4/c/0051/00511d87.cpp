#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kResumeStage = 0x007c2e70;     // g_wGameFlow_ResumeStageFromSave
static const uint32_t kDistance = 0x007ad8a2;        // g_wRaceDistancePercent
static const uint32_t kSavedDistance = 0x007ad634;   // g_wQuickRace_SavedRaceDistancePercent
static const uint32_t kQuickRaceActive = 0x007c2e74; // g_bQuickRace_SetupActive
static const uint32_t kQualiSessions = 0x007c2e7f;   // g_nQualiSessionsCompleted
enum { kSessionRace = 0x80, kLapLimit = 120, kLoadFailed = 0x8000 };
enum { kOpLoadTrack = 0x0c, kOpTrackChoice = 0x59, kOpResults = 0x5c, kOpPodium = 0x7f };

static __declspec(noinline) void Command(gp4::Regs* r, uint32_t opcode)
{
    r->eax = (r->eax & 0xffff0000u) | opcode;
    gp4::call_regs(0x00531f9c, *r);  // DispatchCommand_ByOpcodeTable
}

// Chooses and loads the track and puts the cars on the grid. Returns false when the player goes back or the track cannot be
// loaded.
static bool PrepareRace(gp4::Regs* r)
{
    GP4_GLOBAL(uint8_t, kQuickRaceActive) = 0x80;
    GP4_GLOBAL(uint16_t, kSavedDistance) = GP4_GLOBAL(uint16_t, kDistance);
    GP4_GLOBAL(uint16_t, kDistance) = GP4_GLOBAL(uint8_t, 0x007ab75c);  // g_bRaceOpt_QuickRaceDistancePercent
    GP4_GLOBAL(uint16_t, kResumeStage) = 0;
    GP4_GLOBAL(uint8_t, 0x007c2e90) = 0x80;  // g_bLeaveMenus_UseRaceTexts
    if (GP4_GLOBAL(uint8_t, 0x007a8e0f) == 0) {  // g_bGameFlow_MainMenuReached
        Command(r, kOpTrackChoice);
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(r->eax, 1u));
        if (r->eax == 1) return false;
    }
    Command(r, kOpLoadTrack);
    const uint16_t failed = GP4_GLOBAL(uint16_t, 0x007a93e4) & kLoadFailed;  // g_wMenuOp_ResultFlags
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic16(failed));
    if (failed) return false;
    GP4_GLOBAL(uint8_t, kQualiSessions) = 0;
    gp4::call_regs(0x00511023, *r);  // GameFlow_PrepareRaceSessionBetweenStubs
    gp4::call_regs(0x0051103b, *r);  // GameFlow_InitEventTablesUnlessResumed
    GP4_GLOBAL(uint8_t, kQualiSessions) = 0;
    gp4::call_regs(0x00410990, *r);  // Race_CalcTotalLapsFromDistancePercent
    GP4_GLOBAL(uint32_t, 0x007c2e98) = kLapLimit;  // g_nSession_LapLimitPerCar
    GP4_GLOBAL(uint16_t, 0x007c2ea0) = kLapLimit;  // g_wSession_TimeLimitMinutes
    GP4_GLOBAL(uint8_t, 0x007c2ea9) = kSessionRace;  // sessionType
    gp4::call_regs(0x00522967, *r);  // Grid_BuildStartOrderWithoutQualifying
    gp4::call_regs(0x00522af6, *r);  // Grid_CountHumansAndDropBeyondSlot22
    gp4::call_regs(0x00522d39, *r);  // QuickRace_PlaceHumansAtChosenGridPositions
    gp4::call_regs(0x00522bdf, *r);  // Grid_StoreOrderAsStartGrid
    gp4::call_regs(0x00522b58, *r);  // Field_LoadFromStartGrid
    gp4::call_regs(0x0051d0d7, *r);  // TexLoad_LoadRainMapAndSetFailFlag
    gp4::call_regs(0x0043bdf3, *r);  // Session_PrepareSetupsBeforeWarmupOrRace
    return true;
}

// The podium screen when a player of this machine finished in the first three, and the results.
static void ShowResults(gp4::Regs* r)
{
    gp4::call_regs(0x00520023, *r);  // RaceOpt_IsPlayerCarsOnlyWithTwoHumans_CF
    if (!(r->eflags & gp4::flags::CF)) {
        gp4::call_regs(0x00522da0, *r);  // Entry_CountHumans_RetEAXlocal_EDXremote
        if (r->eax <= 1 && r->edx <= 1) {
            const int8_t* order = GP4_ARRAY(const int8_t, 0x007c31dc);  // g_abRace_ResultOrder_22: negative = a player
            const uint32_t place = order[0] < 0 ? 1 : order[1] < 0 ? 2 : order[2] < 0 ? 3 : 0;
            if (place != 0) {
                r->ebx = place;
                Command(r, kOpPodium);
            }
        }
    }
    Command(r, kOpResults);
}

// The quick race: choice of the track, the race and its results. A saved game goes on in the race itself. The registers are
// kept (pushal/popal).
// FUNCTION: GP4 0x00511d87
void __cdecl GameFlow_RunQuickRace(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    GP4_GLOBAL(uint8_t, 0x007c2e8c) = 0;  // g_bGameFlow_IsChampionship_NoReader
    if (GP4_GLOBAL(uint16_t, kResumeStage) != 0 || PrepareRace(&regs)) {
        gp4::call_regs(0x005112af, regs);  // Session_RunWithPauseMenus_CF
        const uint32_t flags = regs.eflags;
        gp4::call_regs(0x005117d3, regs);  // Session_CleanUpAfterSession
        regs.eflags = flags;
        if (!(flags & gp4::flags::CF)) {
            const uint8_t left = GP4_GLOBAL(uint8_t, 0x007c2eab) & 0x80;  // g_bSession_LeftViaPauseMenu
            regs.eflags = gp4::flags::merge(regs.eflags, gp4::flags::logic8(left));
            if (!left) ShowResults(&regs);
        }
    }
    GP4_GLOBAL(uint16_t, kDistance) = GP4_GLOBAL(uint16_t, kSavedDistance);
    GP4_GLOBAL(uint8_t, kQuickRaceActive) = 0;
    r->eflags = regs.eflags;
}
GP4_IMPL(0x00511d87, GameFlow_RunQuickRace, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x5331fb+0x532360+0x511023+0x51103b+0x410990+0x522967+0x522af6+0x522d39+0x522bdf+0x522b58+0x51d0d7+0x43bdf3+0x5112af+0x5117d3+0x520023+0x522da0+0x533777+0x533283; gfields={0x007c2e70:u16{=0,0,0,0,1,5}, 0x007a8e0f:u8{=0,0xff}, 0x007ab75c:u8, 0x007ad8a2:u16, 0x007ad634:u16}")
