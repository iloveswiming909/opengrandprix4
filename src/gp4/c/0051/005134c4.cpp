#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kCmdPrepareTrack = 0x06, kCmdLoadTrackFiles = 0x0c, kCmdLoadCalibReplay = 0x23, kCmdRestoreOptions = 0x43 };
static const uint32_t kTrackFilesAvailable = 0x007a93b8;  // g_bLoad_TrackFilesAvailable
static const uint32_t kIsReplayOnlyFile = 0x007c2e82;     // g_bSave_IsReplayOnlyFile
static const uint32_t kMeasuredFrameTime = 0x007a8df0;    // g_nGfxCalib_MeasuredFrameTime_fx16

static __declspec(noinline) void RunCommand(gp4::Regs* r, uint32_t opcode)
{
    r->eax = (r->eax & 0xffff0000u) | opcode;
    gp4::call_regs(0x00531f9c, *r);  // DispatchCommand_ByOpcodeTable
}

// Leaves the replay: no saved game is active any more, and the options from before it come back.
static void EndReplay(gp4::Regs* r)
{
    GP4_GLOBAL(uint16_t, 0x007c2e70) = 0;  // g_wGameFlow_ResumeStageFromSave
    GP4_GLOBAL(uint8_t, 0x007c2eae) = 0;   // g_bSession_StartedFlag
    RunCommand(r, kCmdRestoreOptions);
}

// Loads the track of the replay in the save buffer. Returns false when its files are missing.
static bool PrepareTrack(gp4::Regs* r)
{
    r->esi = GP4_GLOBAL(uint32_t, 0x007a93e0);  // g_dwSaveBuf_BasePtr
    gp4::call_regs(0x005135be, *r);             // Savegame_UnpackGlobalBlock_FromESI
    GP4_GLOBAL(uint8_t, kTrackFilesAvailable) = 0xff;
    gp4::call_regs(0x00513901, *r);  // Savegame_RememberSnapCatBounds
    gp4::call_regs(0x0051392a, *r);  // Savegame_UnpackBufferToLiveState
    RunCommand(r, kCmdPrepareTrack);
    if (GP4_GLOBAL(uint8_t, kTrackFilesAvailable) == 0) {
        return false;
    }
    RunCommand(r, kCmdLoadTrackFiles);
    return (GP4_GLOBAL(uint16_t, 0x007a93e4) & 0x8000) == 0;  // g_wMenuOp_ResultFlags
}

static void PlayReplay(gp4::Regs* r)
{
    gp4::call_regs(0x00511023, *r);          // GameFlow_PrepareRaceSessionBetweenStubs
    gp4::call_regs(0x0051392a, *r);          // Savegame_UnpackBufferToLiveState
    gp4::call_regs(0x0051d0d1, *r);          // TexLoad_LoadWeatherPatternRainMap_Thunk
    GP4_GLOBAL(uint8_t, 0x0088f635) = 0x80;  // g_bSession_ResumeFromLoadedSave
    gp4::call_regs(0x005121a6, *r);          // ReplayOnly_PlayInSession_CF
    if (GP4_GLOBAL(uint8_t, kIsReplayOnlyFile) != 0) {
        GP4_GLOBAL(uint8_t, 0x0088f630) = 0;
        GP4_GLOBAL(uint8_t, kIsReplayOnlyFile) = 0;
    }
}

// Graphics calibration: plays the calibration replay and measures the average frame time. Returns CF set, and the
// configured time step as the result, when the replay could not be played. The registers are kept (pushal/popal).
// FUNCTION: GP4 0x005134c4
void __cdecl GfxCalib_LoadAndPlayCalibReplay_CF(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    RunCommand(&regs, kCmdLoadCalibReplay);
    bool played = false;
    if (regs.eax == 0) {
        gp4::call_regs(0x0051221a, regs);  // SaveBuf_IfReplayOnlySaveBackupOptions_CF
        if (!(regs.eflags & gp4::flags::CF)) {
            played = PrepareTrack(&regs);
            if (played) {
                PlayReplay(&regs);
            } else {
                GP4_GLOBAL(uint8_t, kIsReplayOnlyFile) = 0;
            }
            EndReplay(&regs);
        }
    }
    if (played) {
        GP4_GLOBAL(uint32_t, kMeasuredFrameTime) = GP4_GLOBAL(uint32_t, 0x007a8dec);  // g_nFrameAvg_AvgFrameTime_fx16
        r->eflags = regs.eflags & ~gp4::flags::CF;
    } else {
        GP4_GLOBAL(uint32_t, kMeasuredFrameTime) = GP4_GLOBAL(uint32_t, 0x007ad8b8);  // g_nCfgTimeStep_fx16
        r->eflags = regs.eflags | gp4::flags::CF;
    }
}
GP4_IMPL(0x005134c4, GfxCalib_LoadAndPlayCalibReplay_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x5325a8+0x51221a+0x5135be+0x51392a+0x532112+0x532360+0x511023+0x51d0d1+0x5121a6+0x532c9d; gfields={0x007a93e0:u32, 0x007ad8b8:u32, 0x007a8dec:u32}")
