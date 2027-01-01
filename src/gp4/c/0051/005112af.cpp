#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_nSession_TimeLeftMs GP4_GLOBAL(uint32_t, 0x0066d8cc)
#define g_bNet_AllBackToSessionMenu GP4_GLOBAL(uint8_t, 0x007a8dfc)
#define g_dwOptionsMenu_EnabledItemMask GP4_GLOBAL(uint32_t, 0x007a9100)
#define g_bNetLink_DataMismatch GP4_GLOBAL(uint8_t, 0x007a93b7)
#define g_bSession_LinkLostSeen_NoReader GP4_GLOBAL(uint8_t, 0x007a93bc)
#define driverStatusEnabled GP4_GLOBAL(uint8_t, 0x007aafd4)  // set while two PCs are linked
#define g_bNetLink_LinkLostFlag GP4_GLOBAL(uint8_t, 0x007aafd8)
#define g_bNet_SessionState GP4_GLOBAL(uint8_t, 0x007ab020)
#define g_wGameFlow_ResumeStageFromSave GP4_GLOBAL(uint16_t, 0x007c2e70)
#define g_bQuickRace_SetupActive GP4_GLOBAL(uint8_t, 0x007c2e74)
#define quickLapsMode GP4_GLOBAL(uint8_t, 0x007c2e75)
#define g_wSession_TimeLimitMinutes GP4_GLOBAL(uint16_t, 0x007c2ea0)
#define sessionType GP4_GLOBAL(uint8_t, 0x007c2ea9)
#define g_bSession_LeftViaPauseMenu GP4_GLOBAL(uint8_t, 0x007c2eab)
#define g_bSession_ExitReasonBits GP4_GLOBAL(uint8_t, 0x007c2ead)
#define g_bSession_StartedFlag GP4_GLOBAL(uint8_t, 0x007c2eae)
#define g_wAccelTime_RefreshRequest GP4_GLOBAL(uint8_t, 0x00852d6e)
#define g_wGameFlow_StageId GP4_GLOBAL(uint16_t, 0x0088f633)
#define g_bNetSync_LocalKeyFlags GP4_GLOBAL(uint8_t, 0x008914e0)

// Commands of the front-end dispatcher 0x00531f9c, named after what their handlers do.
enum MenuCommand {
    kCmdViewCurrentTrack = 0x0b,
    kCmdAccelTimeShowPositions = 0x14,
    kCmdAccelTimeRefreshPositions = 0x15,
    kCmdLinkSendRaceBlock = 0x1d,
    kCmdNetSetInMenus = 0x1e,
    kCmdLinkLostMessage = 0x21,
    kCmdQualifyingResults = 0x2f,
    kCmdNothing36 = 0x36,
    kCmdPollEscape = 0x37,  // eax = -1 while Esc is down
    kCmdDatalogRemoveAllLaps = 0x39,
    kCmdQuickRaceMenu = 0x5b,
    kCmdPracticeMenuType0 = 0x5d,
    kCmdPracticeMenuType1 = 0x5f,
    kCmdPracticeMenuType3 = 0x60,
    kCmdQualifyingMenu = 0x61,
    kCmdWarmupMenu = 0x63,
    kCmdWeekendRaceMenu = 0x64,
    kCmdRacePositions = 0x6b,
    kCmdNetSessionMenu = 0x70,
    kCmdNetLeaveSession = 0x7a,
};

enum SessionType {
    kSessionPractice0 = 0,
    kSessionPractice1 = 1,
    kSessionWarmup = 2,
    kSessionPractice3 = 3,
    kSessionQualifying = 0x44,
    kSessionRace = 0x80,
};

// Bits of g_bSession_ExitReasonBits.
static const uint8_t kExitPause = 0x10;
static const uint8_t kExitSessionOver = 0x20;
static const uint8_t kExitRaceOver = 0x40;
static const uint8_t kExitPitGarage = 0x80;

static const uint8_t kSet = 0xff;
static const uint8_t kNetInSession = 2;
static const uint8_t kKeyFlagPause = 0x20;
static const uint32_t kQuicklapsPauseMenuDef = 0x0084ce42;

