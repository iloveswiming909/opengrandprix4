#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kConnected = 0x007aafd3;       // g_bNetLink_IsConnected
static const uint32_t kPartnerFrameRate = 0x008270be;  // g_abNetLink_Cmd15Data_9
static const uint32_t kPartnerIsAutomatic = 0x008270c6;
static const uint32_t kAutoProfiles = 0x007ad848;  // g_dwGfxRes_AutoProfileMaskByMode, one bit per resolution
enum { kProfileFrameRate = 0x18, kCmdFrameRate = 0x15 };

// Sends the frame rate settings of this machine to the linked one and takes the partner's over: the machine with control
// keeps the larger frame rate, the other one the automatic profile setting. Returns CF set when the link is lost.
// FUNCTION: GP4 0x0053069d
void __cdecl GfxLink_ExchangeFrameRateWithPartner_CF(gp4::Regs* r)
{
    gp4::call_regs(0x005318d1, *r);             // GfxDetail_GetTargetFrameTime_RetEAX
    GP4_GLOBAL(uint32_t, 0x007a97b2) = r->eax;  // the packet
    gp4::call_regs(0x00531803, *r);             // GfxDetail_SelectActiveProfile_RetEBX
    r->eax = GP4_GLOBAL(uint32_t, r->ebx + kProfileFrameRate);
    GP4_GLOBAL(uint32_t, 0x007a97b6) = r->eax;
    GP4_GLOBAL(uint32_t, 0x008270cf) = r->eax;  // g_nGfxLink_LastSentFrameRate_NoReader
    gp4::call_regs(0x00531847, *r);             // GfxRes_IsAutoProfileMode_CF
    GP4_GLOBAL(uint8_t, 0x007a97ba) = (r->eflags & gp4::flags::CF) ? 0xff : 0;
    r->eax = (r->eax & 0xffffff00u) | kCmdFrameRate;
    gp4::call_regs(0x0054ac8b, *r);  // NetLink_SendCommand_AL
    gp4::call_regs(0x0054a2c3, *r);  // NetLink_WaitReceiveAndDispatchPacket
    if (GP4_GLOBAL(uint8_t, kConnected) == 0xff) {
        gp4::call_regs(0x0054aff0, *r);  // NetLink_SyncBarrier_Cmd0D0E_CF
        if (!(r->eflags & gp4::flags::CF)) {
            if (GP4_GLOBAL(uint8_t, 0x007ab1a0) != 0) {  // g_bNetLink_ThisMachineHasControl
                gp4::call_regs(0x005318d1, *r);          // GfxDetail_GetTargetFrameTime_RetEAX
                if (r->eax <= GP4_GLOBAL(uint32_t, kPartnerFrameRate)) {
                    r->eax = GP4_GLOBAL(uint32_t, kPartnerFrameRate);
                }
                gp4::call_regs(0x00531803, *r);  // GfxDetail_SelectActiveProfile_RetEBX
                GP4_GLOBAL(uint32_t, r->ebx + kProfileFrameRate) = r->eax;
            } else {
                gp4::call_regs(0x00530774, *r);  // Gfx_GetCurrentResolutionMode_RetEAX
                r->eax = 1u << (r->eax & 31);
                if (GP4_GLOBAL(uint8_t, kPartnerIsAutomatic) != 0) {
                    GP4_GLOBAL(uint32_t, kAutoProfiles) |= r->eax;
                } else {
                    r->eax = ~r->eax;
                    GP4_GLOBAL(uint32_t, kAutoProfiles) &= r->eax;
                }
            }
        }
    }
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(GP4_GLOBAL(uint8_t, kConnected), 0xffu));
}
GP4_IMPL(0x0053069d, GfxLink_ExchangeFrameRateWithPartner_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+sel_00531859+rsrec_007ad638+recip_005318d1+cb_00531648+bits_007ad844+state_0054b978+mode_007aafd3; model=0x54a2c3+0x54aff0; gfields={0x007aafd3:u8{=0xff,0xff,0}, 0x007ab1a0:u8{=0,0xff}}")
