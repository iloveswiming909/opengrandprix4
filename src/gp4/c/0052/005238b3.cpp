#include <gp4/gp4.h>

// The callees, by address (names from the ledger).
enum Callee : uint32_t {
    SessionLoop_EmptyHook_Driving = 0x0040f937,
    SessionLoop_EmptyHook_Replay = 0x0040f93a,
    SessionLoop_EmptyHook_LinkDriving = 0x0040f93d,
    SessionLoop_EmptyHook_LinkReplay = 0x0040f940,
    Sim_Tick = 0x0040f943,
    NetLinkStep_SessionUpdateAndSendInput = 0x0040f970,
    NetLinkStep_ReceivePartnerInput = 0x0040f984,
    NetLinkStep_CarsTickAndChecksum = 0x0040f98c,
    Session_OnLeave_ResetNetAndRestoreLaunchCtrlBit = 0x0040faab,
    NetMsg_ResetSendBuffer = 0x004453bc,
    NetSync_IsOwnPeerRemoved_CF = 0x00445a4c,
    TyreMarks_RebuildAllSegRecordsAndResetWindows = 0x0050ea5b,
    ViewCtx_LoadSlotToLive_CF = 0x0051006c,
    ViewCtx_StoreLiveToSlot = 0x00510309,
    Input_IsKeyDown_ZF = 0x00510e04,
    ScreenFade_FadeOutBlocking = 0x00510efb,
    ScreenFade_StartFadeInFromSavedPalette = 0x00510f05,
    ScreenFade_StepIfRunning = 0x00510f6b,
    LcdScreen_ForceFullRedraw = 0x00514dcf,
    Frame_UpdateAverageFrameTime = 0x00516c68,
    Sound_ResumeAll = 0x00518479,
    Sound_ResumeByReplayKey = 0x005188a6,
    Sound_StopAll = 0x005188bc,
    Input_BuildControlBits_KeysAndJoy = 0x0051d509,
    Replay_ToggleControlBarHidden_F9 = 0x0051d5f2,
    Replay_HandleControlKeys_F1toF8 = 0x0051d607,
    Input_ApplyControlSetsToPlayerCars = 0x0051d798,
    Input_ReapplyControlSetsAtSessionStartTime = 0x0051d7e2,
    Input_UpdatePlayerCarControls = 0x0051d856,
    NetLinkFrame_EndOfFrameJoyPoll = 0x0051d91d,
    NetLinkFrame_WaitStepAndJoyGap_HostRestartTimer = 0x0051d97c,
    NetLinkFrame_WaitStep_HostRestartTimer = 0x0051d9b4,
    NetLinkFrame_JoinerStoreFrameTime = 0x0051d9ee,
    NetLinkFrame_JoinerRestartTimer = 0x0051da02,
    Input_PollJoystickAxesIfMask = 0x0051da11,
    Race_ClassifyResultsIfRaceFinished = 0x0052046a,
    ReplayInput_PlaybackStep_CF = 0x00520717,
    ReplayInput_RecordPlayerCarToRing = 0x005207a9,
    ReplaySnap_UpdateSaveTriggers = 0x005209e6,
    ReplaySnap_RestoreCat3SlotIfCompleteAndResults = 0x00520cc1,
    ReplaySnap_RestoreSessionResultsBackup = 0x00520d28,
    Frame_PaceAndPresent = 0x00521229,
    Pause_HandleKeysWhileDriving = 0x005212dd,
    Pause_HandleKeysInReplayOrFrozen = 0x00521711,
    RaceKeys_HandleDrivingAidToggles = 0x0052244b,
    View_UpdateAndRenderView1AfterReplay = 0x005232fb,
    Session_PrepareEntry_FreshOrResume = 0x0052339e,
    Replay_ClearControlKeyFlags = 0x0052342c,
    Session_ShutdownOnLeave = 0x0052353b,
    Session_FrameInputAndControls = 0x00523573,
    Replay_PaceRewindSlowMotionAndJumps = 0x0052360a,
    View_LoadSecondViewIfActive = 0x0052369a,
    Session_StepAllViewsAndRender = 0x005236bb,
    Replay_StepAllViewsAndRender_CF = 0x00523770,
    Replay_RestoreBestLineAidAfterSnapshotLoad = 0x005240e6,
    Replay_StartFromLive_BackupLiveState = 0x00524131,
    Replay_StartFromSelectedCategory_NoLiveBackup = 0x005241f6,
    Particles_ResetAll = 0x00553941,
};

