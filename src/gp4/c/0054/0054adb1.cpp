#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kConnected = 0x007aafd3;   // g_bNetLink_IsConnected
static const uint32_t kHasControl = 0x007ab1a0;  // g_bNetLink_ThisMachineHasControl
static const uint32_t kNestDelta = 0x0082fd6d;   // g_bMenu_PopupNestDelta
static const uint32_t kTeamPanel = 0x0082fd5e;   // g_bMenu_TeamPanelActive
enum { kCmdPassControl = 9 };

static __declspec(noinline) void UpdateMenuAnimations(gp4::Regs* r)
{
    gp4::call_regs(0x005285f3, *r);  // MenuAnim_UpdateIntroChannel1
    gp4::call_regs(0x005284fc, *r);  // MenuAnim_UpdateTeamLogoChannel2
}

static __declspec(noinline) void ResetMenuEvents(gp4::Regs* r)
{
    gp4::call_regs(0x0053c374, *r);  // MenuInput_ResetEvents
}

static __declspec(noinline) void WaitForPacket(gp4::Regs* r)
{
    gp4::call_regs(0x0054a2c3, *r);  // NetLink_WaitReceiveAndDispatchPacket
}

// Gives the control of the menus to the other linked machine, or waits for it when that machine has it. Returns CF set
// when there is no link.
// FUNCTION: GP4 0x0054adb1
void __cdecl NetLink_PassControlToOtherMachine_CF(gp4::Regs* r)
{
    GP4_GLOBAL(uint8_t, kTeamPanel) = 0;
    UpdateMenuAnimations(r);
    r->eax = 0x301;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
    gp4::call_regs(0x0054a82b, *r);  // NetLink_AlignTurnToControl_CF
    GP4_GLOBAL(uint8_t, kNestDelta) = 1;
    gp4::call_regs(0x0054a78b, *r);  // NetLink_ApplyPopupNestDelta_CF
    gp4::call_regs(0x0054a82b, *r);  // NetLink_AlignTurnToControl_CF
    if (!(r->eflags & gp4::flags::CF)) {
        if (GP4_GLOBAL(uint8_t, kHasControl) == 0xff) {
            ResetMenuEvents(r);
            GP4_GLOBAL(uint8_t, kHasControl) = 0;
            r->eax = (r->eax & 0xffffff00u) | kCmdPassControl;
            gp4::call_regs(0x0054ac8b, *r);  // NetLink_SendCommand_AL
            WaitForPacket(r);
            GP4_GLOBAL(uint8_t, kTeamPanel) = 0xff;
            UpdateMenuAnimations(r);
            r->esi = 0x008331d4;             // g_anNetLinkControlSwappedOther_MsgBoxDef
            gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
        } else {
            GP4_GLOBAL(uint8_t, kTeamPanel) = 0xff;
            while (GP4_GLOBAL(uint8_t, kConnected) == 0xff) {
                ResetMenuEvents(r);
                gp4::call_regs(0x0054ac83, *r);  // NetLink_SendIdle_Cmd03
                WaitForPacket(r);
                if (GP4_GLOBAL(uint8_t, kHasControl) == 0xff) {
                    break;
                }
            }
        }
    }
    ResetMenuEvents(r);
    gp4::call_regs(0x0054aff0, *r);  // NetLink_SyncBarrier_Cmd0D0E_CF
    GP4_GLOBAL(uint8_t, kNestDelta) = 0xff;
    gp4::call_regs(0x0054a78b, *r);  // NetLink_ApplyPopupNestDelta_CF
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(GP4_GLOBAL(uint8_t, kConnected), 0xffu));
}
GP4_IMPL(0x0054adb1, NetLink_PassControlToOtherMachine_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+keys_0052848b+frames_008174f8+mode_007aafd3+flag_007ab020+cell_0053ae38+drv22_0052d402+state_0054b978+keyq_008245c0; model=0x54a82b+0x54a78b+0x54a2c3+0x53c8c8+0x54aff0; gfields={0x007aafd3:u8{=0xff,0xff,0}, 0x007ab1a0:u8{=0,0xff}}")