enum PauseChoice {
    kChoiceReturnToCockpit,
    kChoiceAcceleratedTime,
    kChoiceQualifyingResults,
    kChoiceRacePositions,
    kChoiceOptions,
    kChoiceViewTrack,
    kChoiceLeave,
    kChoiceNone,
};

// How a part of the session ended.
enum Outcome {
    kContinue,   // the session goes on: pause menu after driving, driving after the pause menu
    kFinished,   // the session is over
    kLeave,      // the player left it
    kAbandoned,  // a link data error was not repaired
};

static bool CarrySet(const gp4::Regs& r) {
    return (r.eflags & gp4::flags::CF) != 0;
}

static uint32_t RunCommand(gp4::Regs& r, uint32_t command) {
    r.eax = (r.eax & 0xffff0000u) | command;
    gp4::call_regs(0x00531f9c, r);  // DispatchCommand_ByOpcodeTable
    return r.eax;
}

static void SaveBestLaps(gp4::Regs& r) {
    gp4::call_regs(0x00522c52, r);  // Timing_SaveBestLapsToQualiCopy
}

// Tests the bits that end the session, in the original's order: the last test gives the returned flags.
static bool SessionOrRaceOver(gp4::Regs& r) {
    const uint8_t reason = g_bSession_ExitReasonBits;
    uint32_t bit = reason & kExitRaceOver;
    if (bit == 0) {
        bit = reason & kExitSessionOver;
    }
    r.eflags = gp4::flags::merge(r.eflags, gp4::flags::logic8(bit));
    return bit != 0;
}

// Drives until the session ends or the player pauses; after the pit garage menu driving goes on.
static Outcome DriveSession(gp4::Regs& r) {
    for (;;) {
        gp4::call_regs(0x00512b26, r);  // GameFlow_EnterRaceFromMenus_CF
        if (CarrySet(r)) {
            return kLeave;
        }
        gp4::call_regs(0x005238b3, r);  // Session_MainLoop
        gp4::call_regs(0x00510b1b, r);  // View_EndSecondView_KeepContext2AsMain
        gp4::call_regs(0x00512bee, r);  // GameFlow_LeaveRaceToMenus
        SaveBestLaps(r);

        if (g_bNet_SessionState != kNetInSession) {
            if (driverStatusEnabled != 0) {
                if (g_bNetLink_LinkLostFlag == kSet) {
                    RunCommand(r, kCmdLinkLostMessage);
                } else if (g_bNetLink_DataMismatch == kSet) {
                    gp4::call_regs(0x00513a58, r);  // NetLink_AskRecoverOrAbandonOnDataMismatch_CF
                    if (CarrySet(r)) {
                        return kAbandoned;
                    }
                    if (g_bQuickRace_SetupActive != 0 && (g_bSession_ExitReasonBits & kExitRaceOver) == 0) {
                        continue;
                    }
                }
            }
            if ((g_bSession_ExitReasonBits & kExitPitGarage) != 0) {
                gp4::call_regs(0x00511173, r);  // Session_RunPitGarageMenu
                if (driverStatusEnabled == 0 || g_bNetLink_LinkLostFlag != kSet) {
                    continue;
                }
                g_bSession_ExitReasonBits &= static_cast<uint8_t>(~kExitPitGarage);
                g_bSession_ExitReasonBits |= kExitPause;
            }
        }

        if (SessionOrRaceOver(r)) {
            return kFinished;
        }
        const uint32_t paused = g_bSession_ExitReasonBits & kExitPause;
        r.eflags = gp4::flags::merge(r.eflags, gp4::flags::logic8(paused));
        return paused != 0 ? kContinue : kFinished;
    }
}

// Limits the chosen item in eax to the last entry of the menu's jump table. eax becomes the address of that
// entry, as in the original: it is still there when the session is left (5118b5, a caller, has callers of
// its own that are not all known).
static uint32_t SelectTableEntry(gp4::Regs& r, uint32_t table, uint32_t lastItem) {
    const uint32_t item = r.eax <= lastItem ? r.eax : lastItem;
    r.eax = table + item * 4;
    return item;
}