#define g_bView_Mode GP4_GLOBAL(uint8_t, 0x0066d7a4)
#define raceClock GP4_GLOBAL(uint32_t, 0x0066d814)
#define g_dwHotLapInput_WritePos GP4_GLOBAL(uint32_t, 0x0066d834)
#define g_wDrvAid_ActiveMask GP4_GLOBAL(uint16_t, 0x0066d8b4)
#define g_nReplay_LiveTimeAtEntry GP4_GLOBAL(int32_t, 0x00679b08)
#define g_nGameTime_MsPerStep GP4_GLOBAL(uint32_t, 0x00679b10)
#define g_anReplaySnap_CatHighestWrittenIdx GP4_ARRAY(int32_t, 0x00679b24)
#define g_nReplaySnap_SelectedCategory GP4_GLOBAL(int32_t, 0x00679b44)
#define g_bSession_PausedFlag GP4_GLOBAL(uint8_t, 0x00679b4e)
#define g_nRaceLoop_FrameCounter GP4_GLOBAL(uint32_t, 0x006f2bfc)
#define DAT_006f2c28 GP4_GLOBAL(uint8_t, 0x006f2c28)
#define g_bReplaySnap_SessionStartPending GP4_GLOBAL(uint8_t, 0x006f2f66)
#define g_dwTrackCam_ModeFlags GP4_GLOBAL(uint32_t, 0x006f3adc)
#define g_bFrame_ForceFullRedraw GP4_GLOBAL(uint8_t, 0x006f3b7c)
#define g_bNet_LeavePromptOpen GP4_GLOBAL(uint8_t, 0x007a8df9)
#define g_bNet_LocalLeaveRequest GP4_GLOBAL(uint8_t, 0x007a8dfa)
#define g_bNet_AllBackToSessionMenu GP4_GLOBAL(uint8_t, 0x007a8dfc)
#define g_bNet_BackToMenuRequest GP4_GLOBAL(uint8_t, 0x007a8dfd)
#define g_bNet_EndRaceForAll GP4_GLOBAL(uint8_t, 0x007a8dff)
#define g_bPlayerCar_InGarageOutsideRace GP4_GLOBAL(uint8_t, 0x007a90fc)
#define DAT_007a93b0 GP4_GLOBAL(uint8_t, 0x007a93b0)   // 0xff: repeat the hot lap; nothing in GP4 sets it
#define g_bNetLink_DataMismatch GP4_GLOBAL(uint8_t, 0x007a93b7)
#define g_nNetLink_JoyPollTime_fx16 GP4_GLOBAL(uint32_t, 0x007a93c0)
#define driverStatusEnabled GP4_GLOBAL(uint8_t, 0x007aafd4)   // two linked PCs
#define g_bNetLink_LinkLostFlag GP4_GLOBAL(uint8_t, 0x007aafd8)
#define g_bNet_SessionState GP4_GLOBAL(uint8_t, 0x007ab020)
#define g_wDrvAid_UserSelectedMask GP4_GLOBAL(uint16_t, 0x007ad892)
#define g_bSave_IsHotLapFile GP4_GLOBAL(uint8_t, 0x007c2e72)
#define g_bSave_IsReplayOnlyFile GP4_GLOBAL(uint8_t, 0x007c2e82)
#define sessionType GP4_GLOBAL(uint8_t, 0x007c2ea9)
#define g_bSession_ExitReasonBits GP4_GLOBAL(uint8_t, 0x007c2ead)
#define g_nHudMsg0_ShowUntilTime GP4_GLOBAL(uint32_t, 0x00852d48)
#define g_bPitLcd_GameFrozen GP4_GLOBAL(uint8_t, 0x00852d6a)
#define g_bReplay_PlaybackActive GP4_GLOBAL(uint8_t, 0x00852d8c)
#define g_bReplay_EnterRequest GP4_GLOBAL(uint8_t, 0x00852d8e)
#define g_bReplay_PlaybackMode GP4_GLOBAL(uint8_t, 0x00852d98)
#define g_bReplayKey_F8_Countdown GP4_GLOBAL(uint8_t, 0x00852d9d)
#define g_bReplay_RequestExit GP4_GLOBAL(uint8_t, 0x00852da4)
#define g_wDrvAid_ActiveMask_SavedForReplay GP4_GLOBAL(uint16_t, 0x00866e90)
#define g_wDrvAid_UserMask_SavedForReplay GP4_GLOBAL(uint16_t, 0x00866e92)
#define g_nScreenFade_FadeInStartTime GP4_GLOBAL(uint32_t, 0x0088f5ec)   // 0: no fade in is due
#define g_bSession_ResumeFromLoadedSave GP4_GLOBAL(uint8_t, 0x0088f635)
#define g_bSession_IsResumedEntry GP4_GLOBAL(uint8_t, 0x0088fdd6)
#define g_bNetSync_LocalKeyFlags GP4_GLOBAL(uint8_t, 0x008914e0)
#define g_bNetLink_LocalCarChecksum GP4_GLOBAL(uint8_t, 0x008914e2)
#define g_bPlayerCar_PartnerInGarageOutsideRace GP4_GLOBAL(uint8_t, 0x008914e3)
#define g_nFrameAvg_FrameTimeSum_fx16 GP4_GLOBAL(uint32_t, 0x00932438)
#define g_nFrameAvg_FrameCount GP4_GLOBAL(uint32_t, 0x0093243c)
#define DAT_00932540 GP4_GLOBAL(uint32_t, 0x00932540)
#define DAT_00932544 GP4_GLOBAL(uint32_t, 0x00932544)
#define DAT_0093394c GP4_GLOBAL(uint32_t, 0x0093394c)   // end time of a linked replay; nothing in GP4 sets it
#define g_bSound_CarUpdatesBlocked GP4_GLOBAL(uint8_t, 0x0095404c)
#define DAT_00954050 GP4_GLOBAL(uint8_t, 0x00954050)   // linked: a car tick ran, so the next frame is drawn

