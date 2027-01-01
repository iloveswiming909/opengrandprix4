#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kReported = 0x0062f8c0;  // g_dwNet_PeersReportedMask
enum { kTickPacket = 1, kFromMaster = 0x80, kTimeout = 0x40, kSet = 0xff };

static __declspec(noinline) void Count(uint32_t counter) { GP4_GLOBAL(uint32_t, counter) += 1; }

// Takes the packet in. Returns true when it was the one before this machine's turn.
static bool HandlePacket(gp4::Regs* r)
{
    Count(0x0062f960);  // g_nNetStat_TickRxAll
    gp4::call_regs(0x004459b7, *r);  // NetSync_Master_AccumulatePeerStatus
    if (GP4_GLOBAL(uint8_t, 0x0062f8eb) != kTickPacket) return false;  // g_bNet_MsgType
    GP4_GLOBAL(uint32_t, kReported) |= 1u << (GP4_GLOBAL(uint8_t, 0x0062f8ea) & 0x1f);  // g_bNetRx_SenderNodeId
    Count(0x0062f95c);  // g_nNetStat_TickRxType1
    if (GP4_GLOBAL(uint8_t, 0x0062f8ed) & kFromMaster) {  // g_bNet_PacketFlags
        Count(0x0062f964);  // g_nNetStat_TickRxFromMaster
        // g_nNet_MasterGameTime, g_nNetRx_SenderGameTime
        GP4_GLOBAL(uint32_t, 0x0062f930) = GP4_GLOBAL(uint32_t, 0x0062f92c);
    }
    if (GP4_GLOBAL(uint8_t, 0x0062f8fb) != kSet) return false;  // g_bNetRx_PhaseUntilMyTurn
    // g_bNetRx_SenderOrderIdx, g_bNet_OwnOrderIdx
    return static_cast<uint8_t>(GP4_GLOBAL(uint8_t, 0x0062f8e9) + 1) == GP4_GLOBAL(uint8_t, 0x0062f8ef);
}

// Receives packets until every other machine has reported, it is this machine's turn, or 64 quarter ticks are over.
// FUNCTION: GP4 0x00445b9a
void __cdecl NetSync_ReceiveLoopUntilPeersReported(gp4::Regs* r)
{
    GP4_GLOBAL(uint32_t, 0x0062f934) = GP4_GLOBAL(uint32_t, 0x0066d814);  // g_nNetRx_LoopStartTime_NoReader, raceClock
    const uint32_t start = GP4_GLOBAL(uint32_t, 0x0081e5bc);  // g_nTimer_QuarterTickCount
    r->ecx = start;
    for (;;) {
        gp4::call_regs(0x00445a59, *r);  // NetSync_ReceiveAndParsePacket_CF
        if (r->eflags & gp4::flags::CF) {
            if (HandlePacket(r)) {
                // The upper bytes come from the master's time or the node number.
                const uint32_t last = (GP4_GLOBAL(uint8_t, 0x0062f8ed) & kFromMaster) ? GP4_GLOBAL(uint32_t, 0x0062f930)
                                                                                     : GP4_GLOBAL(uint8_t, 0x0062f8ea) & 0x1f;
                r->eax = (last & 0xffffff00u) | GP4_GLOBAL(uint8_t, 0x0062f8ef);
                return;
            }
            continue;
        }
        r->eax = GP4_GLOBAL(uint32_t, kReported);
        if (r->eax == GP4_GLOBAL(uint32_t, 0x0062f8c8)) return;  // g_dwNet_ActivePeersMask
        r->eax = GP4_GLOBAL(uint32_t, 0x0081e5bc) - start;
        if (r->eax < kTimeout) continue;
        if (GP4_GLOBAL(uint8_t, 0x0062f8fa) != kSet) continue;  // g_bNetRx_PhaseAllowTimeout
        Count(0x0062f954);  // g_nNetStat_RxTimeouts
        return;
    }
}
GP4_IMPL(0x00445b9a, NetSync_ReceiveLoopUntilPeersReported, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); model=0x445a59+0x4459b7; gfields={0x0062f8c8:u32{=0xf,3,0xf}, 0x0062f8c0:u32{=0,1,2}, 0x0062f8fa:u8{=0xff,0xff,0}, 0x0062f8fb:u8{=0,0xff}, 0x0062f8ef:u8{=1,2,3}, 0x0081e5bc:u32{=0}}; wall=3600; stop=600")