// Return to Cockpit, Options, View Track, Leave.
static PauseChoice ShortMenuChoice(gp4::Regs& r, uint32_t table) {
    static const PauseChoice kChoices[4] = {
        kChoiceReturnToCockpit, kChoiceOptions, kChoiceViewTrack, kChoiceLeave,
    };
    return kChoices[SelectTableEntry(r, table, 3)];
}

// Return to Cockpit, Accelerated Time, the times or positions screen, Options, View Track, Leave.
static PauseChoice LongMenuChoice(gp4::Regs& r, uint32_t table, PauseChoice standings) {
    static const PauseChoice kChoices[6] = {
        kChoiceReturnToCockpit, kChoiceAcceleratedTime, kChoiceNone,
        kChoiceOptions,         kChoiceViewTrack,       kChoiceLeave,
    };
    const uint32_t item = SelectTableEntry(r, table, 5);
    return item == 2 ? standings : kChoices[item];
}

static PauseChoice RunQuicklapsPauseMenu(gp4::Regs& r) {
    r.eax = 0x30f;
    gp4::call_regs(0x00527f80, r);  // MenuBg_RemovedLoadBitmapStub_EAX
    r.esi = kQuicklapsPauseMenuDef;
    gp4::call_regs(0x0053c8af, r);  // Menu_RunMenuDef_ESI_RetEAX
    return ShortMenuChoice(r, 0x00511630);
}

static PauseChoice RunNetworkSessionMenu(gp4::Regs& r) {
    if (g_bNet_AllBackToSessionMenu != kSet) {
        RunCommand(r, kCmdNetLeaveSession);
        return kChoiceLeave;
    }
    RunCommand(r, kCmdNetSessionMenu);
    return SelectTableEntry(r, 0x005115f8, 2) == 1 ? kChoiceReturnToCockpit : kChoiceLeave;
}

static PauseChoice RunPauseMenu(gp4::Regs& r) {
    switch (sessionType) {
    case kSessionPractice0:
        if (quickLapsMode != 0) {
            return RunQuicklapsPauseMenu(r);
        }
        RunCommand(r, kCmdPracticeMenuType0);
        return ShortMenuChoice(r, 0x00511470);
    case kSessionPractice1:
        RunCommand(r, kCmdPracticeMenuType1);
        return ShortMenuChoice(r, 0x005114a0);
    case kSessionPractice3:
        RunCommand(r, kCmdPracticeMenuType3);
        return ShortMenuChoice(r, 0x005114d0);
    case kSessionWarmup:
        RunCommand(r, kCmdWarmupMenu);
        return ShortMenuChoice(r, 0x00511500);
    case kSessionQualifying:
        RunCommand(r, kCmdQualifyingMenu);
        return LongMenuChoice(r, 0x00511530, kChoiceQualifyingResults);
    case kSessionRace:
        if (g_bQuickRace_SetupActive == 0) {
            RunCommand(r, kCmdWeekendRaceMenu);
            return LongMenuChoice(r, 0x00511568, kChoiceRacePositions);
        }
        if (g_bNet_SessionState == kNetInSession) {
            return RunNetworkSessionMenu(r);
        }
        RunCommand(r, kCmdQuickRaceMenu);
        return LongMenuChoice(r, 0x005115a8, kChoiceRacePositions);
    default:
        return kChoiceNone;
    }
}

// Batches of 50 ticks on one PC, until Esc is pressed or the session ends.
static Outcome RunAcceleratedTimeLocal(gp4::Regs& r) {
    bool refreshPositions = true;
    for (;;) {
        if (refreshPositions) {
            RunCommand(r, kCmdAccelTimeRefreshPositions);
        }
        g_wAccelTime_RefreshRequest = 0;
        gp4::call_regs(0x00524372, r);  // AccelTime_RunBatchOf50Ticks_Local
        gp4::call_regs(0x005204a9, r);  // RaceState_CopyLapAndTimeLeftToSettingsBlock
        gp4::cdecl_<0x00500040, void>();
        if (SessionOrRaceOver(r)) {
            return kFinished;
        }
        if (RunCommand(r, kCmdPollEscape) == 0xffffffffu) {
            return kContinue;
        }
        refreshPositions = g_wAccelTime_RefreshRequest != 0;
    }
}

