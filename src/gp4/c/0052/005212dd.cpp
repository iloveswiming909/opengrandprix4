#include <gp4/gp4.h>

// The callees, by address (names from the ledger).
enum Callee : uint32_t {
    NetMsg_ExchangePauseState = 0x0044535c,
    FUN_00480fb0 = 0x00480fb0,   // renders the queued texts and sprites
    FUN_004a5f90 = 0x004a5f90,   // waits while the display is lost, then asks to leave
    FUN_004a60b0 = 0x004a60b0,   // pumps the pending messages, returns 0
    Win_PumpPendingMessages = 0x005086b0,
    Input_IsKeyDown_ZF = 0x00510e04,
    Input_IsKeyNewlyPressed_ZF = 0x00510e2d,
    ScreenFade_FadeInFromSavedPaletteBlocking = 0x00510eea,
    SkyMess_PutTextBlock_RemovedStub = 0x0051734c,
    ReplayBar_DrawControlButtons = 0x005178bc,
    ReplayBar_DrawTimeBarAndJumpMarks = 0x00517ab9,
    Sound_ResumeAll = 0x00518479,
    Sound_StopAll = 0x005188bc,
    HudMsg_TryActivateBit_CF = 0x0051d187,
    Frame_PresentToScreen = 0x0051d1a8,
    FFB_ZeroAllForces = 0x0051e4c5,
    Replay_ClearControlKeyFlags = 0x0052342c,
    Replay_MarkUnavailableControlButtons = 0x00523473,
    Timer_QPC_GetElapsedSec16_16 = 0x0054e6af,
};

#define g_bView_Mode GP4_GLOBAL(uint8_t, 0x0066d7a4)
#define g_bSession_PausedFlag GP4_GLOBAL(uint8_t, 0x00679b4e)
#define g_nCarCam_PositionIndex GP4_GLOBAL(uint32_t, 0x00679bdc)
#define g_dwView_CockpitCarPtr GP4_GLOBAL(uint32_t, 0x00679d2c)
#define g_dwView_FocusCarPtr GP4_GLOBAL(uint32_t, 0x00679d30)
#define DAT_006f2c28 GP4_GLOBAL(uint8_t, 0x006f2c28)
#define g_bFrame_ForceFullRedraw GP4_GLOBAL(uint8_t, 0x006f3b7c)
#define g_bFrame_ForceFullRedrawB_NoReader GP4_GLOBAL(uint8_t, 0x006f3b7d)
#define g_bNet_PauseToggle GP4_GLOBAL(uint8_t, 0x007a8dfb)
#define g_nScreenFade_StepsRemaining GP4_GLOBAL(uint32_t, 0x007a9780)
#define g_bScreenFade_IsFadedIn GP4_GLOBAL(uint8_t, 0x007a9791)
#define driverStatusEnabled GP4_GLOBAL(uint8_t, 0x007aafd4)   // two linked PCs
#define g_bNet_SessionState GP4_GLOBAL(uint8_t, 0x007ab020)
#define g_bGfx_D3DModeFlag_AlwaysFF GP4_GLOBAL(uint8_t, 0x007ad869)
#define g_bSave_IsHotLapFile GP4_GLOBAL(uint8_t, 0x007c2e72)
#define g_bSave_IsReplayOnlyFile GP4_GLOBAL(uint8_t, 0x007c2e82)
#define g_bSession_ExitReasonBits GP4_GLOBAL(uint8_t, 0x007c2ead)
#define g_dwPause_SavedFocusCarPtr GP4_GLOBAL(uint32_t, 0x00852d2c)
#define g_dwViewReq_FocusCarPtr GP4_GLOBAL(uint32_t, 0x00852d3c)
#define g_nPause_SavedCarCamPosIndex GP4_GLOBAL(uint32_t, 0x00852d40)
#define g_bViewReq_ViewMode GP4_GLOBAL(uint8_t, 0x00852d57)
#define g_bViewReq_RequestBits GP4_GLOBAL(uint8_t, 0x00852d5c)
#define g_bPause_SavedViewMode GP4_GLOBAL(uint8_t, 0x00852d60)
#define g_dwHudMsg_ActiveBits GP4_GLOBAL(uint32_t, 0x00852d64)
#define g_bHud_RedrawRequest GP4_GLOBAL(uint8_t, 0x00852d70)
#define g_bReplay_EnterRequest GP4_GLOBAL(uint8_t, 0x00852d8e)
#define g_bPitLcd_FreezeScreenActive GP4_GLOBAL(uint8_t, 0x00852d99)
#define g_bReplayKey_F5_RewindFlag GP4_GLOBAL(uint8_t, 0x00852d9f)
#define g_bReplayKey_F6_RewindFlag GP4_GLOBAL(uint8_t, 0x00852da0)
#define g_bReplay_PauseHeld GP4_GLOBAL(uint8_t, 0x00852da1)
#define g_bReplayKey_F3_Flag GP4_GLOBAL(uint8_t, 0x00852da2)
#define g_bReplay_PauseKeyVK GP4_GLOBAL(uint8_t, 0x00852dec)
#define g_bPause_KeyReleaseLatch GP4_GLOBAL(uint8_t, 0x00852df9)   // set until the pause key is seen released
#define g_nScreenFade_FadeInStartTime GP4_GLOBAL(uint32_t, 0x0088f5ec)   // 0: no fade in is due
#define g_bSession_ResumeFromLoadedSave GP4_GLOBAL(uint8_t, 0x0088f635)
#define DAT_0088fd9d GP4_GLOBAL(uint8_t, 0x0088fd9d)
#define g_bNetSync_LocalKeyFlags GP4_GLOBAL(uint8_t, 0x008914e0)
#define g_apLang3d_TextBlockPtrs GP4_ARRAY(uint32_t, 0x00891bd0)
#define DAT_00933944 GP4_GLOBAL(uint32_t, 0x00933944)
#define DAT_00933948 GP4_GLOBAL(uint32_t, 0x00933948)

