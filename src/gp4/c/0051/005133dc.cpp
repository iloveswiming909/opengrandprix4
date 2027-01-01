#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kCmdPrepareTrack = 0x06, kCmdLoadTrackFiles = 0x0c, kCmdLoadDialog = 0x22, kCmdRestoreOptions = 0x43, kCmdShortened = 0x7d };
static const uint32_t kTrackFilesAvailable = 0x007a93b8;  // g_bLoad_TrackFilesAvailable

static __declspec(noinline) void RunCommand(gp4::Regs* r, uint32_t opcode)
{
    r->eax = (r->eax & 0xffff0000u) | opcode;
    gp4::call_regs(0x00531f9c, *r);  // DispatchCommand_ByOpcodeTable
}

// Leaves the review: no saved hot lap is active any more, and the options from before it come back.
static void EndReview(gp4::Regs* r)
{
    GP4_GLOBAL(uint8_t, 0x007c2e72) = 0;   // g_bSave_IsHotLapFile
    GP4_GLOBAL(uint16_t, 0x007c2e70) = 0;  // g_wGameFlow_ResumeStageFromSave
    GP4_GLOBAL(uint8_t, 0x007c2eae) = 0;   // g_bSession_StartedFlag
    RunCommand(r, kCmdRestoreOptions);
}

// Loads the track of the hot lap in the save buffer. Returns false when its files are missing.
static bool PrepareTrack(gp4::Regs* r)
{
    r->esi = GP4_GLOBAL(uint32_t, 0x007a93e0);       // g_dwSaveBuf_BasePtr
    gp4::call_regs(0x005135be, *r);                  // Savegame_UnpackGlobalBlock_FromESI
    GP4_GLOBAL(uint8_t, kTrackFilesAvailable) = 0xff;
    gp4::call_regs(0x00513901, *r);                  // Savegame_RememberSnapCatBounds
    gp4::call_regs(0x0051392a, *r);                  // Savegame_UnpackBufferToLiveState
    RunCommand(r, kCmdPrepareTrack);
    if (GP4_GLOBAL(uint8_t, kTrackFilesAvailable) == 0) {
        return false;
    }
    RunCommand(r, kCmdLoadTrackFiles);
    return (GP4_GLOBAL(uint16_t, 0x007a93e4) & 0x8000) == 0;  // g_wMenuOp_ResultFlags
}

// Loads a hot lap and runs the review menu. Returns CF set when it could not be loaded; the registers are kept
// (pushal/popal).
// FUNCTION: GP4 0x005133dc
void __cdecl HotLap_LoadAndRunReviewMenu_CF(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    RunCommand(&regs, kCmdLoadDialog);
    bool shown = false;
    if (regs.eax == 0) {
        gp4::call_regs(0x005121f4, regs);  // SaveBuf_IfHotLapReviewSaveBackupOptions_CF
        if (!(regs.eflags & gp4::flags::CF)) {
            shown = PrepareTrack(&regs);
            if (shown) {
                gp4::call_regs(0x00511023, regs);          // GameFlow_PrepareRaceSessionBetweenStubs
                gp4::call_regs(0x0051392a, regs);          // Savegame_UnpackBufferToLiveState
                if (GP4_GLOBAL(uint8_t, 0x0088f5fe) != 0) {  // g_bSaveReplay_ShortenedOnLoad
                    RunCommand(&regs, kCmdShortened);
                }
                gp4::call_regs(0x0051d0d1, regs);      // TexLoad_LoadWeatherPatternRainMap_Thunk
                GP4_GLOBAL(uint8_t, 0x0088f635) = 0x80;  // g_bSession_ResumeFromLoadedSave
                gp4::call_regs(0x00512124, regs);      // HotLapReview_RunViewSaveMenuLoop
            }
            EndReview(&regs);
        }
    }
    r->eflags = shown ? regs.eflags & ~gp4::flags::CF : regs.eflags | gp4::flags::CF;
}
GP4_IMPL(0x005133dc, HotLap_LoadAndRunReviewMenu_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x532590+0x5121f4+0x5135be+0x51392a+0x532112+0x532360+0x511023+0x53376b+0x51d0d1+0x512124+0x532c9d; gfields={0x007a93e0:u32}")