const uint8_t kOn = 0xff;
const uint8_t kExitToMenu = 0x10;          // g_bSession_ExitReasonBits
const uint8_t kKeyFlagLeave = 0x20;        // g_bNetSync_LocalKeyFlags
const uint8_t kNetRacing = 2;              // g_bNet_SessionState
const uint8_t kRaceSession = 0x80;         // sessionType
const uint32_t kTrackCamReset = 4;         // g_dwTrackCam_ModeFlags
const uint32_t kReplayMsgTime = 1500;      // ms

enum ReplayCategory { kCatHotLap = 1, kCatPeriodic = 2 };
enum VirtualKey { kKeyShift = 0x10, kKeyEscape = 0x1b, kKey1 = 0x31, kKey9 = 0x39, kKeyF = 0x46, kKeyU = 0x55 };

// The callees are hand-written and take or leave values in registers: one register file runs through them all.
static __forceinline void Call(gp4::Regs& r, uint32_t callee) {
    gp4::call_regs(callee, r);
}

static __forceinline bool CallCF(gp4::Regs& r, uint32_t callee) {
    gp4::call_regs(callee, r);
    return (r.eflags & gp4::CF) != 0;
}

static bool IsKeyDown(gp4::Regs& r, uint32_t key) {
    r.ecx = key;
    gp4::call_regs(Input_IsKeyDown_ZF, r);
    return (r.eflags & gp4::ZF) != 0;
}

static void CountFrame() {
    ++g_nRaceLoop_FrameCounter;
    DAT_00932540 = 0;
    DAT_00932544 = 0;
}

// Runs the screen fade, and starts the fade in when its time has come.
static void StepScreenFade(gp4::Regs& r) {
    Call(r, ScreenFade_StepIfRunning);
    const uint32_t start = g_nScreenFade_FadeInStartTime;
    if (start != 0 && static_cast<int32_t>(raceClock - start) >= 0) {
        g_nScreenFade_FadeInStartTime = 0;
        Call(r, ScreenFade_StartFadeInFromSavedPalette);
    }
}

static bool ReplayRequested() {
    return g_bReplay_EnterRequest != 0 && g_anReplaySnap_CatHighestWrittenIdx[kCatPeriodic] >= 0;
}

static void ShowReplayMessageAndStoreView(gp4::Regs& r) {
    g_nHudMsg0_ShowUntilTime = raceClock + kReplayMsgTime;
    Call(r, Sound_ResumeAll);
    if (g_bView_Mode == 0) Call(r, LcdScreen_ForceFullRedraw);
    r.eax = 1;
    Call(r, ViewCtx_StoreLiveToSlot);
}

