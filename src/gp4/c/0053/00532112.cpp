#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kIsConnected = 0x007aafd3;  // g_bNetLink_IsConnected
static const uint32_t kTrackFilesAvailable = 0x007a93b8;  // g_bLoad_TrackFilesAvailable
static const uint32_t kPartnerResult = 0x00824567;        // g_bNetLink_PartnerFileResultCode
static const uint32_t kReplyReceived = 0x00824568;        // g_bNetLink_Cmd13ReplyReceived

// Menu command 6: a loaded game can go on only when its track files exist, over a link on both machines (command 13).
// Shows a message when they do not.
// FUNCTION: GP4 0x00532112
void __cdecl FUN_00532112(gp4::Regs* r)
{
    if (GP4_GLOBAL(uint8_t, kIsConnected) == 0xff) {
        GP4_GLOBAL(uint8_t, kPartnerResult) = 0;
        GP4_GLOBAL(uint8_t, kReplyReceived) = 0;
        do {
            const uint8_t connected = GP4_GLOBAL(uint8_t, kIsConnected);
            if (connected != 0xff) {
                r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(connected, 0xffu));
                return;
            }
            GP4_GLOBAL(uint8_t, 0x007a97b2) = GP4_GLOBAL(uint8_t, kTrackFilesAvailable);  // the packet's first byte
            r->eax = (r->eax & 0xffffff00u) | 0x13u;
            gp4::call_regs(0x0054ac8b, *r);  // NetLink_SendCommand_AL
            gp4::call_regs(0x0054a2c3, *r);  // NetLink_WaitReceiveAndDispatchPacket
        } while (GP4_GLOBAL(uint8_t, kReplyReceived) != 0xff);
        const uint8_t partnerHasFiles = GP4_GLOBAL(uint8_t, kPartnerResult);
        r->eax = (r->eax & 0xffffff00u) | partnerHasFiles;
        GP4_GLOBAL(uint8_t, kTrackFilesAvailable) &= partnerHasFiles;
    }
    const uint8_t available = GP4_GLOBAL(uint8_t, kTrackFilesAvailable);
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(available, 0u));
    if (available == 0) {
        r->esi = 0x00827e29;
        gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
    }
}
GP4_IMPL(0x00532112, FUN_00532112, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+state_0054b978+mode_007aafd3; model=0x54a2c3+0x53c8c8; gfields={0x007aafd3:u8{=0xff,0xff,0xff,0}, 0x007a93b8:u8{=0xff,0xff,0}}")
