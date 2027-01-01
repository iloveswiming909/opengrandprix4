#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_bGameFlow_MainMenuReached             GP4_GLOBAL(uint8_t, 0x007a8e0f)
#define g_dwOptionsMenu_EnabledItemMask         GP4_GLOBAL(uint32_t, 0x007a9100)
#define g_bSession_AbortToMainMenu              GP4_GLOBAL(uint8_t, 0x007a93b6)
#define g_bNetLink_DataMismatch                 GP4_GLOBAL(uint8_t, 0x007a93b7)
#define g_bLoad_TrackFilesAvailable             GP4_GLOBAL(uint8_t, 0x007a93b8)
#define g_dwSaveBuf_BasePtr                     GP4_GLOBAL(uint32_t, 0x007a93e0)
#define g_wMenuOp_ResultFlags                   GP4_GLOBAL(uint16_t, 0x007a93e4)
#define g_abChamp_DriverStandingOrder           GP4_ARRAY(uint8_t, 0x007a943c)
#define g_bNetLink_IsConnected                  GP4_GLOBAL(uint8_t, 0x007aafd3)
#define driverStatusEnabled                     GP4_GLOBAL(uint8_t, 0x007aafd4)
#define g_bNetLink_LinkLostFlag                 GP4_GLOBAL(uint8_t, 0x007aafd8)
#define g_bNet_SessionState                     GP4_GLOBAL(uint8_t, 0x007ab020)
#define trackIndex                              GP4_GLOBAL(int32_t, 0x007ad894)
#define g_nGameMode                             GP4_GLOBAL(uint32_t, 0x007ad898)
#define g_bPreSessionMenu_NotCancelled_NoReader GP4_GLOBAL(uint8_t, 0x007ad8ae)
#define g_abEntry_CarIdWithFlags                GP4_ARRAY(uint8_t, 0x007c2a48)
#define g_wGameFlow_ResumeStageFromSave         GP4_GLOBAL(uint16_t, 0x007c2e70)
#define g_bSave_IsHotLapFile                    GP4_GLOBAL(uint8_t, 0x007c2e72)
#define g_bQuickRace_SetupActive                GP4_GLOBAL(uint8_t, 0x007c2e74)
#define quickLapsMode                           GP4_GLOBAL(uint8_t, 0x007c2e75)
#define DAT_007c2e7e                            GP4_GLOBAL(uint8_t, 0x007c2e7e)
#define g_bGame_UnsavedProgress                 GP4_GLOBAL(uint8_t, 0x007c2e80)
#define g_bSeason_IsLastRace                    GP4_GLOBAL(uint8_t, 0x007c2e81)
#define g_bSave_IsReplayOnlyFile                GP4_GLOBAL(uint8_t, 0x007c2e82)
#define g_nSeason_NumRaces                      GP4_GLOBAL(uint32_t, 0x007c2e84)
#define g_bGameFlow_IsChampionship_NoReader     GP4_GLOBAL(uint8_t, 0x007c2e8c)
#define g_bLeaveMenus_UseRaceTexts              GP4_GLOBAL(uint8_t, 0x007c2e90)
#define g_nSession_LapLimitPerCar               GP4_GLOBAL(uint32_t, 0x007c2e98)
#define g_wSession_TimeLimitMinutes             GP4_GLOBAL(uint16_t, 0x007c2ea0)
#define g_bWeekend_EndedWithoutResult           GP4_GLOBAL(uint8_t, 0x007c2ea2)
#define g_bWeekend_SessionsAllowedMask          GP4_GLOBAL(uint8_t, 0x007c2ea4)
#define sessionType                             GP4_GLOBAL(uint8_t, 0x007c2ea9)
#define g_bSession_StartedFlag                  GP4_GLOBAL(uint8_t, 0x007c2eae)
#define g_bSaveReplay_ShortenedOnLoad           GP4_GLOBAL(uint8_t, 0x0088f5fe)
#define DAT_0088f630                            GP4_GLOBAL(uint8_t, 0x0088f630)
#define g_wGameFlow_StageId                     GP4_GLOBAL(uint16_t, 0x0088f633)
#define g_bSession_ResumeFromLoadedSave         GP4_GLOBAL(uint8_t, 0x0088f635)
#define DAT_0088f639                            GP4_GLOBAL(uint8_t, 0x0088f639)
#define DAT_00932507                            GP4_GLOBAL(uint8_t, 0x00932507)

