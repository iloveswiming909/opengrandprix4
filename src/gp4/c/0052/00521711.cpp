#include <gp4/gp4.h>

// The callees, by address (names from the ledger).
enum Callee : uint32_t {
    NetMsg_ExchangePauseState = 0x0044535c,
    FUN_00480fb0 = 0x00480fb0,   // renders the queued texts and sprites
    FUN_004a60b0 = 0x004a60b0,   // pumps the pending messages, returns 0
    Win_PumpPendingMessages = 0x005086b0,
    Input_IsKeyDown_ZF = 0x00510e04,
    ScreenFade_FadeInFromSavedPaletteBlocking = 0x00510eea,
    SkyMess_PutTextBlock_RemovedStub = 0x0051734c,
    ReplayBar_DrawControlButtons = 0x005178bc,
    ReplayBar_DrawTimeBarAndJumpMarks = 0x00517ab9,
    Sound_ResumeAll = 0x00518479,
    Sound_StopAll = 0x005188bc,
    HudMsg_TryActivateBit_CF = 0x0051d187,
    Frame_PresentToScreen = 0x0051d1a8,
    Replay_HandleControlKeys_F1toF8 = 0x0051d607,
    Replay_ClearControlKeyFlags = 0x0052342c,
    Replay_MarkUnavailableControlButtons = 0x00523473,
};

#define g_bHudMsg_BlockNewMsgs GP4_GLOBAL(uint8_t, 0x0066d8a1)
#define g_bFrame_ForceFullRedraw GP4_GLOBAL(uint8_t, 0x006f3b7c)
#define g_bFrame_ForceFullRedrawB_NoReader GP4_GLOBAL(uint8_t, 0x006f3b7d)
#define g_nScreenFade_StepsRemaining GP4_GLOBAL(uint32_t, 0x007a9780)
#define g_bScreenFade_IsFadedIn GP4_GLOBAL(uint8_t, 0x007a9791)
#define driverStatusEnabled GP4_GLOBAL(uint8_t, 0x007aafd4)   // two linked PCs
#define g_bGfx_D3DModeFlag_AlwaysFF GP4_GLOBAL(uint8_t, 0x007ad869)
#define g_bSave_IsHotLapFile GP4_GLOBAL(uint8_t, 0x007c2e72)
#define g_bSave_IsReplayOnlyFile GP4_GLOBAL(uint8_t, 0x007c2e82)
#define g_dwHudMsg_ActiveBits GP4_GLOBAL(uint32_t, 0x00852d64)
#define g_bPitLcd_GameFrozen GP4_GLOBAL(uint8_t, 0x00852d6a)
#define g_bHud_RedrawRequest GP4_GLOBAL(uint8_t, 0x00852d70)
#define g_bReplay_PlaybackActive GP4_GLOBAL(uint8_t, 0x00852d8c)
#define g_bReplay_PauseHeld GP4_GLOBAL(uint8_t, 0x00852da1)
#define g_bReplayKey_F3_Flag GP4_GLOBAL(uint8_t, 0x00852da2)
#define g_bReplayKey_F4_SlowFlag GP4_GLOBAL(uint8_t, 0x00852da3)
#define g_bReplay_RequestExit GP4_GLOBAL(uint8_t, 0x00852da4)
#define g_bReplay_PausedFrameStep GP4_GLOBAL(uint8_t, 0x00852da6)   // the replay moves on while it is paused
#define g_bReplay_PauseKeyVK GP4_GLOBAL(uint8_t, 0x00852dec)
#define g_bPause_KeyReleaseLatch GP4_GLOBAL(uint8_t, 0x00852df9)   // set until the pause key is seen released
#define g_nScreenFade_FadeInStartTime GP4_GLOBAL(uint32_t, 0x0088f5ec)   // 0: no fade in is due
#define DAT_0088fd9d GP4_GLOBAL(uint8_t, 0x0088fd9d)
#define g_bNetSync_LocalKeyFlags GP4_GLOBAL(uint8_t, 0x008914e0)
#define g_apLang3d_TextBlockPtrs GP4_ARRAY(uint32_t, 0x00891bd0)

enum : uint8_t {
    kOn = 0xff,
    kRequested = 0x80,
    kKeyFlagPause = 0x40,   // g_bNetSync_LocalKeyFlags, exchanged between the two linked PCs
};

