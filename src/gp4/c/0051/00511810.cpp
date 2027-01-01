#include <gp4/gp4.h>
#include <gp4/flags.h>

// ---------------------------------------------------------------- the race weekend, shared with 0x005118b5
// The sessions of the weekend are one piece of code with two entries: 0x00511810 resumes a saved session,
// 0x005118b5 starts the session chosen in the weekend menu.

#define g_abTiming_BestLapOrder          GP4_ARRAY(uint8_t, 0x00675958)   // driver codes, bit 7 = human
#define g_dwOptionsMenu_EnabledItemMask  GP4_GLOBAL(uint32_t, 0x007a9100)
#define g_bSession_AbortToMainMenu       GP4_GLOBAL(uint8_t, 0x007a93b6)
#define g_bSession_LinkLostSeen          GP4_GLOBAL(uint8_t, 0x007a93bc)
#define g_wRaceOpt_QualiMinutes          GP4_GLOBAL(uint16_t, 0x007ad8a4)
#define g_wRaceOpt_FriPractiseMinutes    GP4_GLOBAL(uint16_t, 0x007ad8a6)
#define g_wRaceOpt_SatPractiseMinutes    GP4_GLOBAL(uint16_t, 0x007ad8a8)
#define g_wRaceOpt_WarmupMinutes         GP4_GLOBAL(uint16_t, 0x007ad8aa)
#define g_bPreSessionMenu_NotCancelled   GP4_GLOBAL(uint8_t, 0x007ad8ae)
#define g_wGameFlow_ResumeStageFromSave  GP4_GLOBAL(uint16_t, 0x007c2e70)
#define g_nQualiSessionsCompleted        GP4_GLOBAL(uint8_t, 0x007c2e7f)
#define g_nSession_LapLimitPerCar        GP4_GLOBAL(uint32_t, 0x007c2e98)
#define g_wSession_TimeLimitMinutes      GP4_GLOBAL(uint16_t, 0x007c2ea0)
#define g_bWeekend_EndedWithoutResult    GP4_GLOBAL(uint8_t, 0x007c2ea2)
#define g_bWeekend_SessionsAllowedMask   GP4_GLOBAL(uint8_t, 0x007c2ea4)
#define g_bWeekend_InWeekendMenu         GP4_GLOBAL(uint8_t, 0x007c2ea5)
#define g_bWeekend_QualiSkipConfirmed    GP4_GLOBAL(uint8_t, 0x007c2ea6)
#define sessionType                      GP4_GLOBAL(uint8_t, 0x007c2ea9)
#define g_bSession_LeftViaPauseMenu      GP4_GLOBAL(uint8_t, 0x007c2eab)
#define g_bSession_ExitReasonBits        GP4_GLOBAL(uint8_t, 0x007c2ead)
#define g_bSession_StartedFlag           GP4_GLOBAL(uint8_t, 0x007c2eae)
#define g_abRace_ResultOrder             GP4_ARRAY(uint8_t, 0x007c31dc)   // driver codes, bit 7 = human

enum SessionType : uint8_t {
    kFridayPractice = 1,
    kWarmup = 2,
    kSaturdayPractice = 3,
    kQualifying = 0x44,
    kRace = 0x80,
};

enum MenuOpcode : uint16_t {
    kOpStartingGrid = 0x0d,
    kOpNoQualifyingWarning = 0x27,   // 0 = go on
    kOpQualifyingResults = 0x2f,
    kOpQualifyingEndMenu = 0x62,     // 0 = show the results
    kOpPolePositionScreen = 0x81,
};

// Bits of g_bWeekend_SessionsAllowedMask: a finished session locks itself and the ones before it.
enum : uint8_t {
    kAllowedAfterFriday = 0xfe,
    kAllowedAfterSaturday = 0xfc,
    kAllowedAfterQualifying = 0xf8,
    kAllowedAfterWarmup = 0xf0,
    kQualifyingAllowed = 0x04,
};

enum : uint32_t { kNoOptionsMenuLocks = 0xfffffff3u };
enum : uint8_t { kHuman = 0x80, kSessionOver = 0x20, kLeftSession = 0x80 };

// What follows a session: the weekend menu, the main menu, or nothing (the race has run its own ending).
enum class Next { WeekendMenu, MainMenu, Finished };

static void call(gp4::Regs& r, uint32_t routine) {
    gp4::call_regs(routine, r);
}

static bool callForCarry(gp4::Regs& r, uint32_t routine) {
    gp4::call_regs(routine, r);
    return (r.eflags & gp4::flags::CF) != 0u;
}

// DispatchCommand_ByOpcodeTable: runs a menu command and returns its result.
static uint32_t runMenuCommand(gp4::Regs& r, MenuOpcode opcode) {
    r.eax = (r.eax & 0xffff0000u) | opcode;
    gp4::call_regs(0x00531f9c, r);
    return r.eax;
}

static bool resumingSavedSession() {
    return g_wGameFlow_ResumeStageFromSave != 0u;
}