// Opcodes of the menu dispatcher (table at 0x00531d74).
enum MenuCommand : uint32_t {
    CheckTrackFiles = 0x06,
    RunMainMenu = 0x07,
    RunDriverSelect = 0x0a,
    LoadTrack = 0x0c,
    StoreFinishPositions = 0x11,
    SaveSeasonGame = 0x16,
    UpdateStandings = 0x18,
    LoadGame = 0x22,
    AskLeaveSeason = 0x26,
    RestoreOptions = 0x43,
    ShowWeekendResults = 0x65,
    ShowChampionshipTables = 0x67,
    RunSeasonMenu = 0x68,
    ShowSeasonComplete = 0x69,
    ShowShortenedReplayMessage = 0x7d,
    ShowSeasonStartScreen = 0x82,
    ShowChampionScreen = 0x83,
    ShowChampionshipWonMessage = 0x84,
};

// Items of the main menu whose code is a routine of its own; the others are handled below.
enum MainMenuItem : uint32_t {
    MainMenu_DriverSelect = 0,
    MainMenu_Track = 1,
    MainMenu_RaceType = 2,
    MainMenu_Difficulty = 3,
    MainMenu_Drive = 4,
    MainMenu_LoadGame = 5,
    MainMenu_Link = 6,
    MainMenu_Options = 7,
    MainMenu_Info = 8,
};

enum GameMode : uint32_t {
    Mode_QuickRace = 0,
    Mode_Practice = 1,
    Mode_RaceWeekend = 2,
    Mode_Championship = 3,
    Mode_NetworkRace = 4,
    Mode_QuickLaps = 5,
};

// Values of g_wGameFlow_StageId, and of the stage a saved game resumes from.
enum Stage : uint16_t {
    Stage_None = 0,
    Stage_RaceWeekend = 1,
    Stage_ChampionshipWeekend = 2,
    Stage_BetweenRaces = 3,
    Stage_SeasonEnd = 4,
    Stage_Practice = 5,
    Stage_NetworkRace = 6,
    Stage_QuickRace = 7,
    Stage_QuickLaps = 8,
};

static const uint16_t kMenuCancelled = 0x8000;
static const int kNumEntries = 22;

static uint32_t runMenuCommand(MenuCommand command) {
    gp4::Regs r = {};
    r.eax = command;
    gp4::call_regs(0x00531f9c, r);   // DispatchCommand_ByOpcodeTable
    return r.eax;
}

// The game's own routines are assembly and keep no registers: call_regs saves this function's own.
static __forceinline void callGame(uint32_t address) {
    gp4::Regs r = {};
    gp4::call_regs(address, r);
}

static bool loadTrack() {
    runMenuCommand(LoadTrack);
    return (g_wMenuOp_ResultFlags & kMenuCancelled) == 0;
}

static void clearSessionResume() {
    g_bSession_StartedFlag = 0;
    g_wGameFlow_ResumeStageFromSave = Stage_None;
}

static void prepareRaceSession() {
    callGame(0x00511023);   // GameFlow_PrepareRaceSessionBetweenStubs
}

static void initEventTables() {
    callGame(0x0051103b);   // GameFlow_InitEventTablesUnlessResumed
}

static void runOptionsMenu() {
    callGame(0x00513b74);   // Menu_RunOptionsMenuLoop
}

static void runPracticeStage() {
    g_wGameFlow_StageId = Stage_Practice;
    if (g_wGameFlow_ResumeStageFromSave == Stage_None) {
        g_bSession_StartedFlag = 0;
        g_nSession_LapLimitPerCar = 10000;
        g_wSession_TimeLimitMinutes = 0x4000;
        sessionType = 0;
        callGame(0x00520054);   // Field_BuildCarListFromEntries
        callGame(0x0051d0d7);   // TexLoad_LoadRainMapAndSetFailFlag
        callGame(0x0043bd97);   // Session_PrepareSetupsBeforePracticeOrQuali
    }
    callGame(0x005112af);   // Session_RunWithPauseMenus_CF
    callGame(0x005117d3);   // Session_CleanUpAfterSession
}

