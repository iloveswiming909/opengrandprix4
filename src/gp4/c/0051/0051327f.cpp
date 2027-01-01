#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kLastLap = 0x007a9140;       // g_nHotLap_LastDoneLapNumber
static const uint32_t kSelectedLap = 0x007a93ac;   // g_nHotLap_SelectedLapNumber
static const uint32_t kWritePos = 0x0066d834;      // g_dwHotLapInput_WritePos
static const uint32_t kEndPos = 0x006975bc;        // g_dwHotLapInput_EndPos
static const uint32_t kPlayback = 0x00852d98;      // g_bReplay_PlaybackMode
enum { kBytesPerStep = 400, kCancelled = -1, kPlaybackOff = 0, kPlaybackRebuild = 2, kPlaybackSkip = 4 };
enum { kOpOpenProgress = 0x29, kOpProgressStep = 0x2a, kOpCloseProgress = 0x2b, kOpAfterOpen = 0x36, kOpEscPressed = 0x37 };

static __declspec(noinline) void Command(gp4::Regs* r, uint32_t opcode)
{
    r->eax = (r->eax & 0xffff0000u) | opcode;
    gp4::call_regs(0x00531f9c, *r);  // DispatchCommand_ByOpcodeTable
}

// Opens the progress window for that many steps (at least one).
static void OpenProgress(gp4::Regs* r, uint32_t steps)
{
    r->ecx = steps != 0 ? steps : 1;
    Command(r, kOpOpenProgress);
    Command(r, kOpAfterOpen);
}

static __declspec(noinline) bool AtReplayEnd()
{
    return GP4_GLOBAL(int32_t, 0x0066d814) >= GP4_GLOBAL(int32_t, 0x00679b08);  // raceClock, g_nReplay_LiveTimeAtEntry
}

static const uint32_t kTrackFilesFound = 0x007a93b8;  // g_bLoad_TrackFilesAvailable
enum { kOpCheckTrackFiles = 0x06, kOpLoadTrack = 0x0c, kLoadFailed = 0x8000 };

// Simulates the recorded laps. Returns false when the player stops it; the progress window is still open then.
static bool SimulateLaps(gp4::Regs* r)
{
    do {
        Command(r, kOpProgressStep);
        GP4_GLOBAL(uint8_t, 0x00852d6e) = 0;  // g_wAccelTime_RefreshRequest
        gp4::call_regs(0x005243e2, *r);  // ReplayRebuild_ResimulateFromInputLog_Batch50
        Command(r, kOpEscPressed);
        if (static_cast<int32_t>(r->eax) == kCancelled) return false;
    } while (GP4_GLOBAL(uint32_t, kWritePos) < GP4_GLOBAL(uint32_t, kEndPos) && !AtReplayEnd());
    return true;
}

// Loads the track of the saved game and simulates its laps.
static bool Rebuild(gp4::Regs* r)
{
    Command(r, kOpCheckTrackFiles);
    if (GP4_GLOBAL(uint8_t, kTrackFilesFound) == 0) return false;
    Command(r, kOpLoadTrack);
    if (GP4_GLOBAL(uint16_t, 0x007a93e4) & kLoadFailed) return false;  // g_wMenuOp_ResultFlags
    gp4::call_regs(0x00511023, *r);  // GameFlow_PrepareRaceSessionBetweenStubs
    gp4::call_regs(0x0051392a, *r);  // Savegame_UnpackBufferToLiveState
    gp4::call_regs(0x004085f1, *r);  // Calc622828_FromSegCount_SaveRegs
    gp4::call_regs(0x0051d0d1, *r);  // TexLoad_LoadWeatherPatternRainMap_Thunk
    gp4::call_regs(0x00513261, *r);  // TexLoad_LoadTrackJamsAfterCamSection
    GP4_GLOBAL(uint8_t, 0x006f2f68) = 0xff;  // g_bDatalog_SkipNextLapStore
    OpenProgress(r, GP4_GLOBAL(uint32_t, kEndPos) / kBytesPerStep + 1);
    gp4::call_regs(0x0041a740, *r);  // Datalog_EnableCapture
    GP4_GLOBAL(uint8_t, kPlayback) = kPlaybackRebuild;
    GP4_GLOBAL(uint32_t, 0x00679b44) = 1;  // g_nReplaySnap_SelectedCategory
    gp4::call_regs(0x005241f6, *r);  // Replay_StartFromSelectedCategory_NoLiveBackup
    GP4_GLOBAL(uint32_t, kWritePos) = 0;
    const bool complete = SimulateLaps(r);
    Command(r, kOpCloseProgress);
    return complete;
}

// Rebuilds the telemetry data of a loaded hot lap file by simulating its laps. Returns CF set when the track cannot be
// loaded or the player stops it; the registers are kept (pushal/popal).
// FUNCTION: GP4 0x0051327f
void __cdecl ReviewPerf_ResimulateLoadedHotLap_CF(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    const uint32_t track[1] = {GP4_GLOBAL(uint32_t, 0x007ad894)};  // trackIndex
    gp4::call_regs_stdcall(0x0049eff0, regs, track);
    regs = *r;
    regs.esi = GP4_GLOBAL(uint32_t, 0x007a93e0);  // g_dwSaveBuf_BasePtr
    gp4::call_regs(0x005135be, regs);  // Savegame_UnpackGlobalBlock_FromESI
    GP4_GLOBAL(uint8_t, kTrackFilesFound) = 0xff;
    gp4::call_regs(0x00513901, regs);  // Savegame_RememberSnapCatBounds
    gp4::call_regs(0x0051392a, regs);  // Savegame_UnpackBufferToLiveState
    const bool complete = Rebuild(&regs);
    GP4_GLOBAL(uint8_t, 0x007c2e72) = 0;  // g_bSave_IsHotLapFile
    GP4_GLOBAL(uint8_t, 0x006f2f68) = 0;  // g_bDatalog_SkipNextLapStore
    GP4_GLOBAL(uint8_t, kPlayback) = kPlaybackOff;
    gp4::call_regs(0x0041a764, regs);  // Datalog_DisableCapture
    if (complete)
        gp4::call_regs(0x0049f040, regs);
    r->eflags = (regs.eflags & ~gp4::flags::CF) | (complete ? 0u : gp4::flags::CF);
}
GP4_IMPL(0x0051327f, ReviewPerf_ResimulateLoadedHotLap_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x532892+0x532a50+0x5328a8+0x532a51+0x5328eb+0x5243e2+0x49eff0+0x5135be+0x513901+0x51392a+0x532112+0x532360+0x511023+0x4085f1+0x51d0d1+0x513261+0x41a740+0x5241f6+0x41a764+0x49f040; gfields={0x007ad894:u32[0..16], 0x007a93e0:u32, 0x006975bc:u32{=0,400,950,40000}, 0x00679b08:u32{=1500,6000,100000}}")
