#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kWindow = 0x0084bec4;      // g_abNetLinkMessageWindow_MenuDef
static const uint32_t kNestDepth = 0x0082fd6c;   // g_bMenu_PopupNestDepth
static const uint32_t kHasControl = 0x007ab1a0;  // g_bNetLink_ThisMachineHasControl
static const uint32_t kLocalDialog = 0x007aafe0;    // g_bNetLink_LocalDialogActive
static const uint32_t kPartnerDialog = 0x007aafe1;  // g_bNetLink_PartnerLocalDialogActive
static const uint32_t kInputLocked = 0x0082fd44;    // g_bMenu_InputLockedToItem
enum { kItemDisabled = 0x10 };

static __declspec(noinline) uint32_t FirstItem() { return GP4_GLOBAL(uint32_t, kWindow); }

// The titles of the window's second part, for the side with control and for the other one.
static __declspec(noinline) void SetTitles(uint32_t withControl, uint32_t without, uint32_t partnerWith, uint32_t partnerWithout)
{
    const uint32_t part = GP4_GLOBAL(uint32_t, kWindow + 0x18);
    const bool control = GP4_GLOBAL(uint8_t, kHasControl) == 0xff;
    GP4_GLOBAL(uint32_t, part + 8) = control ? withControl : without;
    GP4_GLOBAL(uint32_t, part + 0x14) = control ? partnerWith : partnerWithout;
}

// Lets the player type a message, with the input locked to the text box.
static void EditMessage(gp4::Regs* r)
{
    uint32_t item = kWindow;
    for (int i = 0; i < 3; ++i)
        item = GP4_GLOBAL(uint32_t, item);
    const uint32_t box = GP4_GLOBAL(uint32_t, item + 0xe);
    const uint32_t text = GP4_GLOBAL(uint32_t, box);
    GP4_GLOBAL(uint32_t, box + 4) = text;
    GP4_GLOBAL(uint32_t, box + 8) = text;
    GP4_GLOBAL(uint8_t, text) = 0;
    r->esi = kWindow;
    r->eax = text & 0xffffff00u;
    gp4::call_regs(0x0054faff, *r);  // WinStack_Push_ESIdef_ALtype
    GP4_GLOBAL(uint8_t, kInputLocked) = 0xff;
    GP4_GLOBAL(uint32_t, 0x0082fd40) = GP4_GLOBAL(uint8_t, kWindow + 0xc);  // g_nMenu_InputLockItemNo
    r->edi = box;
    r->esi = item;
    r->ebx = GP4_GLOBAL(uint16_t, item + 4);
    r->eax = GP4_GLOBAL(uint16_t, item + 6);
    r->ebp = GP4_GLOBAL(uint16_t, item + 8);
    r->ecx = GP4_GLOBAL(uint16_t, item + 0xa);
    gp4::call_regs(0x0054dcad, *r);  // XInput_RunEditBox
    GP4_GLOBAL(uint8_t, kInputLocked) = 0;
}

static __declspec(noinline) bool SwapControl(gp4::Regs* r)
{
    gp4::call_regs(0x0054ae7c, *r);  // NetLink_SwapControl_Cmd0A_CF
    return !(r->eflags & gp4::flags::CF);
}

// The message window of a link: the player types a message, the partner gets control and answers. The side whose control
// flag is in al has control again afterwards.
// FUNCTION: GP4 0x0054ab53
void __cdecl NetLink_RunMessageWindow_ALprevControl(gp4::Regs* r)
{
    GP4_GLOBAL(uint8_t, kNestDepth) += 1;
    gp4::call_regs(0x0054eb70, *r);  // IconBar_UpdateLocksForPopupAndLink
    const uint32_t dialog = (r->edx & 0xffffff00u) | GP4_GLOBAL(uint8_t, kLocalDialog);
    const uint8_t control = static_cast<uint8_t>(r->eax);
    GP4_GLOBAL(uint8_t, kLocalDialog) = 0;
    GP4_GLOBAL(uint8_t, kPartnerDialog) = 0;
    GP4_GLOBAL(uint8_t, FirstItem() + 0x1f) |= kItemDisabled;
    SetTitles(0x325, 0x324, 0x326, 0x327);
    EditMessage(r);
    GP4_GLOBAL(uint8_t, FirstItem() + 0x1f) &= ~kItemDisabled;
    GP4_GLOBAL(uint8_t, 0x0082fd45) = 1;  // g_bMenu_FocusedItemNo
    SetTitles(0x32a, 0x328, 0x32b, 0x329);
    if (SwapControl(r)) {
        gp4::call_regs(0x0054fbfb, *r);  // WinStack_RedrawAll
        gp4::call_regs(0x0053d350, *r);  // Menu_RunLoop
    }
    if (control != GP4_GLOBAL(uint8_t, kHasControl)) SwapControl(r);
    gp4::call_regs(0x0054fb87, *r);  // WinStack_Pop
    gp4::call_regs(0x0053c374, *r);  // MenuInput_ResetEvents
    r->edx = dialog;
    GP4_GLOBAL(uint8_t, kLocalDialog) = static_cast<uint8_t>(dialog);
    GP4_GLOBAL(uint8_t, kPartnerDialog) = static_cast<uint8_t>(dialog);
    GP4_GLOBAL(uint8_t, kNestDepth) -= 1;
    gp4::call_regs(0x0054eb70, *r);  // IconBar_UpdateLocksForPopupAndLink
    GP4_GLOBAL(uint8_t, 0x0081e4fb) = 0xff;  // g_bMenu_RedrawAllItems
}
GP4_IMPL(0x0054ab53, NetLink_RunMessageWindow_ALprevControl, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54eb70+0x54faff+0x54dcad+0x54ae7c+0x54fbfb+0x53d350+0x54fb87+0x53c374; gfields={0x0082fd6c:u8[0..3], 0x007aafe0:u8{=0,0xff}, 0x007ab1a0:u8{=0,0xff}}")