static void startPractice() {
    g_wGameFlow_StageId = Stage_Practice;
    if (!loadTrack()) {
        return;
    }
    prepareRaceSession();
    initEventTables();
    callGame(0x00410990);   // Race_CalcTotalLapsFromDistancePercent
    clearSessionResume();
    runPracticeStage();
}

// Runs a race weekend; false when the player left for the main menu.
static bool runWeekend(Stage stage, Stage stageAfter) {
    g_wGameFlow_StageId = stage;
    callGame(0x00511810);   // GameFlow_RunRaceWeekend_CF
    if (g_bSession_AbortToMainMenu == 0xff) {
        return false;
    }
    g_wGameFlow_StageId = stageAfter;
    return true;
}

static bool isPartnerLost() {
    return driverStatusEnabled != 0 && g_bNetLink_LinkLostFlag == 0xff;
}

// True when the weekend ended with the link to the partner (if any) still up. The original tests that
// last, but goes to the main menu either way: nobody uses the result. Kept out of line so that the test stays.
static __declspec(noinline) bool runRaceWeekendStage() {
    if (!runWeekend(Stage_RaceWeekend, Stage_None)) {
        return false;
    }
    if ((g_bWeekend_EndedWithoutResult & 0x80) == 0) {
        if (isPartnerLost() && g_bWeekend_SessionsAllowedMask == 0xff) {
            return false;   // the link was lost before any session was completed
        }
        runMenuCommand(ShowWeekendResults);
    }
    return !isPartnerLost();
}

static void startRaceWeekend() {
    g_wGameFlow_StageId = Stage_None;
    g_bLeaveMenus_UseRaceTexts = 0x80;
    if (!loadTrack()) {
        return;
    }
    prepareRaceSession();
    initEventTables();
    clearSessionResume();
    runRaceWeekendStage();
}

// The track could not be loaded: offers to try again or to save the season as it was after the last
// race. True = load the track again, false = back to the main menu.
static bool askRetryTrackOrSaveSeason() {
    while (trackIndex != 0) {
        const uint32_t choice = runMenuCommand(AskLeaveSeason);
        if (choice == 0) {
            return true;
        }
        if (choice != 1) {
            return false;
        }
        if (--trackIndex < 0) {
            trackIndex = 0;
            return false;
        }
        callGame(0x00512f2a);   // Savegame_PackStateToBuffer
        runMenuCommand(SaveSeasonGame);
        ++trackIndex;
    }
    return false;
}

// Between two races: true = drive the next race, false = back to the main menu.
static bool runSeasonMenu() {
    for (;;) {
        switch (runMenuCommand(RunSeasonMenu)) {
        case 0:
            ++trackIndex;
            return true;
        case 1:
            runOptionsMenu();
            break;
        default:
            return false;
        }
    }
}

// The champion is one of the entered human drivers, who play alone (at most one on each machine).
static bool isLoneHumanChampion() {
    const uint8_t championCar = (g_abChamp_DriverStandingOrder[0] + 1) & 0x3f;
    for (int i = 0; i < kNumEntries; ++i) {
        const uint8_t entry = g_abEntry_CarIdWithFlags[i];
        if ((entry & 0x80) == 0 || (entry & 0x3f) != championCar) {
            continue;
        }
        gp4::Regs r = {};
        gp4::call_regs(0x00520023, r);   // RaceOpt_IsPlayerCarsOnlyWithTwoHumans_CF
        if ((r.eflags & gp4::CF) != 0) {
            return false;
        }
        gp4::call_regs(0x00522da0, r);   // Entry_CountHumans_RetEAXlocal_EDXremote
        return r.eax <= 1 && r.edx <= 1;
    }
    return false;
}