static void setSessionLimits(SessionType type, uint32_t laps, uint16_t minutes) {
    g_bSession_StartedFlag = 0u;
    g_nSession_LapLimitPerCar = laps;
    g_wSession_TimeLimitMinutes = minutes;
    sessionType = type;
}

// Session_RunWithPauseMenus_CF; true: the session was abandoned.
static bool runSession(gp4::Regs& r) {
    return callForCarry(r, 0x005112af);
}

static void cleanUpAfterSession(gp4::Regs& r) {
    call(r, 0x005117d3);
}

static Next lockFinishedSessions(uint8_t stillAllowed) {
    if (g_bSession_StartedFlag != 0u) {
        g_bWeekend_SessionsAllowedMask &= stillAllowed;
    }
    return g_bSession_AbortToMainMenu == 0xffu ? Next::MainMenu : Next::WeekendMenu;
}

static void prepareTimedSession(gp4::Regs& r) {
    call(r, 0x00520054);   // Field_BuildCarListFromEntries
    call(r, 0x0051d0d7);   // TexLoad_LoadRainMapAndSetFailFlag
}

static Next runFreePractice(gp4::Regs& r, SessionType type, const uint16_t& minutes, uint8_t stillAllowed) {
    if (!resumingSavedSession()) {
        setSessionLimits(type, 23u, minutes);
        prepareTimedSession(r);
        call(r, 0x0043bd97);   // Session_PrepareSetupsBeforePracticeOrQuali
    }
    // The original tests bit 5 of g_bSession_ExitReasonBits here when the carry is clear, with nothing to do.
    runSession(r);
    cleanUpAfterSession(r);
    return lockFinishedSessions(stillAllowed);
}

static void showQualifyingResults(gp4::Regs& r) {
    const bool severalHumans = callForCarry(r, 0x00520023)    // RaceOpt_IsPlayerCarsOnlyWithTwoHumans_CF
                            || callForCarry(r, 0x00522941);   // Entry_HasAtLeastTwoHumans_CF
    if (!severalHumans && (g_abTiming_BestLapOrder[0] & kHuman) != 0u) {
        runMenuCommand(r, kOpPolePositionScreen);
    }
    while (runMenuCommand(r, kOpQualifyingEndMenu) == 0u) {
        call(r, 0x00522c52);   // Timing_SaveBestLapsToQualiCopy
        runMenuCommand(r, kOpQualifyingResults);
    }
}

static Next runQualifying(gp4::Regs& r) {
    if (!resumingSavedSession()) {
        setSessionLimits(kQualifying, 12u, g_wRaceOpt_QualiMinutes);
        prepareTimedSession(r);
        call(r, 0x0043bd97);   // Session_PrepareSetupsBeforePracticeOrQuali
    }
    if (!runSession(r)) {
        call(r, 0x00522c52);   // Timing_SaveBestLapsToQualiCopy
        if ((g_bSession_LeftViaPauseMenu & kLeftSession) == 0u) {
            ++g_nQualiSessionsCompleted;
            if ((g_bSession_ExitReasonBits & kSessionOver) != 0u) {
                showQualifyingResults(r);
            }
        }
    }
    cleanUpAfterSession(r);
    if (g_bSession_AbortToMainMenu != 0xffu) {
        call(r, 0x0052283a);   // Timing_RestoreBestLapsFromQualiCopy
        call(r, 0x00522af6);   // Grid_CountHumansAndDropBeyondSlot22
        call(r, 0x00522bdf);   // Grid_StoreOrderAsStartGrid
    }
    return lockFinishedSessions(kAllowedAfterQualifying);
}

// A session after qualifying while qualifying is still open: ask once whether to go without it.
static bool confirmSkippingQualifying(gp4::Regs& r) {
    if ((g_bWeekend_SessionsAllowedMask & kQualifyingAllowed) != 0u
        && runMenuCommand(r, kOpNoQualifyingWarning) != 0u) {
        return false;
    }
    g_bWeekend_QualiSkipConfirmed = 0x80u;
    return true;
}

static Next runWarmup(gp4::Regs& r) {
    if (!resumingSavedSession() && !confirmSkippingQualifying(r)) {
        return Next::WeekendMenu;
    }
    if (!resumingSavedSession()) {
        setSessionLimits(kWarmup, 120u, g_wRaceOpt_WarmupMinutes);
        prepareTimedSession(r);
        call(r, 0x0043bdf3);   // Session_PrepareSetupsBeforeWarmupOrRace
    }
    // As in free practice: the original tests g_bSession_ExitReasonBits here without using it.
    runSession(r);
    cleanUpAfterSession(r);
    return lockFinishedSessions(kAllowedAfterWarmup);
}

// Looks for the only human player on the podium; ebx = the place reached (1..3).
static bool findHumanOnPodium(gp4::Regs& r) {
    for (r.ebx = 1u; ; ++r.ebx) {
        if ((g_abRace_ResultOrder[r.ebx - 1u] & kHuman) != 0u) {
            return true;
        }
        if (r.ebx == 3u) {
            return false;
        }
    }
}

static bool atMostOneHumanPerMachine(gp4::Regs& r) {
    call(r, 0x00522da0);   // Entry_CountHumans_RetEAXlocal_EDXremote
    return r.eax <= 1u && r.edx <= 1u;
}

