#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kConnected = 0x007aafd3;     // g_bNetLink_IsConnected
static const uint32_t kSeqNo = 0x007aafd0;         // g_bNetLink_SeqNo
static const uint32_t kRxSeqNo = 0x007aafd1;       // g_bNetLink_RxSeqNo
static const uint32_t kRxIsResend = 0x007aafd2;    // g_bNetLink_RxIsResend
static const uint32_t kRetries = 0x007aafdd;       // g_bNetLink_TimeoutRetriesLeft
static const uint32_t kTimer = 0x007a9476;         // g_wTimer_Countdown4Ticks
enum { kSeqMask = 7, kResendBit = 8, kTimeoutTicks = 8, kMaxRetries = 40 };

static __declspec(noinline) void SendHistorySlot(gp4::Regs* r, uint8_t slot, uint8_t resend)
{
    r->eax = (r->eax & 0xffff0000u) | (static_cast<uint32_t>(resend) << 8) | slot;
    gp4::call_regs(0x0054b910, *r);  // NetLink_SendHistorySlot_AL_AHresend
}

static __declspec(noinline) bool Receive(gp4::Regs* r)
{
    // g_dwNet_SessionKind_0Link_1Network: a network session has no packets here, and eax stays as it is.
    if (GP4_GLOBAL(uint32_t, 0x007ab4b8) != 1) {
        const uint32_t ebx = r->ebx, ecx = r->ecx, edx = r->edx;
        gp4::call_regs(0x00507360, *r);  // DPlay_ReceiveMessage_RetEAX
        r->ebx = ebx;
        r->ecx = ecx;
        r->edx = edx;
    }
    return r->eax != 0;
}

// Takes the sequence number of the received packet apart. Returns how far this machine is ahead of it (0 to 7).
static __declspec(noinline) uint32_t SequenceDistance(gp4::Regs* r)
{
    const uint8_t header = GP4_GLOBAL(uint8_t, 0x007a97b0);  // g_abNetPacketBuf
    const uint8_t resend = (header & kResendBit) ? 0xff : 0;
    GP4_GLOBAL(uint8_t, kRxSeqNo) = header & kSeqMask;
    GP4_GLOBAL(uint8_t, kRxIsResend) = resend;
    const uint32_t distance = (GP4_GLOBAL(uint8_t, kSeqNo) - GP4_GLOBAL(uint8_t, kRxSeqNo)) & kSeqMask;
    r->eax = (r->eax & 0xffff0000u) | (static_cast<uint32_t>(resend) << 8) | distance;
    return distance;
}

// The partner missed packets: sends everything from its sequence number on again.
static __declspec(noinline) void ResendFrom(gp4::Regs* r)
{
    uint8_t slot = GP4_GLOBAL(uint8_t, kRxSeqNo);
    for (;;) {
        SendHistorySlot(r, slot, 0xff);
        if (slot == GP4_GLOBAL(uint8_t, kSeqNo)) break;
        slot = (slot + 1) & kSeqMask;
    }
}

enum Event { kTimedOut, kPacket, kStartAgain, kKeepWaiting, kOutOfStep };

// Sorts out a received packet: the next one in the sequence, a repeat, or a sign that the partner missed something.
static Event Classify(gp4::Regs* r)
{
    const uint32_t distance = SequenceDistance(r);
    if (distance == 0) return kPacket;
    if (distance == 4) return kOutOfStep;
    if (distance > 4 || GP4_GLOBAL(uint8_t, kRxIsResend) == 0xff) return kKeepWaiting;
    ResendFrom(r);
    return kStartAgain;
}

// Waits for the next packet of the partner, without running its command. Returns CF set when the link is lost or out of
// step.
// FUNCTION: GP4 0x0054b9a9
void __cdecl NetLink_WaitReceiveOld_NoDispatch_Unreferenced_CF(gp4::Regs* r)
{
start:
    GP4_GLOBAL(uint8_t, kRetries) = kMaxRetries;
    for (;;) {
        GP4_GLOBAL(uint16_t, kTimer) = kTimeoutTicks;
        bool received;
        do {
            received = Receive(r);
        } while (!received && GP4_GLOBAL(uint16_t, kTimer) != 0);
        if (received) {
            const Event event = Classify(r);
            if (event == kKeepWaiting) continue;
            if (event == kStartAgain) goto start;
            if (event == kPacket) {
                gp4::call_regs(0x0054ba6b, *r);  // NetLink_AdvanceSeqNo
                r->eflags &= ~gp4::flags::CF;
            } else {
                r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(r->eax & 0xff, 4)) | gp4::flags::CF;
            }
            return;
        }
        SendHistorySlot(r, GP4_GLOBAL(uint8_t, kSeqNo), 0);
        const uint8_t retries = GP4_GLOBAL(uint8_t, kRetries);
        GP4_GLOBAL(uint8_t, kRetries) = retries - 1;
        if (retries == 1) break;
    }
    GP4_GLOBAL(uint8_t, kConnected) = 0;
    GP4_GLOBAL(uint8_t, 0x007aafd8) = 0xff;  // g_bNetLink_LinkLostFlag
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(1, 1)) | gp4::flags::CF;
}
GP4_IMPL(0x0054b9a9, NetLink_WaitReceiveOld_NoDispatch_Unreferenced_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x507360+0x507410; gfields={0x007aa7b0*0x820/1:u8, 0x007aa7b0*8/0x104:u32[1..0x100], 0x007aafd3:u8{=0xff}, 0x00b1bb4c:u32{=0}, 0x007aafd0:u8[0..7], 0x007ab4b8:u32{=0}}")