static void runSeasonEnd() {
    g_wGameFlow_StageId = Stage_SeasonEnd;
    runMenuCommand(UpdateStandings);
    if (isLoneHumanChampion()) {
        runMenuCommand(ShowChampionScreen);
        runMenuCommand(ShowChampionshipWonMessage);
    }
    runMenuCommand(UpdateStandings);
    while (runMenuCommand(ShowSeasonComplete) == 0) {
        runOptionsMenu();
    }
}

enum ChampionshipStep { Step_LoadTrack, Step_Weekend, Step_AfterRace };

static void runChampionship(ChampionshipStep step) {
    for (;;) {
        if (step == Step_LoadTrack) {
            while (!loadTrack()) {
                if (!askRetryTrackOrSaveSeason()) {
                    return;
                }
            }
            prepareRaceSession();
            initEventTables();
            clearSessionResume();
        }
        if (step != Step_AfterRace) {
            if (!runWeekend(Stage_ChampionshipWeekend, Stage_BetweenRaces) ||
                (g_bWeekend_EndedWithoutResult & 0x80) != 0) {
                return;
            }
            runMenuCommand(ShowWeekendResults);
        }

        clearSessionResume();
        g_wGameFlow_StageId = Stage_BetweenRaces;
        runMenuCommand(StoreFinishPositions);
        if (static_cast<uint32_t>(trackIndex + 1) >= g_nSeason_NumRaces) {
            g_bSeason_IsLastRace = 0xff;
            runSeasonEnd();
            return;
        }
        g_bSeason_IsLastRace = 0;
        runMenuCommand(ShowChampionshipTables);
        if (!runSeasonMenu()) {
            return;
        }
        step = Step_LoadTrack;
    }
}

static void startChampionship() {
    g_bPreSessionMenu_NotCancelled_NoReader = 0xff;
    g_bGameFlow_IsChampionship_NoReader = 0xff;
    runMenuCommand(ShowSeasonStartScreen);
    DAT_007c2e7e = 0xff;
    g_wGameFlow_StageId = Stage_BetweenRaces;
    clearSessionResume();
    g_bLeaveMenus_UseRaceTexts = 0;
    callGame(0x00511001);   // Season_ResetProgressAndResults
    runChampionship(Step_LoadTrack);
}

static void runQuickRaceStage() {
    g_wGameFlow_StageId = Stage_QuickRace;
    callGame(0x00511d87);   // GameFlow_RunQuickRace
}

static void runQuickLapsStage() {
    g_wGameFlow_StageId = Stage_QuickLaps;
    callGame(0x00511ed9);   // GameFlow_RunQuicklapsMode
}

static void drive() {
    DAT_007c2e7e = 0;
    g_wGameFlow_StageId = Stage_None;
    clearSessionResume();
    g_bQuickRace_SetupActive = 0;
    DAT_0088f639 = 0;
    g_bSession_ResumeFromLoadedSave = 0;
    g_bGame_UnsavedProgress = 0;
    driverStatusEnabled = g_bNetLink_IsConnected;
    g_bSession_AbortToMainMenu = 0;

    switch (g_nGameMode) {
    case Mode_QuickRace:
    case Mode_NetworkRace:
        DAT_0088f639 = 0;
        clearSessionResume();
        runQuickRaceStage();
        break;
    case Mode_Practice:
        startPractice();
        break;
    case Mode_RaceWeekend:
        startRaceWeekend();
        break;
    case Mode_Championship:
        startChampionship();
        break;
    default:
        clearSessionResume();
        runQuickLapsStage();
        break;
    }
}