enum : uint8_t {
    kOn = 0xff,
    kRequested = 0x80,
    kReplayKeyUnavailable = 0x80,   // g_bReplayKey_F5/F6_RewindFlag: greyed out
    // g_bSession_ExitReasonBits
    kExitToMenu = 0x10,
    kExitToGarage = 0x80,
    // g_bNetSync_LocalKeyFlags, exchanged between the two linked PCs
    kKeyFlagGarage = 0x01,
    kKeyFlagReplay = 0x10,
    kKeyFlagLeave = 0x20,
    kKeyFlagPause = 0x40,
};

enum VirtualKey : uint16_t {
    kVkEscape = 0x1b,
    kVkR = 0x52,
    kVkS = 0x53,
    kVkNumpad5 = 0x65,
    kVkF1 = 0x70,
    kVkF3 = 0x72,
    kVkF5 = 0x74,
    kVkF6 = 0x75,
};

static const uint32_t kHudMsgBitPause = 1;       // bit 1 of g_dwHudMsg_ActiveBits
static const uint32_t kTextBlockPause = 0x35;
static const uint32_t kFifthOfASecond = 0x32;    // in 1/256 s

static void Call(gp4::Regs& r, Callee callee) { gp4::call_regs(callee, r); }

// pushal / call / popal: the callee leaves no register behind.
static void CallPreserved(const gp4::Regs& r, Callee callee) {
    gp4::Regs scratch = r;
    gp4::call_regs(callee, scratch);
}

static bool ZeroFlag(const gp4::Regs& r) { return (r.eflags & gp4::ZF) != 0; }

static bool IsKeyDown(gp4::Regs& r, uint16_t key) {
    r.ecx = (r.ecx & 0xffff0000u) | key;
    Call(r, Input_IsKeyDown_ZF);
    return ZeroFlag(r);
}

static bool IsPauseKeyDown(gp4::Regs& r) {
    r.ecx = (r.ecx & 0xffffff00u) | g_bReplay_PauseKeyVK;
    Call(r, Input_IsKeyDown_ZF);
    return ZeroFlag(r);
}