enum VirtualKey : uint8_t {
    kVkEscape = 0x1b,
    kVkS = 0x53,
    kVkNumpad5 = 0x65,
    kVkF3 = 0x72,
    kVkF4 = 0x73,
};

static const uint32_t kHudMsgBitPause = 1;   // bit 1 of g_dwHudMsg_ActiveBits
static const uint32_t kTextBlockPause = 0x35;

static void Call(gp4::Regs& r, Callee callee) { gp4::call_regs(callee, r); }

static void PumpMessages(const gp4::Regs& r) {   // pushal / call / popal: no register is left behind
    gp4::Regs scratch = r;
    gp4::call_regs(Win_PumpPendingMessages, scratch);
}

// The key is passed in cl.
static bool IsKeyDown(gp4::Regs& r, uint8_t key) {
    r.ecx = (r.ecx & 0xffffff00u) | key;
    Call(r, Input_IsKeyDown_ZF);
    return (r.eflags & gp4::ZF) != 0;
}

// The same with the key loaded as a word (ch = 0).
static bool IsKeyDownWord(gp4::Regs& r, uint8_t key) {
    r.ecx &= 0xffff0000u;
    return IsKeyDown(r, key);
}

static bool IsPauseKeyDown(gp4::Regs& r) { return IsKeyDown(r, g_bReplay_PauseKeyVK); }

// A replay with the control bar and its F keys; hot lap files have none.
static bool ReplayHasControlKeys() { return g_bReplay_PlaybackActive != 0 && g_bSave_IsHotLapFile != kOn; }

static void FinishFadeIn(gp4::Regs& r) {
    if (g_nScreenFade_StepsRemaining != 0 || g_bScreenFade_IsFadedIn == 0) {
        Call(r, ScreenFade_FadeInFromSavedPaletteBlocking);
        g_nScreenFade_FadeInStartTime = 0;
    }
}

enum PauseStart { kNoPause, kPauseWithScreen, kPauseWithoutScreen };

// The pause key is still held from the last pause: wait for its release, without a new pause.
static void WatchPauseKeyRelease(gp4::Regs& r) {
    if (ReplayHasControlKeys()) {
        if (IsKeyDown(r, kVkEscape)) {
            g_bReplay_RequestExit = kOn;
            return;
        }
        if (IsKeyDown(r, kVkF3)) return;
    }
    if (!IsPauseKeyDown(r)) g_bPause_KeyReleaseLatch = 0;
}

static PauseStart PauseWanted(gp4::Regs& r) {
    if (g_bSave_IsReplayOnlyFile == kOn) return kNoPause;
    if (driverStatusEnabled != 0) {
        return (g_bNetSync_LocalKeyFlags & kKeyFlagPause) != 0 ? kPauseWithScreen : kNoPause;
    }
    if (g_bPause_KeyReleaseLatch != 0) {
        WatchPauseKeyRelease(r);
        return kNoPause;
    }
    // Numpad 5 with S: pause without the pause screen, for screenshots.
    if (IsKeyDownWord(r, kVkNumpad5) && IsKeyDownWord(r, kVkS)) return kPauseWithoutScreen;
    if (ReplayHasControlKeys() && (IsKeyDown(r, kVkF3) || g_bReplay_PausedFrameStep != 0)) return kPauseWithScreen;
    return IsPauseKeyDown(r) ? kPauseWithScreen : kNoPause;
}

static void DrawPauseScreen(gp4::Regs& r) {
    if (g_bSave_IsHotLapFile != kOn) {
        if (g_bGfx_D3DModeFlag_AlwaysFF != 0) Call(r, FUN_004a60b0);
        Call(r, Replay_MarkUnavailableControlButtons);
        g_bReplay_PauseHeld = kOn;
        g_bReplayKey_F3_Flag = 0;
        Call(r, ReplayBar_DrawControlButtons);
        Call(r, ReplayBar_DrawTimeBarAndJumpMarks);
    } else {
        DAT_0088fd9d = 2;
        if (g_bHudMsg_BlockNewMsgs == 0) {
            r.eax = kHudMsgBitPause;
            g_dwHudMsg_ActiveBits &= ~(1u << kHudMsgBitPause);
            Call(r, HudMsg_TryActivateBit_CF);
        }
        r.eax = g_apLang3d_TextBlockPtrs[kTextBlockPause];
        Call(r, SkyMess_PutTextBlock_RemovedStub);
        DAT_0088fd9d = 0x80;
    }
    Call(r, FUN_00480fb0);
    Call(r, Frame_PresentToScreen);
}