// Loads the track of the saved game and unpacks the running session; false = back to the main menu.
static bool restoreSavedSession() {
    g_bLoad_TrackFilesAvailable = 0xff;
    callGame(0x00513901);   // Savegame_RememberSnapCatBounds
    callGame(0x0051392a);   // Savegame_UnpackBufferToLiveState
    runMenuCommand(CheckTrackFiles);
    if (g_bLoad_TrackFilesAvailable == 0 || !loadTrack()) {
        return false;
    }
    prepareRaceSession();
    callGame(0x0051392a);   // Savegame_UnpackBufferToLiveState
    if (g_bSaveReplay_ShortenedOnLoad != 0) {
        runMenuCommand(ShowShortenedReplayMessage);
    }
    callGame(0x0051d0d1);   // TexLoad_LoadWeatherPatternRainMap_Thunk
    if (driverStatusEnabled != 0 && g_bNetLink_DataMismatch == 0xff) {
        if (DAT_00932507 == 0xff) {
            g_bNetLink_DataMismatch = 0;
        } else {
            callGame(0x00513aa0);   // NetLink_ResyncGameStateWithPartner
        }
    }
    g_bSession_ResumeFromLoadedSave = 0x80;
    return true;
}

static void reviewHotLap() {
    callGame(0x00512124);   // HotLapReview_RunViewSaveMenuLoop
    g_bSave_IsHotLapFile = 0;
    g_wGameFlow_ResumeStageFromSave = Stage_None;
    g_bSession_StartedFlag = 0;
    runMenuCommand(RestoreOptions);
}

static void resumeSavedStage() {
    switch (g_wGameFlow_ResumeStageFromSave) {
    case Stage_NetworkRace:
    case Stage_QuickRace:
        runQuickRaceStage();
        break;
    case Stage_QuickLaps:
        runQuickLapsStage();
        break;
    case Stage_Practice:
        runPracticeStage();
        break;
    case Stage_RaceWeekend:
        runRaceWeekendStage();
        break;
    case Stage_ChampionshipWeekend:
        runChampionship(Step_Weekend);
        break;
    case Stage_BetweenRaces:
        runChampionship(Step_AfterRace);
        break;
    case Stage_SeasonEnd:
        clearSessionResume();
        runSeasonEnd();
        break;
    }
}

static void loadGame() {
    if (runMenuCommand(LoadGame) != 0) {
        return;
    }
    g_bSaveReplay_ShortenedOnLoad = 0;
    DAT_0088f630 = 0;
    callGame(0x005121c5);   // SaveBuf_IfQuicklapsSaveBackupOptionsElseRestore_CF
    callGame(0x005121f4);   // SaveBuf_IfHotLapReviewSaveBackupOptions_CF
    gp4::Regs r = {};
    r.esi = g_dwSaveBuf_BasePtr;
    gp4::call_regs(0x005135be, r);     // Savegame_UnpackGlobalBlock_FromESI

    bool sessionSaved = true;
    if (g_bSave_IsHotLapFile != 0xff) {
        switch (g_wGameFlow_ResumeStageFromSave) {
        case Stage_NetworkRace:
        case Stage_QuickRace:
        case Stage_QuickLaps:
        case Stage_Practice:
        case Stage_RaceWeekend:
            break;
        case Stage_BetweenRaces:
        case Stage_SeasonEnd:
            sessionSaved = false;      // saved between two races: only the season has to be restored
            break;
        case Stage_ChampionshipWeekend:
            if (trackIndex != 0) {
                runMenuCommand(UpdateStandings);
                runMenuCommand(ShowChampionshipTables);
            }
            break;
        default:
            return;
        }
    }
    if (sessionSaved && !restoreSavedSession()) {
        return;
    }
    callGame(0x00513ce1);   // GameFlow_EmptyHook_RetStub
    if (g_bSave_IsHotLapFile == 0xff) {
        reviewHotLap();
    } else {
        resumeSavedStage();
    }
}

static void selectDrivers() {
    if (g_nGameMode == Mode_QuickLaps) {
        quickLapsMode = 0xff;
        callGame(0x00511fcd);   // Menu_RunQuicklapsDriverSelect
        quickLapsMode = 0;
    } else {
        runMenuCommand(RunDriverSelect);
    }
}