static Next runRace(gp4::Regs& r) {
    if (!resumingSavedSession()) {
        if (g_bWeekend_QualiSkipConfirmed == 0u && !confirmSkippingQualifying(r)) {
            return Next::WeekendMenu;
        }
        if (g_nQualiSessionsCompleted != 1u) {
            call(r, 0x00522967);   // Grid_BuildStartOrderWithoutQualifying
            call(r, 0x00522af6);   // Grid_CountHumansAndDropBeyondSlot22
            call(r, 0x00522bdf);   // Grid_StoreOrderAsStartGrid
        }
        runMenuCommand(r, kOpStartingGrid);
    }
    if (!resumingSavedSession()) {
        setSessionLimits(kRace, 10000u, 120u);
        call(r, 0x00522b58);   // Field_LoadFromStartGrid
        call(r, 0x0051d0d7);   // TexLoad_LoadRainMapAndSetFailFlag
        call(r, 0x0043bdf3);   // Session_PrepareSetupsBeforeWarmupOrRace
    }
    const bool abandoned = runSession(r);
    cleanUpAfterSession(r);

    if (!abandoned && (g_bSession_LeftViaPauseMenu & kLeftSession) == 0u
        && !callForCarry(r, 0x00520023)   // RaceOpt_IsPlayerCarsOnlyWithTwoHumans_CF
        && atMostOneHumanPerMachine(r)) {
        if (findHumanOnPodium(r)) {
            call(r, 0x00511d2a);   // the podium screen, then the end of the race weekend
            return Next::Finished;
        }
    }
    call(r, 0x00511d33);   // the end of the race weekend
    return Next::Finished;
}

static bool runSessionOfType(gp4::Regs& r, uint8_t type, Next& next) {
    switch (type) {
    case kRace:
        next = runRace(r);
        return true;
    case kQualifying:
        next = runQualifying(r);
        return true;
    case kFridayPractice:
        next = runFreePractice(r, kFridayPractice, g_wRaceOpt_FriPractiseMinutes, kAllowedAfterFriday);
        return true;
    case kSaturdayPractice:
        next = runFreePractice(r, kSaturdayPractice, g_wRaceOpt_SatPractiseMinutes, kAllowedAfterSaturday);
        return true;
    case kWarmup:
        next = runWarmup(r);
        return true;
    }
    return false;
}
// ---------------------------------------------------------------- end of the shared part

static void startNewWeekend(gp4::Regs& r) {
    g_bWeekend_SessionsAllowedMask = 0xffu;
    g_nQualiSessionsCompleted = 0u;
    call(r, 0x00522c2e);   // Quali_ClearSavedTimeTables
    call(r, 0x00410990);   // Race_CalcTotalLapsFromDistancePercent
    g_bPreSessionMenu_NotCancelled = 0xffu;
    g_bWeekend_QualiSkipConfirmed = 0u;
}

// Runs a race weekend: goes on with the session of a loaded game, or starts a new weekend, and then hands
// over to the weekend menu loop (0x005118b5), which runs until the weekend ends. CF = 1: back to the main menu.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00511810
void __cdecl GameFlow_RunRaceWeekend_CF(gp4::Regs* regs) {
    gp4::Regs& r = *regs;
    g_dwOptionsMenu_EnabledItemMask = kNoOptionsMenuLocks;
    g_bWeekend_EndedWithoutResult = 0u;
    g_bSession_LinkLostSeen = 0u;
    const uint8_t savedInWeekendMenu = g_bWeekend_InWeekendMenu;
    g_bWeekend_InWeekendMenu = 0u;
    r.eax = (r.eax & 0xffffff00u) | savedInWeekendMenu;

    Next next = Next::WeekendMenu;
    if (resumingSavedSession() && savedInWeekendMenu == 0xffu) {
        g_wGameFlow_ResumeStageFromSave = 0u;
    } else if (!resumingSavedSession() || !runSessionOfType(r, sessionType, next)) {
        startNewWeekend(r);
    }

    if (next == Next::WeekendMenu) {
        call(r, 0x005118b5);   // the weekend menu loop
    } else if (next == Next::MainMenu) {
        call(r, 0x00511d75);   // clears the menu and resume state, CF = 1
    }
}
GP4_IMPL(0x00511810, GameFlow_RunRaceWeekend_CF, "regs(eax:u32, ecx:u32) -> (eax, cf); globals=fuzz:i32+layout=neg22_00520023+sort_00548b68+scan_00548e9a+walk_00522af6+codes_0043ba12; gfields={0x007c2e70:u16{=0,1,2,5,1,1,1,1}, 0x007c2ea9:u8{=0,1,2,3,1,2,3,0x44,0x44,0x44,0x44,0x80,0x80,0x80,0x80}, 0x007c2ea5:u8{=0,0,0,0,0xff}, 0x007a93b6:u8{=0}, 0x007c2eae:u8{=0,0xff}, 0x0066fe38:u8{=0}}; wall=3600; model=0x5112af+0x5118b5+0x528623+0x5489d7+0x53c8af")