// The F keys of a paused replay move it on. True: a key was used, so the pause ends.
static bool ReplayKeysMoveOn(gp4::Regs& r) {
    g_bReplay_PausedFrameStep = kOn;
    // F4 still held: the slow motion step that it asked for is done.
    if (g_bReplayKey_F4_SlowFlag != 0 && IsKeyDownWord(r, kVkF4)) return false;
    Call(r, Replay_ClearControlKeyFlags);
    Call(r, Replay_HandleControlKeys_F1toF8);
    return (r.eflags & gp4::CF) != 0;
}

static void StayPaused(gp4::Regs& r) {
    Call(r, Sound_StopAll);
    // The key press that started the pause must not end it.
    while (driverStatusEnabled == 0) {
        PumpMessages(r);
        if (ReplayHasControlKeys() && IsKeyDown(r, kVkF3)) continue;
        if (!IsPauseKeyDown(r)) break;
    }

    for (;;) {
        PumpMessages(r);
        FinishFadeIn(r);
        if (driverStatusEnabled != 0) {
            Call(r, NetMsg_ExchangePauseState);
            if ((g_bNetSync_LocalKeyFlags & kKeyFlagPause) != 0) return;
            continue;
        }
        if (ReplayHasControlKeys() && ReplayKeysMoveOn(r)) return;
        if (IsPauseKeyDown(r)) return;
    }
}

// The pause of a replay or of the frozen game, called once per frame: returns at once without a pause key, else it
// stays here until the player goes on or, in a replay, uses one of the control keys F1 to F8. The drawing and window
// routines are compared at the call boundary (model=, contracts in specs/callee_models.json).
// FUNCTION: GP4 0x00521711
void __cdecl Pause_HandleKeysInReplayOrFrozen(gp4::Regs* regs) {
    gp4::Regs& r = *regs;
    PauseStart start = PauseWanted(r);
    if (start == kNoPause) return;
    if (start == kPauseWithScreen) DrawPauseScreen(r);
    StayPaused(r);

    g_dwHudMsg_ActiveBits = 0;
    g_bFrame_ForceFullRedraw = kOn;
    g_bFrame_ForceFullRedrawB_NoReader = kOn;
    g_bHud_RedrawRequest = kRequested;
    if (g_bReplayKey_F4_SlowFlag != 0) return;   // slow motion goes on: no sound, and the pause is taken up again
    g_bReplay_PausedFrameStep = 0;
    if (g_bPitLcd_GameFrozen == 0) Call(r, Sound_ResumeAll);
    g_bPause_KeyReleaseLatch = kRequested;
}
GP4_IMPL(0x00521711, Pause_HandleKeysInReplayOrFrozen, "regs(eax:u32, ecx:u32, edx:u32) -> (eax, ecx, edx); globals=fuzz:i32+layout=rows_00520584+rows_00520c08+scan_00520c08; gfields={0x007c2e82:u8{=0,0,0,0,0,0,0xff}, 0x007aafd4:u8{=0,0,0,1}, 0x008914e0:u8{=0,0x40,0x40}, 0x00852df9:u8{=0,0,0x80}, 0x00852d8c:u8{=0,0xff,0xff}, 0x007c2e72:u8{=0,0,0xff}, 0x00852da3:u8{=0,0,1,0x80}, 0x00852da6:u8{=0,0,0xff}, 0x00852d6a:u8{=0,0x80}, 0x007ad869:u8{=0,0xff}, 0x007a9780:u32{=0,0,7}, 0x007a9791:u8{=0xff,0xff,0}, 0x00852dec:u8{=0x50,0x13}, 0x008245a2:u8{=0,8}, 0x008245a3:u8{=0,0,8}, 0x008245aa:u8{=0,1,8,9}, 0x008245ac:u8{=0,0x20}, 0x008245ae:u8{=0,0,4,8}, 0x0066d8a1:u8{=0,0,1}, 0x0088f6e1:u8{=0,1}, 0x007ad868:u8{=0}, 0x00b1d3dc:u32{=0}}; model=0x44535c+0x480fb0+0x4a60b0+0x5086b0+0x510eea+0x5178bc+0x517ab9+0x51d1a8+0x51d607")
