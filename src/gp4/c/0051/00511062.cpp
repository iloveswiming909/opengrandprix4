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

static const uint32_t kBuffer = 0x006975c8;        // g_dwReplaySnap_ExtBufferPtr
static const uint32_t kBufferSize = 0x006b35ec;    // g_dwReplaySnap_ExtBufferSize
enum { kOpAlloc = 0x74, kOpFree = 0x75, kSizeExtra = 0x2c, kSizeHeader = 0x20 };

// Simulates the whole recorded session again to collect the telemetry data; the live state is kept in a buffer meanwhile.
// Does nothing when there is no memory for the buffer.
// FUNCTION: GP4 0x00511062
void __cdecl Garage_FetchLoggedData_ResimulateSession(gp4::Regs* r)
{
    const uint32_t slots = GP4_GLOBAL(uint32_t, 0x007a8e20) + 1;  // g_nReplaySnap_TotalSlotCount
    r->ecx = slots;
    r->ebx = kSizeHeader;
    // g_dwReplaySnap_SlotSizeBytes
    GP4_GLOBAL(uint32_t, kBufferSize) = GP4_GLOBAL(uint32_t, 0x007a8e24) * slots + kSizeExtra + kSizeHeader;
    r->edx = GP4_GLOBAL(uint32_t, kBufferSize);
    r->eax = r->edx;
    Command(r, kOpAlloc);
    GP4_GLOBAL(uint32_t, kBuffer) = r->eax;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(r->eax));
    if (r->eax == 0) return;
    gp4::call_regs(0x00520d54, *r);  // ReplaySnap_SaveAllSlotsToExtBuffer
    OpenProgress(r, GP4_GLOBAL(uint32_t, kEndPos) / kBytesPerStep + 1);
    gp4::call_regs(0x0041a740, *r);  // Datalog_EnableCapture
    GP4_GLOBAL(uint8_t, kPlayback) = kPlaybackRebuild;
    GP4_GLOBAL(uint32_t, 0x00679b44) = 0;  // g_nReplaySnap_SelectedCategory
    gp4::call_regs(0x005241f6, *r);  // Replay_StartFromSelectedCategory_NoLiveBackup
    do {
        Command(r, kOpProgressStep);
        GP4_GLOBAL(uint8_t, 0x00852d6e) = 0;  // g_wAccelTime_RefreshRequest
        gp4::call_regs(0x005243e2, *r);  // ReplayRebuild_ResimulateFromInputLog_Batch50
        if (GP4_GLOBAL(uint8_t, 0x007c2ead) & 0x60) break;  // g_bSession_ExitReasonBits
        Command(r, kOpEscPressed);
        if (static_cast<int32_t>(r->eax) == kCancelled) break;
    } while (GP4_GLOBAL(uint32_t, kWritePos) < GP4_GLOBAL(uint32_t, kEndPos) && !AtReplayEnd());
    Command(r, kOpCloseProgress);
    GP4_GLOBAL(uint8_t, kPlayback) = kPlaybackOff;
    gp4::call_regs(0x0041a764, *r);  // Datalog_DisableCapture
    gp4::call_regs(0x00520dd8, *r);  // ReplaySnap_LoadAllSlotsFromExtBuffer
    gp4::call_regs(0x00520d28, *r);  // ReplaySnap_RestoreSessionResultsBackup
    r->edx = GP4_GLOBAL(uint32_t, kBuffer);
    Command(r, kOpFree);
    GP4_GLOBAL(uint32_t, kBuffer) = 0;
}
GP4_IMPL(0x00511062, Garage_FetchLoggedData_ResimulateSession, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x532892+0x532a50+0x5328a8+0x532a51+0x5328eb+0x5243e2+0x533653+0x53367c+0x520d54+0x41a740+0x5241f6+0x41a764+0x520dd8+0x520d28; gfields={0x007a8e20:u32[0..40], 0x007a8e24:u32[0..0x8000], 0x006975bc:u32{=0,400,950,40000}, 0x00679b08:u32{=1500,6000,100000}}")
