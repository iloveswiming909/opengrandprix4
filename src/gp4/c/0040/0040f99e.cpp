#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kTicksLeft = 0x00866e8c;  // g_wAccelTime_TicksLeftInBatch
enum { kTicksPerBatch = 50 };

// 50 simulation steps of a linked race in accelerated time; only the last one exchanges packets with the partner.
// FUNCTION: GP4 0x0040f99e
void __cdecl NetLinkStep_AccelTimeBatchOf50(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    GP4_GLOBAL(uint16_t, kTicksLeft) = kTicksPerBatch;
    while (GP4_GLOBAL(uint16_t, kTicksLeft) != 1) {
        gp4::call_regs(0x00443833, regs);  // Session_UpdatePerStep_NetLink
        gp4::call_regs(0x004362cd, regs);  // Sim_Step
        GP4_GLOBAL(uint16_t, kTicksLeft) -= 1;
    }
    gp4::call_regs(0x004453bc, regs);  // NetMsg_ResetSendBuffer
    gp4::call_regs(0x00443833, regs);  // Session_UpdatePerStep_NetLink
    gp4::call_regs(0x0044528b, regs);  // NetMsg_SendStepPacket
    gp4::call_regs(0x004452a0, regs);  // NetMsg_ReceiveAndProcessAll_CF
    gp4::call_regs(0x004362cd, regs);  // Sim_Step
    gp4::call_regs(0x0044552d, regs);  // NetLink_CalcCarSyncChecksum
    r->eflags = regs.eflags;
}
GP4_IMPL(0x0040f99e, NetLinkStep_AccelTimeBatchOf50, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; wall=3600; model=0x443833+0x4362cd+0x4453bc+0x44528b+0x4452a0+0x44552d")