// The player leaves the replay (a replay file has no live session to go back to), or it has caught up with the
// live time. Holding F skips the last step.
static bool ReplayReachedLive(gp4::Regs& r) {
    if (g_bSave_IsReplayOnlyFile == 0) {
        if (g_bReplay_RequestExit == kOn) return true;
        if (IsKeyDown(r, kKeyEscape)) return true;
    }
    uint32_t time = raceClock;
    if (IsKeyDown(r, kKeyF)) time += g_nGameTime_MsPerStep + 1;
    return static_cast<int32_t>(time) >= g_nReplay_LiveTimeAtEntry;
}

static void StopPlayback(gp4::Regs& r) {
    g_bReplay_PlaybackActive = 0;
    Call(r, Sound_ResumeByReplayKey);
    g_bReplayKey_F8_Countdown = 0;
}

static void ReturnToLiveDriving(gp4::Regs& r) {
    g_bReplay_PlaybackMode = 0;
    Call(r, Particles_ResetAll);
}

// ---------------------------------------------------------------- one PC (or a network session)

static void DrivingFrameStart(gp4::Regs& r) {
    Call(r, SessionLoop_EmptyHook_Driving);
    CountFrame();
    StepScreenFade(r);
    Call(r, Session_FrameInputAndControls);
}

// Network race: Shift+U asks for the menu, Escape opens the leave prompt, 1 confirms it and 9 closes it.
static bool NetSessionLeft(gp4::Regs& r) {
    if (g_bNet_EndRaceForAll == kOn) return true;
    if (g_bNet_AllBackToSessionMenu != kOn) {
        if (IsKeyDown(r, kKeyShift) && IsKeyDown(r, kKeyU)) {
            g_bNet_BackToMenuRequest = kOn;
            return false;
        }
        if (g_bNet_LeavePromptOpen != kOn) {
            if (IsKeyDown(r, kKeyEscape)) g_bNet_LeavePromptOpen = kOn;
            return false;
        }
        if (g_bNet_LocalLeaveRequest != kOn) {
            if (IsKeyDown(r, kKey1)) {
                g_bNet_LocalLeaveRequest = kOn;
            } else if (IsKeyDown(r, kKey9)) {
                g_bNet_LeavePromptOpen = 0;
                g_bNet_LocalLeaveRequest = 0;
            }
            return false;
        }
        if (!CallCF(r, NetSync_IsOwnPeerRemoved_CF)) return false;   // the others have not let go yet
    }
    g_bSession_ExitReasonBits |= kExitToMenu;
    return true;
}

static bool SessionLeft(gp4::Regs& r) {
    if (g_bNet_SessionState == kNetRacing) return NetSessionLeft(r);
    if (g_bSession_ExitReasonBits != 0) return true;
    if (!IsKeyDown(r, kKeyEscape)) return false;
    g_bSession_ExitReasonBits |= kExitToMenu;
    return true;
}

static void StartReplay(gp4::Regs& r, bool hotLap) {
    g_wDrvAid_ActiveMask_SavedForReplay = g_wDrvAid_ActiveMask;
    g_wDrvAid_UserMask_SavedForReplay = g_wDrvAid_UserSelectedMask;
    Call(r, Sound_StopAll);
    if (hotLap) {
        g_nReplaySnap_SelectedCategory = kCatHotLap;
        Call(r, Replay_StartFromSelectedCategory_NoLiveBackup);
        g_dwHotLapInput_WritePos = 0;
    } else {
        g_nReplaySnap_SelectedCategory = kCatPeriodic;
        Call(r, Replay_StartFromLive_BackupLiveState);
    }
    g_nFrameAvg_FrameCount = 0;
    g_nFrameAvg_FrameTimeSum_fx16 = 0;
    Call(r, Replay_RestoreBestLineAidAfterSnapshotLoad);
    g_bReplay_PlaybackMode = 1;
    g_dwTrackCam_ModeFlags |= kTrackCamReset;
    Call(r, Particles_ResetAll);
    Call(r, TyreMarks_RebuildAllSegRecordsAndResetWindows);
    ShowReplayMessageAndStoreView(r);
}