static bool IsPauseKeyNewlyPressed(gp4::Regs& r) {
    r.ecx = (r.ecx & 0xffffff00u) | g_bReplay_PauseKeyVK;
    Call(r, Input_IsKeyNewlyPressed_ZF);
    return ZeroFlag(r);
}

static bool IsKeyNewlyPressed(gp4::Regs& r, uint16_t key) {
    r.ecx = (r.ecx & 0xffff0000u) | key;
    Call(r, Input_IsKeyNewlyPressed_ZF);
    return ZeroFlag(r);
}

static void FinishFadeIn(gp4::Regs& r) {
    if (g_nScreenFade_StepsRemaining != 0 || g_bScreenFade_IsFadedIn == 0) {
        Call(r, ScreenFade_FadeInFromSavedPaletteBlocking);
        g_nScreenFade_FadeInStartTime = 0;
    }
}

static void RequestRedraw() {
    g_bFrame_ForceFullRedraw = kOn;
    g_bFrame_ForceFullRedrawB_NoReader = kOn;
    g_bHud_RedrawRequest = kRequested;
}

static void RequestReplay() {
    g_bReplay_EnterRequest = kRequested;
    RequestRedraw();
}

// The view at the start of the pause; RestoreView requests it again at the end.
static void SaveView(gp4::Regs& r) {
    g_dwPause_SavedFocusCarPtr = g_dwView_FocusCarPtr;
    r.eax = (r.eax & 0xffffff00u) | g_bView_Mode;
    g_bPause_SavedViewMode = static_cast<uint8_t>(r.eax);
    g_nPause_SavedCarCamPosIndex = g_nCarCam_PositionIndex;
}

static void RestoreView(gp4::Regs& r) {
    g_dwHudMsg_ActiveBits = 0;
    g_dwViewReq_FocusCarPtr = g_dwPause_SavedFocusCarPtr;
    r.eax = (r.eax & 0xffffff00u) | g_bPause_SavedViewMode;
    g_bViewReq_ViewMode = static_cast<uint8_t>(r.eax);
    g_bViewReq_RequestBits = 0;
    g_nCarCam_PositionIndex = g_nPause_SavedCarCamPosIndex;
    RequestRedraw();
}

enum PauseStart { kNoPause, kPauseWithScreen, kPauseWithoutScreen };

static PauseStart PauseWanted(gp4::Regs& r) {
    if (g_bSession_ResumeFromLoadedSave != 0) {   // a loaded game starts paused
        SaveView(r);
        g_bSession_ResumeFromLoadedSave = 0;
        return kPauseWithScreen;
    }
    if (g_bReplay_EnterRequest != 0) {   // back from the replay that the pause asked for
        g_bReplay_EnterRequest = 0;
        return kPauseWithScreen;
    }
    if (g_bSession_PausedFlag != 0) return kPauseWithScreen;

    SaveView(r);
    if (driverStatusEnabled != 0) {
        return (g_bNetSync_LocalKeyFlags & kKeyFlagPause) != 0 ? kPauseWithScreen : kNoPause;
    }
    if (g_bPause_KeyReleaseLatch != 0) {
        if (!IsPauseKeyDown(r)) g_bPause_KeyReleaseLatch = 0;
        return kNoPause;
    }
    // Numpad 5 with S: pause without the pause screen, for screenshots.
    if (IsKeyDown(r, kVkNumpad5) && IsKeyDown(r, kVkS)) return kPauseWithoutScreen;
    return IsPauseKeyDown(r) ? kPauseWithScreen : kNoPause;
}

static void DrawPauseScreen(gp4::Regs& r) {
    DAT_0088fd9d = 2;
    r.eax = kHudMsgBitPause;
    g_dwHudMsg_ActiveBits &= ~(1u << kHudMsgBitPause);
    Call(r, HudMsg_TryActivateBit_CF);
    if (g_bSave_IsHotLapFile != kOn) {
        if (g_bGfx_D3DModeFlag_AlwaysFF != 0) Call(r, FUN_004a60b0);
        Call(r, Replay_MarkUnavailableControlButtons);
        g_bReplay_PauseHeld = kOn;
        g_bReplayKey_F3_Flag = 0;
        Call(r, ReplayBar_DrawControlButtons);
        Call(r, ReplayBar_DrawTimeBarAndJumpMarks);
    }
    if (g_bGfx_D3DModeFlag_AlwaysFF != 0) Call(r, FUN_004a60b0);
    r.eax = g_apLang3d_TextBlockPtrs[kTextBlockPause];
    Call(r, SkyMess_PutTextBlock_RemovedStub);
    DAT_0088fd9d = 0x80;
    Call(r, FUN_00480fb0);
    Call(r, Frame_PresentToScreen);
}

