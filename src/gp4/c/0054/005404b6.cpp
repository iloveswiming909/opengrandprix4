#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kResult = 0x007ab024;  // g_bNet_RecvResult
enum Result { kNothing = 0, kReceived = 1, kDamaged = 2 };

// Receives one network packet and passes it on: packets of the race only mark the sender as alive, the others run their
// handler.
// FUNCTION: GP4 0x005404b6
void __cdecl Net_ReceiveMenuPacket_Op6E(gp4::Regs* r)
{
    gp4::call_regs(0x00507360, *r);  // DPlay_ReceiveMessage_RetEAX
    if (r->eax == 0) {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(0));
        GP4_GLOBAL(uint8_t, kResult) = kNothing;
        return;
    }
    r->eax = GP4_GLOBAL(uint32_t, 0x00ae6ca4);  // g_dwNet_RecvFromPlayerId
    gp4::call_regs(0x00541d8d, *r);  // Net_FindPlayerSlotIndexById_EAX
    GP4_GLOBAL(uint8_t, 0x007ab023) = static_cast<uint8_t>(r->eax);  // g_bNet_RecvSenderSlot
    gp4::call_regs(0x0054166e, *r);  // NetPkt_StripAndVerifyChecksum_ZF
    if (!(r->eflags & gp4::flags::ZF)) {
        GP4_GLOBAL(uint8_t, kResult) = kDamaged;
        return;
    }
    GP4_GLOBAL(uint8_t, kResult) = kReceived;
    r->esi = 0x007a97b0;  // g_abNetPacketBuf
    r->eax = GP4_GLOBAL(uint32_t, 0x007a97b0);
    if (!(r->eax & 0x80000000u)) {
        gp4::call_regs(0x0054052e, *r);  // Net_OnRacePacket_HoldOffSenderTimeout
        return;
    }
    gp4::call_regs(0x00540554, *r);  // Net_MarkSenderHeardNow
    gp4::call_regs(0x00540574, *r);  // Net_DispatchMenuPacketByType
}
GP4_IMPL(0x005404b6, Net_ReceiveMenuPacket_Op6E, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x507360+0x541d8d+0x54166e+0x54052e+0x540554+0x540574")