// Plays the replay. True: it stopped at the live time or at the player's wish; false: its input data ended, or
// Escape left a hot lap file.
static bool PlayReplay(gp4::Regs& r) {
    for (;;) {
        Call(r, Replay_PaceRewindSlowMotionAndJumps);
        Call(r, SessionLoop_EmptyHook_Replay);
        CountFrame();
        StepScreenFade(r);
        Call(r, Input_BuildControlBits_KeysAndJoy);
        if (g_bSave_IsHotLapFile != kOn) {
            Call(r, Replay_ToggleControlBarHidden_F9);
            Call(r, Replay_HandleControlKeys_F1toF8);
        }
        if (CallCF(r, ReplayInput_PlaybackStep_CF)) return false;
        Call(r, Input_ReapplyControlSetsAtSessionStartTime);
        Call(r, RaceKeys_HandleDrivingAidToggles);
        if (g_bSave_IsHotLapFile == kOn) {
            if (IsKeyDown(r, kKeyEscape)) {
                g_bSession_ExitReasonBits |= kExitToMenu;
                return false;
            }
        } else if (ReplayReachedLive(r)) {
            StopPlayback(r);
            return true;
        }
        Call(r, Pause_HandleKeysInReplayOrFrozen);
        Call(r, View_LoadSecondViewIfActive);
        Call(r, Sim_Tick);
        if (!CallCF(r, Replay_StepAllViewsAndRender_CF)) Call(r, Frame_PaceAndPresent);
        Call(r, Frame_UpdateAverageFrameTime);
    }
}

// Kept out of line: the compiler would merge the two restore calls and hide this callee's address.
static __declspec(noinline) void RestoreResultsOnly(gp4::Regs& r) {
    Call(r, ReplaySnap_RestoreSessionResultsBackup);
}

// Watches the hot lap, or a replay of the live session. False: the session was left.
static bool WatchReplay(gp4::Regs& r, bool hotLap) {
    for (;;) {
        if (hotLap && (g_bSession_ExitReasonBits & kExitToMenu) != 0) {
            g_bReplay_PlaybackActive = 0;
            DAT_006f2c28 = 0;
            g_bSound_CarUpdatesBlocked = 0x80;
            Call(r, Sound_StopAll);
            g_bSession_ResumeFromLoadedSave = 0;
            return false;
        }
        StartReplay(r, hotLap);
        if (PlayReplay(r)) break;
        if (DAT_007a93b0 != kOn) {
            g_bSession_PausedFlag = 0x80;
            break;
        }
        hotLap = true;
    }
    if (g_bSave_IsReplayOnlyFile != 0) {
        RestoreResultsOnly(r);
    } else {
        Call(r, ReplaySnap_RestoreCat3SlotIfCompleteAndResults);
    }
    Call(r, View_UpdateAndRenderView1AfterReplay);
    Call(r, Frame_PaceAndPresent);
    Call(r, Replay_ClearControlKeyFlags);
    Call(r, Sound_ResumeByReplayKey);
    ReturnToLiveDriving(r);
    return true;
}

static void RunLocalSession(gp4::Regs& r) {
    bool skipFrameStart;   // the first pass, and the one after a replay, begin at the pause keys
    if (g_bSave_IsReplayOnlyFile == kOn) {
        GP4_GLOBAL(uint16_t, 0x0088f635) = 0;   // g_bSession_ResumeFromLoadedSave and the byte after it
        GP4_GLOBAL(uint16_t, 0x00679b4e) = 0;   // g_bSession_PausedFlag and the byte after it
        skipFrameStart = true;
    } else {
        if (g_bSave_IsHotLapFile == kOn) g_bSession_PausedFlag = 0x80;
        skipFrameStart = g_bSession_IsResumedEntry == kOn;
    }
    for (;;) {
        if (!skipFrameStart) DrivingFrameStart(r);
        Call(r, Pause_HandleKeysWhileDriving);

        const bool hotLap = g_bSave_IsHotLapFile == kOn;
        if (hotLap || ((g_bSession_ExitReasonBits & kExitToMenu) == 0 && ReplayRequested())) {
            if (!WatchReplay(r, hotLap)) return;
            skipFrameStart = true;
            continue;
        }
        if (SessionLeft(r)) {
            r.eax = 1;
            Call(r, ViewCtx_LoadSlotToLive_CF);
            Call(r, Session_ShutdownOnLeave);
            return;
        }
        Call(r, View_LoadSecondViewIfActive);
        Call(r, Sim_Tick);
        Call(r, Session_StepAllViewsAndRender);
        Call(r, Frame_PaceAndPresent);
        skipFrameStart = false;
    }
}

// ---------------------------------------------------------------- two linked PCs