static uint32_t ElapsedTime(gp4::Regs& r) {   // in 1/256 s
    Call(r, Timer_QPC_GetElapsedSec16_16);
    return r.eax >> 8;
}

static void WaitFifthOfASecond(gp4::Regs& r) {
    gp4::Regs start = r;
    r.edx = ElapsedTime(start) + kFifthOfASecond;
    do {
        r.eax = ElapsedTime(r) - r.edx;
    } while (static_cast<int32_t>(r.eax) < 0);
}

enum PauseStep { kStayPaused, kEndPause, kLeaveSession, kWatchReplay };

// Two linked PCs: the pause ends or goes on for both, by the exchanged key flags.
static PauseStep LinkedPauseStep(gp4::Regs& r) {
    Call(r, NetMsg_ExchangePauseState);
    if ((g_bNetSync_LocalKeyFlags & kKeyFlagLeave) != 0) {
        g_bSession_ExitReasonBits |= kExitToMenu;
        return kLeaveSession;
    }
    if ((g_bNetSync_LocalKeyFlags & kKeyFlagReplay) != 0) return kWatchReplay;
    if ((g_bNetSync_LocalKeyFlags & kKeyFlagGarage) != 0) {
        WaitFifthOfASecond(r);
        g_bSession_ExitReasonBits |= kExitToGarage;
        g_bNetSync_LocalKeyFlags |= kKeyFlagLeave;
        return kEndPause;
    }
    return (g_bNetSync_LocalKeyFlags & kKeyFlagPause) != 0 ? kEndPause : kStayPaused;
}

static PauseStep LocalPauseStep(gp4::Regs& r) {
    if (IsKeyDown(r, kVkEscape)) {
        g_dwHudMsg_ActiveBits = 0;
        g_bSession_ExitReasonBits |= kExitToMenu;
        return kLeaveSession;
    }
    if (IsKeyNewlyPressed(r, kVkF1)) {
        Call(r, Replay_ClearControlKeyFlags);
        return kWatchReplay;
    }
    if (IsKeyDown(r, kVkF6) && (g_bReplayKey_F6_RewindFlag & kReplayKeyUnavailable) == 0) {
        Call(r, Replay_ClearControlKeyFlags);
        g_bReplayKey_F6_RewindFlag = 1;
        return kWatchReplay;
    }
    if (IsKeyDown(r, kVkF5) && (g_bReplayKey_F5_RewindFlag & kReplayKeyUnavailable) == 0) {
        Call(r, Replay_ClearControlKeyFlags);
        g_bReplayKey_F5_RewindFlag = 1;
        return kWatchReplay;
    }
    if (IsKeyDown(r, kVkF3)) {
        Call(r, Replay_ClearControlKeyFlags);
        g_bReplayKey_F3_Flag = 1;
        return kWatchReplay;
    }
    if (IsKeyDown(r, kVkR)) {
        Call(r, Replay_ClearControlKeyFlags);
        return kWatchReplay;
    }
    return IsPauseKeyDown(r) ? kEndPause : kStayPaused;
}

static PauseStep StayPaused(gp4::Regs& r) {
    Call(r, Sound_StopAll);
    Call(r, FFB_ZeroAllForces);
    DAT_006f2c28 = 0;
    g_bPitLcd_FreezeScreenActive = 0;
    // The key press that started the pause must not end it.
    while (driverStatusEnabled == 0) {
        CallPreserved(r, Win_PumpPendingMessages);
        if (!IsPauseKeyDown(r)) break;
    }

    for (;;) {
        CallPreserved(r, FUN_004a5f90);
        if ((g_bSession_ExitReasonBits & kExitToMenu) != 0) return kLeaveSession;
        CallPreserved(r, Win_PumpPendingMessages);
        DAT_00933944 = DAT_00933948;
        g_bSession_PausedFlag = kRequested;
        CallPreserved(r, Win_PumpPendingMessages);
        FinishFadeIn(r);
        PauseStep step = driverStatusEnabled != 0 ? LinkedPauseStep(r) : LocalPauseStep(r);
        if (step != kStayPaused) return step;
    }
}

