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

// 50 simulation ticks in accelerated time, without a picture; ends early with the session or the race.
// FUNCTION: GP4 0x00524372
void __cdecl AccelTime_RunBatchOf50Ticks_Local(gp4::Regs* r)
{
    gp4::call_regs(0x0040fa01, *r);  // Player_ClearInputsAndLinkGarageRequest
    const uint32_t view = (r->eax & 0xffffff00u) | GP4_GLOBAL(uint8_t, kViewMode);
    GP4_GLOBAL(uint8_t, kFastTick) = 0x80;
    GP4_GLOBAL(uint8_t, kViewMode) = kNoView;
    GP4_GLOBAL(uint8_t, kRenderMode) = kNoView;
    GP4_GLOBAL(uint16_t, kTicksLeft) = kTicksPerBatch;
    for (;;) {
        gp4::call_regs(0x0051d7e2, *r);  // Input_ReapplyControlSetsAtSessionStartTime
        gp4::call_regs(0x0040f943, *r);  // Sim_Tick
        if (GP4_GLOBAL(uint8_t, 0x007c2ea9) == kSessionRace) {  // sessionType
            if (TestExit(r, kExitRaceOver)) {
                gp4::call_regs(0x0052046a, *r);  // Race_ClassifyResultsIfRaceFinished
                break;
            }
        } else if (TestExit(r, kExitSession)) {
            break;
        }
        const uint16_t ticks = GP4_GLOBAL(uint16_t, kTicksLeft);
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub16(ticks, 1));
        GP4_GLOBAL(uint16_t, kTicksLeft) = static_cast<uint16_t>(ticks - 1);
        if (ticks == 1) break;
    }
    GP4_GLOBAL(uint8_t, kFastTick) = 0;
    r->eax = view;
    GP4_GLOBAL(uint8_t, kViewMode) = static_cast<uint8_t>(view);
}
GP4_IMPL(0x00524372, AccelTime_RunBatchOf50Ticks_Local, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x40fa01+0x51d7e2+0x40f943+0x52046a; gfields={0x0066d7a4:u8, 0x007c2ea9:u8{=0x80,0x80,1,2}}")