// The same on two linked PCs. A lost link, a data mismatch or a pause key on either PC stops it.
static Outcome RunAcceleratedTimeLinked(gp4::Regs& r) {
    g_bSession_ExitReasonBits &= static_cast<uint8_t>(~kExitPause);
    RunCommand(r, kCmdLinkSendRaceBlock);

    bool refreshPositions = true;
    for (;;) {
        if (refreshPositions) {
            RunCommand(r, kCmdAccelTimeRefreshPositions);
        }
        g_wAccelTime_RefreshRequest = 0;
        gp4::call_regs(0x00524470, r);  // AccelTime_RunBatchOf50Ticks_Link
        gp4::call_regs(0x005204a9, r);  // RaceState_CopyLapAndTimeLeftToSettingsBlock
        if (SessionOrRaceOver(r)) {
            return kFinished;
        }
        if (g_bNetLink_LinkLostFlag == kSet || g_bNetLink_DataMismatch == kSet ||
            (g_bNetSync_LocalKeyFlags & kKeyFlagPause) != 0) {
            break;
        }
        refreshPositions = g_wAccelTime_RefreshRequest != 0;
    }

    SaveBestLaps(r);
    RunCommand(r, kCmdNetSetInMenus);
    if (g_bNetLink_LinkLostFlag == kSet) {
        RunCommand(r, kCmdLinkLostMessage);
    } else if (g_bNetLink_DataMismatch == kSet) {
        gp4::call_regs(0x00513a58, r);  // NetLink_AskRecoverOrAbandonOnDataMismatch_CF
        if (CarrySet(r)) {
            return kAbandoned;
        }
    }
    return kContinue;
}

static Outcome RunAcceleratedTime(gp4::Regs& r) {
    RunCommand(r, kCmdAccelTimeShowPositions);
    RunCommand(r, kCmdNothing36);

    const Outcome outcome = driverStatusEnabled != 0 ? RunAcceleratedTimeLinked(r) : RunAcceleratedTimeLocal(r);
    if (outcome != kContinue) {
        return outcome;
    }

    SaveBestLaps(r);
    gp4::call_regs(0x0051734e, r);  // Race_ClearCrossedLineInPitsFlagAllCars
    if (driverStatusEnabled == 0) {
        gp4::call_regs(0x005208e0, r);  // HotLapInput_StepBackOneRecord
        gp4::call_regs(0x005208f8, r);  // HotLapInput_WriteTimeMarker
    }
    gp4::call_regs(0x005204d0, r);  // ReplayData_ClearPeriodicSnapsAndInputRing
    return kContinue;
}

// Shows the pause menu until the player returns to the cockpit (kContinue) or the session ends.
static Outcome RunPauseMenus(gp4::Regs& r) {
    for (;;) {
        if (driverStatusEnabled != 0 && g_bNetLink_LinkLostFlag == kSet) {
            g_bSession_LinkLostSeen_NoReader = kSet;
        }
        switch (RunPauseMenu(r)) {
        case kChoiceReturnToCockpit:
            g_wGameFlow_ResumeStageFromSave = g_wGameFlow_StageId;
            return kContinue;
        case kChoiceAcceleratedTime: {
            const Outcome outcome = RunAcceleratedTime(r);
            if (outcome != kContinue) {
                return outcome;
            }
            break;
        }
        case kChoiceQualifyingResults:
            SaveBestLaps(r);
            RunCommand(r, kCmdQualifyingResults);
            break;
        case kChoiceRacePositions:
            RunCommand(r, kCmdRacePositions);
            break;
        case kChoiceOptions:
            gp4::call_regs(0x00513b74, r);  // Menu_RunOptionsMenuLoop
            break;
        case kChoiceViewTrack:
            RunCommand(r, kCmdViewCurrentTrack);
            break;
        case kChoiceLeave:
            return kLeave;
        case kChoiceNone:
            break;
        }
    }
}