// The pause of a running session, called once per frame while driving: returns at once without a pause key, else
// it stays here until the player goes on, leaves the session, or asks for the replay. The drawing and window
// routines are compared at the call boundary (model=, contracts in specs/callee_models.json).
// FUNCTION: GP4 0x005212dd
void __cdecl Pause_HandleKeysWhileDriving(gp4::Regs* regs) {
    gp4::Regs& r = *regs;
    if (g_bSave_IsReplayOnlyFile == kOn) {   // nothing to drive: back to the replay, or out of the session after it
        if (g_bReplay_EnterRequest == 0) {
            FinishFadeIn(r);
            RequestReplay();
        } else {
            g_bReplay_EnterRequest = 0;
            g_bSession_ExitReasonBits |= kExitToMenu;
        }
    } else if (g_bNet_SessionState == 2) {   // a network game is not paused here
        if (IsPauseKeyNewlyPressed(r)) g_bNet_PauseToggle ^= 0xff;
    } else {
        PauseStart start = PauseWanted(r);
        if (start == kNoPause) return;
        if (start == kPauseWithScreen) DrawPauseScreen(r);
        PauseStep end = StayPaused(r);
        if (end == kEndPause) RestoreView(r);
        if (end == kWatchReplay) RequestReplay();
    }

    r.esi = g_dwView_CockpitCarPtr;
    Call(r, Sound_ResumeAll);
    g_bPause_KeyReleaseLatch = kRequested;
    if ((g_bSession_ExitReasonBits & kExitToMenu) == 0) g_bSession_PausedFlag = 0;
}
GP4_IMPL(0x005212dd, Pause_HandleKeysWhileDriving, "regs(eax:u32, ecx:u32, edx:u32) -> (eax, ecx, edx); globals=fuzz:i32+layout=rows_00520584+rows_00520c08+scan_00520c08; gfields={0x007c2e82:u8{=0,0,0,0,0,0xff}, 0x007ab020:u8{=0,0,0,0,1,2}, 0x0088f635:u8{=0,0,0,1}, 0x00852d8e:u8{=0,0,0,0x80}, 0x00679b4e:u8{=0,0,0,0x80}, 0x00852df9:u8{=0,0,0,0x80}, 0x007aafd4:u8{=0,0,1}, 0x008914e0:u8{=0,0x40}, 0x007c2ead:u8{=0}, 0x007c2e72:u8{=0,0,0xff}, 0x007ad869:u8{=0,0xff}, 0x00852d8c:u8{=0}, 0x00852da0:u8{=0,1,0x80}, 0x00852d9f:u8{=0,1,0x80}, 0x007a9780:u32{=0,0,7}, 0x007a9791:u8{=0xff,0xff,0}, 0x00852dec:u8{=0x50,0x13}, 0x008245a2:u8{=0,8}, 0x008245a3:u8{=0,0,8}, 0x008245aa:u8{=0,1,8,9}, 0x008245ac:u8{=0,0x20}, 0x008245ae:u8{=0,1,4,0x10,0x20}, 0x0066d8a1:u8{=0,0,1}, 0x0088f6e1:u8{=0,1}, 0x007ad868:u8{=0}, 0x00b1d3dc:u32{=0}, 0x007a97a0:u8{=0}, 0x007a97a1:u8{=0}, 0x00838c4c:u32{=0x01800000,0x02800000}, 0x00838c54:u32{=0}, 0x00838c58:u32{=0}}; model=0x44535c+0x480fb0+0x4a5f90+0x4a60b0+0x5086b0+0x510eea+0x5178bc+0x517ab9+0x51d1a8")
