#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kIsConnected = 0x007aafd3;  // g_bNetLink_IsConnected
static const uint32_t kOwnResult = 0x00824566;      // g_bFileIO_ErrorCode
static const uint32_t kPartnerResult = 0x00824567;  // g_bNetLink_PartnerFileResultCode
static const uint32_t kReplyReceived = 0x00824568;  // g_bNetLink_Cmd13ReplyReceived

// Exchanges the result of a file operation with the linked machine (command 13). The menu result flags become 0x8000
// when it failed on either machine, else 0. Nothing happens without a link.
// FUNCTION: GP4 0x0054a268
void __cdecl NetLink_ExchangeFileResultWithPartner_Cmd13(gp4::Regs* r)
{
    GP4_GLOBAL(uint8_t, kPartnerResult) = 0;
    if (GP4_GLOBAL(uint8_t, kIsConnected) != 0xff) {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(GP4_GLOBAL(uint8_t, kIsConnected), 0xffu));
        return;
    }
    GP4_GLOBAL(uint8_t, kReplyReceived) = 0;
    do {
        const uint8_t connected = GP4_GLOBAL(uint8_t, kIsConnected);
        if (connected != 0xff) {
            r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(connected, 0xffu));
            return;
        }
        GP4_GLOBAL(uint8_t, 0x007a97b2) = GP4_GLOBAL(uint8_t, kOwnResult);  // first data byte of the packet
        r->eax = (r->eax & 0xffffff00u) | 0x13u;
        gp4::call_regs(0x0054ac8b, *r);  // NetLink_SendCommand_AL
        gp4::call_regs(0x0054a2c3, *r);  // NetLink_WaitReceiveAndDispatchPacket
    } while (GP4_GLOBAL(uint8_t, kReplyReceived) != 0xff);

    const uint8_t anyError = GP4_GLOBAL(uint8_t, kOwnResult) | GP4_GLOBAL(uint8_t, kPartnerResult);
    const uint16_t resultFlags = anyError != 0 ? 0x8000 : 0;
    r->eax = (r->eax & 0xffffff00u) | anyError;
    r->edx = (r->edx & 0xffff0000u) | resultFlags;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic8(anyError));
    GP4_GLOBAL(uint16_t, 0x007a93e4) = resultFlags;  // g_wMenuOp_ResultFlags
}
GP4_IMPL(0x0054a268, NetLink_ExchangeFileResultWithPartner_Cmd13, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+state_0054b978+mode_007aafd3; model=0x54a2c3; gfields={0x007aafd3:u8{=0xff,0xff,0xff,0}, 0x00824566:u8{=0,0,1,6}}")
