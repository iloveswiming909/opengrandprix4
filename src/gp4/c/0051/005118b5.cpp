#include <gp4/gp4.h>
#include <gp4/flags.h>

// ---------------------------------------------------------------- the race weekend, shared with 0x00511810
// The sessions of the weekend are one piece of code with two entries: 0x00511810 resumes a saved session,
// 0x005118b5 starts the session chosen in the weekend menu.

#define g_abTiming_BestLapOrder          GP4_ARRAY(uint8_t, 0x00675958)   // driver codes, bit 7 = human
#define g_dwOptionsMenu_EnabledItemMask  GP4_GLOBAL(uint32_t, 0x007a9100)
#define g_bSession_AbortToMainMenu       GP4_GLOBAL(uint8_t, 0x007a93b6)
#define g_wRaceOpt_QualiMinutes          GP4_GLOBAL(uint16_t, 0x007ad8a4)
#define g_wRaceOpt_FriPractiseMinutes    GP4_GLOBAL(uint16_t, 0x007ad8a6)
#define g_wRaceOpt_SatPractiseMinutes    GP4_GLOBAL(uint16_t, 0x007ad8a8)
#define g_wRaceOpt_WarmupMinutes         GP4_GLOBAL(uint16_t, 0x007ad8aa)
#define g_wGameFlow_ResumeStageFromSave  GP4_GLOBAL(uint16_t, 0x007c2e70)
#define g_nQualiSessionsCompleted        GP4_GLOBAL(uint8_t, 0x007c2e7f)
#define g_nSession_LapLimitPerCar        GP4_GLOBAL(uint32_t, 0x007c2e98)
#define g_wSession_TimeLimitMinutes      GP4_GLOBAL(uint16_t, 0x007c2ea0)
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
    kOpWeekendMenu = 0x5e,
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

static Next runSessionOfType(gp4::Regs& r, SessionType type) {
    switch (type) {
    case kFridayPractice:
        return runFreePractice(r, type, g_wRaceOpt_FriPractiseMinutes, kAllowedAfterFriday);
    case kSaturdayPractice:
        return runFreePractice(r, type, g_wRaceOpt_SatPractiseMinutes, kAllowedAfterSaturday);
    case kQualifying:
        return runQualifying(r);
    case kWarmup:
        return runWarmup(r);
    default:
        return runRace(r);
    }
}
// ---------------------------------------------------------------- end of the shared part

#define driverStatusEnabled              GP4_GLOBAL(uint8_t, 0x007aafd4)
#define g_bNetLink_LinkLostFlag          GP4_GLOBAL(uint8_t, 0x007aafd8)

enum WeekendMenuItem : uint32_t {
    kItemFridayPractice, kItemSaturdayPractice, kItemQualifying, kItemWarmup, kItemRace,
    kItemOptions, kItemViewTrack, kItemLeaveEvent,
};

// Shows the weekend menu; the result is the chosen item.
static uint32_t runWeekendMenu(gp4::Regs& r) {
    g_dwOptionsMenu_EnabledItemMask = kNoOptionsMenuLocks;
    r.ecx = (r.ecx & 0xffffff00u) | g_bWeekend_SessionsAllowedMask;
    g_bWeekend_InWeekendMenu = 0xffu;
    const uint32_t item = runMenuCommand(r, kOpWeekendMenu);
    g_bWeekend_InWeekendMenu = 0u;
    return item < kItemLeaveEvent ? item : static_cast<uint32_t>(kItemLeaveEvent);
}

// The weekend menu loop: runs the chosen session and comes back to the menu until the weekend ends.
// While the link partner is lost only the options and leaving the event work. CF = 1: back to the main menu.
// FUNCTION: GP4 0x005118b5
void __cdecl FUN_005118b5(gp4::Regs* regs) {
    gp4::Regs& r = *regs;
    static const SessionType kTypeOfItem[] = {kFridayPractice, kSaturdayPractice, kQualifying, kWarmup, kRace};

    Next next = Next::WeekendMenu;
    while (next == Next::WeekendMenu) {
        const uint32_t item = runWeekendMenu(r);
        const bool linkLost = driverStatusEnabled != 0u && g_bNetLink_LinkLostFlag == 0xffu;
        r.eax = (linkLost ? 0x0051193cu : 0x00511904u) + 4u * item;   // the jump table slot, left in eax
        if (item == kItemOptions) {
            call(r, 0x0051195c);   // the options menu, then this loop again
            return;
        }
        if (item == kItemLeaveEvent) {
            call(r, 0x00511d5c);   // ends the weekend without a result, CF = 0
            return;
        }
        if (linkLost) {
            continue;
        }
        if (item == kItemViewTrack) {
            call(r, 0x00511974);   // the track view, then this loop again
            return;
        }
        next = runSessionOfType(r, kTypeOfItem[item]);
    }
    if (next == Next::MainMenu) {
        r.eflags = gp4::flags::merge(r.eflags, gp4::flags::sub8(0xffu, 0xffu));
        call(r, 0x00511d75);   // clears the menu and resume state, CF = 1
    }
}
GP4_IMPL(0x005118b5, FUN_005118b5, "regs(ecx:u32) -> (eax, cf); globals=fuzz:i32+layout=neg22_00520023+sort_00548b68+scan_00548e9a+walk_00522af6+list_00443278; gfields={0x007c2e70:u16{=0,0,0,1}, 0x007c2e7f:u8{=0,1}, 0x007c2ea4:u8{=0xff,0xff,0xfb,0xe0}, 0x007c2ea6:u8{=0,0,0x80}, 0x0066fe38:u8{=0}, 0x007a93b6:u8{=0}, 0x007aafd4:u8{=0,0,1}, 0x008914f8:u32{=0x0071f9a4}, 0x007c2e90:u8{=0,0xff}, 0x0088f633:u16{=0,2,3,4}, 0x007ad8a0:u16{=0,1,1,2}, 0x007c2a74*22/1:u8{=0,1,1,1}}; wall=3600; model=0x43bd97+0x43bdf3+0x5112af+0x513c83+0x53c8c8+0x5476b2+0x528623+0x5489d7+0x53c8af+0x51d0d7+0x51195c+0x511974+0x511d2a+0x511d33")
