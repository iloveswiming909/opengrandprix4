#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kTicks = 0x0081e5bc;     // g_nTimer_QuarterTickCount
static const uint32_t kLastSend = 0x008305ac;  // g_nNet_StartSyncLastSendTick
enum { kReady = 2, kResendTicks = 0x24 };

static __declspec(noinline) bool IsSessionRunning(gp4::Regs* r)
{
    gp4::call_regs(0x005419d7, *r);  // Net_IsSessionState1or2_ZF
    return (r->eflags & gp4::flags::ZF) != 0;
}

// Reports that this player is ready to start and waits until all players are; repeats the report every 0x24 quarter ticks.
// FUNCTION: GP4 0x0053fb83
void __cdecl Net_StartSync_WaitAllPlayersState2(gp4::Regs* r)
{
    while (IsSessionRunning(r)) {
        GP4_GLOBAL(uint32_t, kLastSend) = GP4_GLOBAL(uint32_t, kTicks);
        r->eax = kReady;
        gp4::call_regs(0x005402cc, *r);  // Net_SetLocalReadyState_AL
        gp4::call_regs(0x0054036e, *r);  // Net_Host_BroadcastSessionState
        do {
            if (!IsSessionRunning(r)) {
                return;
            }
            gp4::call_regs(0x0054032a, *r);  // Net_PollPerFrame
            gp4::call_regs(0x00509b50, *r);  // Win_WaitWhileInactive_PumpMessages
            r->eax = kReady;
            gp4::call_regs(0x00541cdb, *r);  // Net_CountPlayersNotInState_EAX
            if (r->eax == 0) {
                gp4::call_regs(0x0053fe36, *r);  // Net_Host_ResetReadyStatesAfterStart
                return;
            }
            r->eax = GP4_GLOBAL(uint32_t, kTicks) - GP4_GLOBAL(uint32_t, kLastSend);
        } while (r->eax < kResendTicks);
    }
}
GP4_IMPL(0x0053fb83, Net_StartSync_WaitAllPlayersState2, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x5402cc+0x54036e+0x54032a+0x509b50+0x541cdb+0x53fe36; gfields={0x007ab020:u8{=0,1,2,2}, 0x0081e5bc:u32[0..0x40]}")
