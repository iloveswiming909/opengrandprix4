#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kContents = 0x0062f8f4;  // g_dwNet_PacketContentMask
static const uint32_t kHumanCar = 0x0062f8b0;  // g_pNet_LocalHumanCar
enum { kTime = 2, kHumanRecord = 4, kAiRecord = 8, kMasterContents = 0x23, kSet = 0xff };

static __declspec(noinline) bool IsMaster() { return GP4_GLOBAL(uint8_t, 0x007a8df8) == kSet; }

static __declspec(noinline) void Send(gp4::Regs* r)
{
    r->esi = GP4_GLOBAL(uint32_t, kHumanCar);
    gp4::call_regs(0x00445b89, *r);  // NetSync_SendTickPacket
}

// Waits for the packets of the others: until this machine's turn, or until all have come or the time is over.
static __declspec(noinline) void Receive(gp4::Regs* r, bool untilMyTurn)
{
    GP4_GLOBAL(uint8_t, 0x0062f8fa) = untilMyTurn ? 0 : kSet;  // g_bNetRx_PhaseAllowTimeout
    GP4_GLOBAL(uint8_t, 0x0062f8fb) = untilMyTurn ? kSet : 0;  // g_bNetRx_PhaseUntilMyTurn
    gp4::call_regs(0x00445b9a, *r);  // NetSync_ReceiveLoopUntilPeersReported
}

static void SendAsMaster(gp4::Regs* r)
{
    gp4::call_regs(0x00445e43, *r);  // NetSync_Master_PickNextAiCarToSend
    uint32_t contents = kMasterContents;
    if (GP4_GLOBAL(uint32_t, kHumanCar) != 0) contents |= kHumanRecord;
    if (GP4_GLOBAL(int32_t, 0x0062f8b4) != -1) contents |= kAiRecord;  // g_dwNet_Master_AiCarToSendPtr
    GP4_GLOBAL(uint32_t, kContents) = contents;
    r->eax = contents;
    Send(r);
    GP4_GLOBAL(uint32_t, 0x0062f8e0) = 0;  // g_dwNet_Master_LeavingPeersMask
}

static void SendAsClient(gp4::Regs* r)
{
    GP4_GLOBAL(uint32_t, 0x0062f8e0) = 0;  // g_dwNet_Master_LeavingPeersMask
    GP4_GLOBAL(uint32_t, 0x0062f930) = 0xffffffff;  // g_nNet_MasterGameTime
    Receive(r, true);
    if (GP4_GLOBAL(uint32_t, kHumanCar) == 0) return;
    GP4_GLOBAL(uint32_t, kContents) = kTime | kHumanRecord;
    r->eax = kTime | kHumanRecord;
    Send(r);
}

static void Exchange(gp4::Regs* r)
{
    GP4_GLOBAL(uint32_t, 0x0062f8c0) = 1u << (GP4_GLOBAL(uint8_t, 0x007ab022) & 0x1f);  // g_dwNet_PeersReportedMask, g_bNet_OwnNodeId
    if (IsMaster())
        SendAsMaster(r);
    else
        SendAsClient(r);
    Receive(r, false);
}

// Exchanges the packets of one step of the race with the other machines; a client repeats it while it is behind.
// FUNCTION: GP4 0x00445d60
void __cdecl NetSync_ExchangeTickPackets(gp4::Regs* r)
{
    if (GP4_GLOBAL(uint8_t, 0x0062f8f9) != kSet) Exchange(r);  // g_bNet_RunExtraTickCatchUp
    while (!IsMaster()) {
        gp4::call_regs(0x00445d18, *r);  // NetSync_Client_CompareTimeWithMaster
        if (GP4_GLOBAL(uint8_t, 0x0062f8f8) != kSet) return;  // g_bNet_RepeatExchange
        Exchange(r);
    }
}
GP4_IMPL(0x00445d60, NetSync_ExchangeTickPackets, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x445e43+0x445b89+0x445b9a+0x445d18; gfields={0x0062f8f9:u8{=0,0,0xff}, 0x007a8df8:u8{=0,0xff}, 0x0062f8b0:u32{=0,0x0066fef0}, 0x007ab022:u8{=0,1,3}}")
