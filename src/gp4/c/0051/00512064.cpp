#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kResumeStage = 0x007c2e70;  // g_wGameFlow_ResumeStageFromSave
enum { kCmdLoadTrackFiles = 0x0c, kCmdNetResults = 0x71, kSessionRace = 0x80 };

static __declspec(noinline) void RunCommand(gp4::Regs* r, uint32_t opcode)
{
    r->eax = (r->eax & 0xffff0000u) | opcode;
    gp4::call_regs(0x00531f9c, *r);  // DispatchCommand_ByOpcodeTable
}

// Loads the track and puts the cars on the grid. Returns false when the track files are missing.
static bool PrepareRace(gp4::Regs* r)
{
    GP4_GLOBAL(uint8_t, 0x007c2e74) = 0x80;  // g_bQuickRace_SetupActive
    GP4_GLOBAL(uint16_t, kResumeStage) = 0;
    GP4_GLOBAL(uint8_t, 0x007c2e90) = 0x80;  // g_bLeaveMenus_UseRaceTexts
    RunCommand(r, kCmdLoadTrackFiles);
    if (GP4_GLOBAL(uint16_t, 0x007a93e4) & 0x8000) {  // g_wMenuOp_ResultFlags
        return false;
    }
    GP4_GLOBAL(uint8_t, 0x007c2e7f) = 0;          // g_nQualiSessionsCompleted
    gp4::call_regs(0x00511023, *r);               // GameFlow_PrepareRaceSessionBetweenStubs
    gp4::call_regs(0x0051103b, *r);               // GameFlow_InitEventTablesUnlessResumed
    GP4_GLOBAL(uint8_t, 0x007c2e7f) = 0;
    gp4::call_regs(0x00410990, *r);               // Race_CalcTotalLapsFromDistancePercent
    GP4_GLOBAL(uint32_t, 0x007c2e98) = 120;       // g_nSession_LapLimitPerCar
    GP4_GLOBAL(uint16_t, 0x007c2ea0) = 120;       // g_wSession_TimeLimitMinutes
    GP4_GLOBAL(uint8_t, 0x007c2ea9) = kSessionRace;  // sessionType
    gp4::call_regs(0x00522967, *r);               // Grid_BuildStartOrderWithoutQualifying
    gp4::call_regs(0x00522a27, *r);               // Grid_MoveHumansToFront
    gp4::call_regs(0x00522bdf, *r);               // Grid_StoreOrderAsStartGrid
    gp4::call_regs(0x00522b58, *r);               // Field_LoadFromStartGrid
    gp4::call_regs(0x0051d0d7, *r);               // TexLoad_LoadRainMapAndSetFailFlag
    gp4::call_regs(0x0043bdf3, *r);               // Session_PrepareSetupsBeforeWarmupOrRace
    return true;
}

// Runs the race of a network session, or goes on with one from a saved game, and shows its results. The registers are
// kept (pushal/popal).
// FUNCTION: GP4 0x00512064
void __cdecl GameFlow_RunNetworkSessionRace(gp4::Regs* r)
{
    GP4_GLOBAL(uint8_t, 0x007c2e8c) = 0;  // g_bGameFlow_IsChampionship_NoReader
    gp4::Regs regs = *r;
    if (GP4_GLOBAL(uint16_t, kResumeStage) != 0 || PrepareRace(&regs)) {
        gp4::call_regs(0x005112af, regs);  // Session_RunWithPauseMenus_CF
        const uint32_t sessionFlags = regs.eflags;
        gp4::call_regs(0x005117d3, regs);  // Session_CleanUpAfterSession
        if (!(sessionFlags & gp4::flags::CF) && !(GP4_GLOBAL(uint8_t, 0x007c2eab) & 0x80)) {  // g_bSession_LeftViaPauseMenu
            RunCommand(&regs, kCmdNetResults);
        }
    }
    GP4_GLOBAL(uint8_t, 0x007c2e74) = 0;  // g_bQuickRace_SetupActive
}
GP4_IMPL(0x00512064, GameFlow_RunNetworkSessionRace, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+state_0066d8c0; model=0x532360+0x511023+0x522967+0x522a27+0x522bdf+0x522b58+0x51d0d7+0x43bdf3+0x5112af+0x5117d3+0x5335f7; gfields={0x007c2e70:u16{=0,0,0,1,7}}")
