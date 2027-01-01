#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kViewMode = 0x0066d7a4;      // g_bView_Mode
static const uint32_t kRenderMode = 0x00a6e21c;    // g_bView_ModeForRenderer
static const uint32_t kFastTick = 0x0088f63a;      // g_bSim_FastTickMode
static const uint32_t kTicksLeft = 0x00866e8c;     // g_wAccelTime_TicksLeftInBatch
static const uint32_t kExitReason = 0x007c2ead;    // g_bSession_ExitReasonBits
enum { kTicksPerBatch = 50, kNoView = 0x80, kExitSession = 0x20, kExitRaceOver = 0x40, kSessionRace = 0x80 };

static __declspec(noinline) uint8_t TestExit(gp4::Regs* r, uint8_t bit)
{
    const uint8_t set = GP4_GLOBAL(uint8_t, kExitReason) & bit;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic8(set));
    return set;
}

// Simulates up to 50 ticks of a replay from the recorded input, without a picture. Ticks in which the player's car
// crosses the line do not count.
// FUNCTION: GP4 0x005243e2
void __cdecl ReplayRebuild_ResimulateFromInputLog_Batch50(gp4::Regs* r)
{
    r->eax = (r->eax & 0xffffff00u) | GP4_GLOBAL(uint8_t, kViewMode);
    const uint32_t view = r->eax;
    GP4_GLOBAL(uint8_t, kFastTick) = 0xc0;
    GP4_GLOBAL(uint8_t, kViewMode) = kNoView;
    GP4_GLOBAL(uint8_t, kRenderMode) = kNoView;
    GP4_GLOBAL(uint16_t, kTicksLeft) = kTicksPerBatch;
    for (;;) {
        gp4::call_regs(0x0051d4e5, *r);  // Input_ResetControlBits
        gp4::call_regs(0x0051d7e2, *r);  // Input_ReapplyControlSetsAtSessionStartTime
        gp4::call_regs(0x005209e6, *r);  // ReplaySnap_UpdateSaveTriggers
        gp4::call_regs(0x00520815, *r);  // HotLapInput_ReadNextToPlayerCar_CF
        gp4::call_regs(0x0052244b, *r);  // RaceKeys_HandleDrivingAidToggles
        gp4::call_regs(0x0040f943, *r);  // Sim_Tick
        if (TestExit(r, kExitSession)) break;
        if (GP4_GLOBAL(uint8_t, 0x006f2f67) == 0xff) continue;  // g_bSimStep_PlayerCarCrossedLine
        const int32_t clock = GP4_GLOBAL(int32_t, 0x0066d814);      // raceClock
        const int32_t replayEnd = GP4_GLOBAL(int32_t, 0x00679b08);  // g_nReplay_LiveTimeAtEntry
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(clock, replayEnd));
        if (clock >= replayEnd) break;
        const uint16_t ticks = GP4_GLOBAL(uint16_t, kTicksLeft);
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub16(ticks, 1));
        GP4_GLOBAL(uint16_t, kTicksLeft) = static_cast<uint16_t>(ticks - 1);
        if (ticks == 1) break;
    }
    GP4_GLOBAL(uint8_t, kFastTick) = 0;
    r->eax = view;
    GP4_GLOBAL(uint8_t, kViewMode) = static_cast<uint8_t>(view);
    GP4_GLOBAL(uint8_t, kRenderMode) = static_cast<uint8_t>(view);
}
GP4_IMPL(0x005243e2, ReplayRebuild_ResimulateFromInputLog_Batch50, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x51d4e5+0x51d7e2+0x5209e6+0x520815+0x52244b+0x40f943; gfields={0x0066d7a4:u8, 0x00679b08:u32{=2000}}")
