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

// Runs a hot lap replay forward to the selected lap. Returns CF set when that lap is behind, or when the player stops it or
// the recorded input ends before the lap is reached.
// FUNCTION: GP4 0x00513022
void __cdecl HotLap_ResimulateToSelectedLap_CF(gp4::Regs* r)
{
    const int32_t last = GP4_GLOBAL(int32_t, kLastLap);
    const int32_t selected = GP4_GLOBAL(int32_t, kSelectedLap);
    r->eax = last;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(last, selected));
    bool reached = last == selected;
    if (last < selected) {
        uint32_t laps = GP4_GLOBAL(uint32_t, 0x007a9150);  // g_nHotLap_StoredLapCountBackup
        if (laps == 0) laps = 1;
        const uint64_t steps = static_cast<uint64_t>(GP4_GLOBAL(uint32_t, kEndPos) / kBytesPerStep + 1) * static_cast<uint32_t>(selected - last);
        uint32_t rest;
        const uint32_t share = gp4::div64(steps, laps, &rest);
        r->edx = rest;
        r->ebp = laps;
        r->eax = share;
        OpenProgress(r, share);
        for (;;) {
            Command(r, kOpProgressStep);
            GP4_GLOBAL(uint8_t, 0x00852d6e) = 0;  // g_wAccelTime_RefreshRequest
            GP4_GLOBAL(uint8_t, kPlayback) = kPlaybackSkip;
            gp4::call_regs(0x005243e2, *r);  // ReplayRebuild_ResimulateFromInputLog_Batch50
            GP4_GLOBAL(uint8_t, kPlayback) = kPlaybackOff;
            if (GP4_GLOBAL(uint8_t, 0x007c2ead) & 0x60) break;  // g_bSession_ExitReasonBits
            Command(r, kOpEscPressed);
            if (static_cast<int32_t>(r->eax) == kCancelled) break;
            const int32_t lap = GP4_GLOBAL(int32_t, kLastLap);
            const int32_t wanted = GP4_GLOBAL(int32_t, kSelectedLap);
            if (lap > wanted) break;
            reached = lap == wanted;
            if (reached) break;
            if (GP4_GLOBAL(uint32_t, kWritePos) >= GP4_GLOBAL(uint32_t, kEndPos)) break;
            if (GP4_GLOBAL(uint32_t, 0x0066d814) >= GP4_GLOBAL(uint32_t, 0x00679b08)) break;  // raceClock, g_nReplay_LiveTimeAtEntry
        }
        Command(r, kOpCloseProgress);
    }
    r->eflags = (r->eflags & ~gp4::flags::CF) | (reached ? 0u : gp4::flags::CF);
}
GP4_IMPL(0x00513022, HotLap_ResimulateToSelectedLap_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x532892+0x532a50+0x5328a8+0x532a51+0x5328eb+0x5243e2; gfields={0x007a9140:u32{=1,2,3}, 0x007a93ac:u32{=1,3,4,5,5}, 0x007a9150:u32{=0,1,5,12}, 0x006975bc:u32{=0,400,950,40000}, 0x00679b08:u32{=1500,6000,100000}}")