// End of a linked frame: the joiner stores its frame time, the partner's input arrives, the joiner's timer restarts.
static void FinishLinkedFrame(gp4::Regs& r) {
    Call(r, View_LoadSecondViewIfActive);
    Call(r, NetLinkFrame_JoinerStoreFrameTime);
    Call(r, NetLinkStep_ReceivePartnerInput);
    Call(r, NetLinkFrame_JoinerRestartTimer);
}

static void LinkedDrivingFrame(gp4::Regs& r) {
    Call(r, SessionLoop_EmptyHook_LinkDriving);
    CountFrame();
    Call(r, NetMsg_ResetSendBuffer);
    StepScreenFade(r);
    Call(r, Input_ReapplyControlSetsAtSessionStartTime);
    Call(r, ReplaySnap_UpdateSaveTriggers);
    Call(r, Input_BuildControlBits_KeysAndJoy);
    Call(r, NetLinkFrame_WaitStepAndJoyGap_HostRestartTimer);
    Call(r, Input_UpdatePlayerCarControls);
    Call(r, RaceKeys_HandleDrivingAidToggles);
    Call(r, ReplayInput_RecordPlayerCarToRing);
    Call(r, View_LoadSecondViewIfActive);
    Call(r, NetLinkStep_SessionUpdateAndSendInput);
    if (DAT_00954050 != 0) {
        Call(r, Session_StepAllViewsAndRender);
        Call(r, Frame_PaceAndPresent);
    }
    FinishLinkedFrame(r);
}

static void LeaveLinkedReplay() {
    g_bNetSync_LocalKeyFlags |= kKeyFlagLeave;
    g_bSession_ExitReasonBits = kExitToMenu;
}

// Both PCs watch the replay. True: back to live driving; false: the session ends.
static bool WatchLinkedReplay(gp4::Regs& r) {
    DAT_00954050 = 0;
    g_bReplay_PlaybackMode = 1;
    g_nReplaySnap_SelectedCategory = kCatPeriodic;
    Call(r, Sound_StopAll);
    Call(r, Replay_StartFromLive_BackupLiveState);
    Call(r, TyreMarks_RebuildAllSegRecordsAndResetWindows);
    g_dwTrackCam_ModeFlags |= kTrackCamReset;
    Call(r, Particles_ResetAll);
    ShowReplayMessageAndStoreView(r);
    for (;;) {
        Call(r, SessionLoop_EmptyHook_LinkReplay);
        CountFrame();
        Call(r, NetMsg_ResetSendBuffer);
        StepScreenFade(r);
        Call(r, Input_BuildControlBits_KeysAndJoy);
        Call(r, NetLinkFrame_WaitStep_HostRestartTimer);
        Call(r, ReplayInput_PlaybackStep_CF);
        Call(r, Input_ReapplyControlSetsAtSessionStartTime);
        Call(r, RaceKeys_HandleDrivingAidToggles);
        Call(r, View_LoadSecondViewIfActive);
        Call(r, NetLinkStep_SessionUpdateAndSendInput);
        if (DAT_00954050 != 0) {
            Call(r, Replay_StepAllViewsAndRender_CF);
            Call(r, Frame_PaceAndPresent);
        }
        FinishLinkedFrame(r);
        if (ReplayReachedLive(r)) {
            StopPlayback(r);
            Call(r, ReplaySnap_RestoreCat3SlotIfCompleteAndResults);
            ReturnToLiveDriving(r);
            return true;
        }
        if (g_bNetLink_DataMismatch == kOn) {
            LeaveLinkedReplay();
            return false;
        }
        Call(r, Pause_HandleKeysInReplayOrFrozen);
        Call(r, View_LoadSecondViewIfActive);
        Call(r, NetLinkStep_CarsTickAndChecksum);
        if (raceClock >= DAT_0093394c) {
            LeaveLinkedReplay();
            return false;
        }
        DAT_00954050 = 0x80;
    }
}

static void LeaveLinkedSession(gp4::Regs& r) {
    Call(r, Session_OnLeave_ResetNetAndRestoreLaunchCtrlBit);
    DAT_006f2c28 = 0;
    g_bSound_CarUpdatesBlocked = 0x80;
    Call(r, Sound_StopAll);
    if (sessionType == kRaceSession) Call(r, Race_ClassifyResultsIfRaceFinished);
    Call(r, ScreenFade_FadeOutBlocking);
    g_bSession_ResumeFromLoadedSave = 0;
}

