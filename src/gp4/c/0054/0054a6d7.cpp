#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kIsConnected = 0x007aafd3;  // g_bNetLink_IsConnected
static const uint32_t kWaitActive = 0x0083318a;      // g_bNetLink_PartnerBusyWaitActive

// Shows the "other machine is busy" popup and exchanges idle packets until the partner is ready or the link is lost.
// Returns CF clear.
// FUNCTION: GP4 0x0054a6d7
void __cdecl FUN_0054a6d7(gp4::Regs* r)
{
    r->eax = 0xffffffffu;
    gp4::call_regs(0x0053e626, *r);  // MenuBg_SetBitmapNo_EAX
    r->eax = 0;
    gp4::call_regs(0x00549d26, *r);  // MenuScreen_FillWithColor_EAX
    gp4::call_regs(0x0052cbb3, *r);  // Win_PostMsg404AndPump
    r->esi = 0x008334a7;             // g_anNetLinkOtherBusy_PopupDef
    r->eax = (r->eax & 0xffffff00u) | 1u;
    gp4::call_regs(0x0054faff, *r);  // WinStack_Push_ESIdef_ALtype
    gp4::call_regs(0x0054ba6b, *r);  // NetLink_AdvanceSeqNo
    GP4_GLOBAL(uint8_t, kWaitActive) = 0xff;
    do {
        if (GP4_GLOBAL(uint8_t, kIsConnected) != 0xff) {
            break;
        }
        gp4::call_regs(0x0054ac83, *r);  // NetLink_SendIdle_Cmd03
        gp4::call_regs(0x0054a2c3, *r);  // NetLink_WaitReceiveAndDispatchPacket
    } while (GP4_GLOBAL(uint8_t, kWaitActive) == 0xff);
    gp4::call_regs(0x0054fb87, *r);  // WinStack_Pop
    r->eflags &= ~gp4::flags::CF;
}
GP4_IMPL(0x0054a6d7, FUN_0054a6d7, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+state_0054b978; model=0x54a2c3+0x52cbb3+0x54faff+0x54fb87+0x549d26; gfields={0x007aafd3:u8{=0xff,0xff,0xff,0}}")