// Runs one session of the current type: the weather menu, driving, and the pause menus in between. A session
// that was already started (a loaded game) begins in its pause menu. Leaving through a menu sets bit 0x80 of
// g_bSession_LeftViaPauseMenu. The carry flag is the result: set only when a link data error was not repaired
// (after gp4-decomp's note, deoka31). The other registers and flags are leftovers.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005112af
void __cdecl Session_RunWithPauseMenus_CF(gp4::Regs* regs) {
    gp4::Regs r = *regs;
    r.st_in = 0;
    r.st_out = 0;

    g_dwOptionsMenu_EnabledItemMask = 0xfffffff0u;
    if (g_bNet_SessionState == kNetInSession) {
        g_dwOptionsMenu_EnabledItemMask &= 0xffffff9fu;
    }
    g_bSession_LeftViaPauseMenu = 0;
    RunCommand(r, kCmdDatalogRemoveAllLaps);

    Outcome outcome = kContinue;
    bool drive = false;
    if (g_bSession_StartedFlag != kSet) {
        g_bSession_ExitReasonBits = 0;
        r.eax = g_wSession_TimeLimitMinutes * 60000u;
        g_nSession_TimeLeftMs = r.eax;
        gp4::call_regs(0x005111fc, r);  // Session_RunPreSessionWeatherMenu_CF
        if (CarrySet(r)) {
            outcome = kLeave;
        }
        drive = true;
    }
    while (outcome == kContinue) {
        outcome = drive ? DriveSession(r) : RunPauseMenus(r);
        drive = !drive;
    }

    if (outcome == kLeave) {
        g_bSession_LeftViaPauseMenu |= 0x80;
        r.eflags = gp4::flags::merge(r.eflags, gp4::flags::logic8(g_bSession_LeftViaPauseMenu));
    }
    if (outcome == kAbandoned) {
        r.eflags |= gp4::flags::CF;
    } else {
        r.eflags &= ~gp4::flags::CF;
    }
    *regs = r;
}
GP4_IMPL(0x005112af, Session_RunWithPauseMenus_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=dlog_00537f02+sort_00542224+sortkeys_005421e5+recs_005438a0+cur_00543942+dl_005420a8+carbg_0066fef0+cache_0053832b+rec_005208f8+rows_00520584+fill_005204d0; model=0x5111fc+0x512b26+0x5238b3+0x511173+0x513a58+0x513b74+0x524372+0x524470+0x532065+0x5323e6+0x53240a+0x54ba7a+0x532567+0x5489d7+0x54f0bb+0x533216+0x533386+0x533429+0x540e8d+0x540035+0x53c8af; gfields={0x007ab020:u8{=0,1,2,2,4}, 0x007aafd4:u8{=0,0xff,0xff}, 0x007aafd8:u8{=0,0,0,0,0xff}, 0x007a93b7:u8{=0,0xff}, 0x007a93bc:u8{=0}, 0x007c2e70:u16[0..12], 0x007c2e74:u8{=0,0x80}, 0x007c2e75:u8{=0,0xff}, 0x007c2ea0:u16[0..120], 0x007c2ea9:u8{=0,1,2,3,0x44,0x44,0x44,0x80,0x80,0x80,0x80,0x80,0x80}, 0x007c2eab:u8{=0,0x80}, 0x007c2ead:u8{=0,0x10,0x20,0x40,0x80}, 0x007c2eae:u8{=0,0xff}, 0x007a8dfc:u8{=0,0xff}, 0x008245a3:u8{=0,8,8,0xf7}, 0x00852d6e:u8{=0,0x80}, 0x0088f633:u16[0..12], 0x008914e0:u8{=0,0x20,0x40}, 0x00675970*22/4:u32, 0x0066d8c8:u32, 0x00b2dd0c:nptr[0x2800]:{0x648:u8{=0}}, 0x00b35afc*4/4:nptr[0x60]:{0x10:i32{=0,1}, 0x50:u32{=0}, 0x4c:u32{=0}}, 0x009ed5b4:u32{=0,2,4}}")