static void RunLinkedSession(gp4::Regs& r) {
    DAT_00954050 = 0;
    g_bNetLink_LocalCarChecksum = 0;
    Call(r, NetMsg_ResetSendBuffer);
    Call(r, Input_PollJoystickAxesIfMask);
    g_nNetLink_JoyPollTime_fx16 = 0;
    bool skipFrameStart = g_bSession_IsResumedEntry == kOn;
    for (;;) {
        if (!skipFrameStart) LinkedDrivingFrame(r);
        Call(r, Pause_HandleKeysWhileDriving);
        if ((g_bNetSync_LocalKeyFlags & kKeyFlagLeave) == 0 && ReplayRequested() && WatchLinkedReplay(r)) {
            skipFrameStart = true;
            continue;
        }
        if (g_bNetLink_LinkLostFlag == kOn) {
            g_bNetSync_LocalKeyFlags |= kKeyFlagLeave;
            g_bSession_ExitReasonBits |= kExitToMenu;
        }
        if ((g_bNetSync_LocalKeyFlags & kKeyFlagLeave) != 0) {
            LeaveLinkedSession(r);
            return;
        }
        Call(r, View_LoadSecondViewIfActive);
        Call(r, NetLinkFrame_EndOfFrameJoyPoll);
        Call(r, NetLinkStep_CarsTickAndChecksum);
        if (g_bPitLcd_GameFrozen == 0) DAT_00954050 = 0x80;
        skipFrameStart = false;
    }
}

// The loop of a running session: driving, and the replays watched from it, until the player leaves. The sub-loops,
// the simulation step and the renderer are compared at the call boundary (model=, contracts in
// specs/callee_models.json). Pinned: no player car (0x0066d820 = 0), so the accepted input helpers take their short
// path.
// FUNCTION: GP4 0x005238b3
void __cdecl Session_MainLoop(gp4::Regs* regs) {
    gp4::Regs& r = *regs;
    r.st_in = 0;
    r.st_out = 0;
    r.st_xin_mask = 0;
    r.st_xout_mask = 0;

    Call(r, Session_PrepareEntry_FreshOrResume);
    g_bReplaySnap_SessionStartPending = 0;
    if (g_anReplaySnap_CatHighestWrittenIdx[0] == -1) g_bReplaySnap_SessionStartPending = kOn;
    g_bFrame_ForceFullRedraw = kOn;
    g_bPlayerCar_InGarageOutsideRace = 0;
    g_bPlayerCar_PartnerInGarageOutsideRace = 0;
    Call(r, Input_ApplyControlSetsToPlayerCars);
    g_nScreenFade_FadeInStartTime = raceClock + 1;

    if (driverStatusEnabled == 0) {
        RunLocalSession(r);
    } else {
        RunLinkedSession(r);
    }
}
GP4_IMPL(0x005238b3, Session_MainLoop, "regs() -> (eax, ebx, ecx, edx, esi, edi, ebp); gfields={0x007aafd4:u8{=0,1,0xff},0x007c2e72:u8{=0,0,0,0xff}, 0x007c2e82:u8{=0,0,0,0,1,0xff}, 0x007ab020:u8{=0,2}, 0x007a93b0:u8{=0,0,0xff}, 0x0062f8ee:u8{=0,0xff}, 0x007c2ea9:u8{=0x80,1}, 0x0093394c:u32{=0,5000,0x80000000,0xffffffff,0xffffffff}, 0x00a53ad0:u32{=0,1}, 0x007aafdb:u8{=0,1}, 0x007ad8b8:u32{=0x51e,0x666}, 0x00852d6a:u8{=0,0x80}, 0x00852da4:u8{=0,0,0,0xff}, 0x008245a2:u8{=0,1}, 0x008245a3:u8{=0,0,0,8}, 0x008245a6:u8{=0,2}, 0x008245a7:u8{=0,2}, 0x008245a8:u8{=0,0x40}, 0x008245aa:u8{=0,0x20}}; model=0x52339e+0x523573+0x5212dd+0x521711+0x40f943+0x40f970+0x40f984+0x40f98c+0x5236bb+0x523770+0x5232fb+0x52244b+0x52360a+0x524131+0x5241f6+0x521229+0x510efb+0x51d509+0x51d607+0x51d856+0x51d91d+0x51d97c+0x51d9b4+0x5209e6+0x520cc1+0x520717+0x52353b+0x40faab+0x52046a+0x50ea5b")