// The main menu: resets the game flow state, runs the menu and the chosen item, and starts again. It
// never returns. Six items and "Quit" have case bodies that are routines of their own (0x005123a4 ...);
// each ends with a jump back to this routine, so nothing runs after such a call. The game is left through
// "Quit" (menu command 2), which jumps to the shutdown code 0x0053742d: that restores the stack pointer
// GameMain_InitRunMenuLoopAndClosedown (0x0053740d) saved and returns from there. The spec's stack
// arguments are the frame it finds: the return address of the call into the menu loop, the eight registers
// of its pushal and its own return address.
// Pinned in the test: the shutdown address and the saved stack pointer (0x008334d7, 0x008334d3), no screen
// fade (0x007a9791) and no GUI screens (0x00abc07c). The items that are routines of their own come last in
// a case. Not reached: the clamps of menu results above the last item and a negative track number.
// (Flow after gp4-decomp's note, deoka31.)
// FUNCTION: GP4 0x00512311
void __cdecl GameFlow_RunMainMenuLoop() {
    for (;;) {
        g_bGameFlow_MainMenuReached = 0xff;
        g_bNet_SessionState = 0;
        DAT_007c2e7e = 0;
        g_bSession_AbortToMainMenu = 0;
        clearSessionResume();
        g_bPreSessionMenu_NotCancelled_NoReader = 0xff;
        g_bGameFlow_IsChampionship_NoReader = 0;
        g_bSave_IsReplayOnlyFile = 0;
        g_dwOptionsMenu_EnabledItemMask = 0xffffff9f;

        gp4::Regs r = {};
        switch (runMenuCommand(RunMainMenu)) {
        case MainMenu_DriverSelect:
            selectDrivers();
            break;
        case MainMenu_Drive:
            drive();
            break;
        case MainMenu_LoadGame:
            loadGame();
            break;
        case MainMenu_Track:
            gp4::call_regs(0x005123b2, r);
            return;
        case MainMenu_RaceType:
            gp4::call_regs(0x005123a4, r);
            return;
        case MainMenu_Difficulty:
            gp4::call_regs(0x005123ef, r);
            return;
        case MainMenu_Link:
            gp4::call_regs(0x0051243c, r);
            return;
        case MainMenu_Options:
            gp4::call_regs(0x005123fd, r);
            return;
        case MainMenu_Info:
            gp4::call_regs(0x005124be, r);
            return;
        default:
            gp4::call_regs(0x00512407, r);   // quit
            return;
        }
    }
}
GP4_IMPL(0x00512311, GameFlow_RunMainMenuLoop, "cdecl(u32{=0x0053742d}, u32, u32, u32, u32, u32, u32, u32, u32, u32{=0x7ff0010d}) -> i32; globals=fuzz:i32+layout=state_0066d8c0+map_0040c43b+ring_0040c0ae+state_0040bec7+state_0040bce6+texttable_00835846; model=0x532112+0x532170+0x532354+0x532360+0x53243e+0x532590+0x532c61+0x532c9d+0x532fdd+0x532fe3+0x5331fb+0x5334ce+0x53350f+0x5335a6+0x535afe+0x5135be+0x43bd97+0x511023+0x5112af+0x5117d3+0x511810+0x511d87+0x511ed9+0x511fcd+0x512124+0x512f2a+0x51392a+0x513aa0+0x513b74+0x51d036+0x53c8af+0x53c8c8; gfields={0x007c31dc*22/1:u8[1..22],0x008334d3:u32{=0x0e1fefd4}, 0x008334d7:u32{=0x0053742d}, 0x007a9791:u8{=0}, 0x007a93b7:u8{=0,0xff,0xff}, 0x00932507:u8{=0,0xff}, 0x007aafd3:u8{=0,0xff}, 0x007aafd4:u8{=0,0xff,0xff}, 0x007aafd8:u8{=0,0xff}, 0x007ad894:u32[0..16], 0x007ad898:u32[0..5], 0x007ad8b2:u8{=0,0,0xff}, 0x007c2e84:u32[1..17], 0x007c2a48*22/1:u8{=0,0,0,0,0,0,0,0,0,0,1,2,3,4,5,6,7,8,9,10,0x81,0xc1}, 0x00abc07c:u32{=0}, 0x007a93e0:ptr[0x155f0]:{0x155e2:u8{=0,0xff}, 0x155e5:u8{=0,0xff}}}")
