#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kIsConnected = 0x007aafd3;  // g_bNetLink_IsConnected
static const uint32_t kPacketData = 0x007a97b2;

static __declspec(noinline) void SendCommand(gp4::Regs* r, uint32_t command)
{
    r->eax = (r->eax & 0xffffff00u) | command;
    gp4::call_regs(0x0054ac8b, *r);  // NetLink_SendCommand_AL
    gp4::call_regs(0x0054a2c3, *r);  // NetLink_WaitReceiveAndDispatchPacket
}

// Start of a linked menu: the machine with control sends the menu's id and the focused item (command 5), the other one
// answers with an idle packet. Returns CF set when the link is lost.
// FUNCTION: GP4 0x0054a7da
void __cdecl NetLink_MenuStart_SyncFocusedItem_CF(gp4::Regs* r)
{
    if (GP4_GLOBAL(uint8_t, 0x007ab1a0) == 0xff) {  // g_bNetLink_ThisMachineHasControl
        gp4::call_regs(0x0054a848, *r);             // NetLink_WaitUntilHoldingTurnToken_CF
        if (!(r->eflags & gp4::flags::CF)) {
            r->ebx = kPacketData;
            r->esi = GP4_GLOBAL(uint32_t, 0x0082fd34);  // g_dwMenu_CurrentMenuDefPtr
            r->eax = GP4_GLOBAL(uint32_t, r->esi + 0x14);
            GP4_GLOBAL(uint32_t, kPacketData) = r->eax;
            const uint8_t focusedItem = GP4_GLOBAL(uint8_t, 0x0082fd45);  // g_bMenu_FocusedItemNo
            r->eax = (r->eax & 0xffffff00u) | focusedItem;
            GP4_GLOBAL(uint8_t, kPacketData + 4) = focusedItem;
            SendCommand(r, 5);
        }
    } else {
        gp4::call_regs(0x0054a86e, *r);  // NetLink_WaitUntilNotHoldingTurnToken_CF
        if (!(r->eflags & gp4::flags::CF)) {
            SendCommand(r, 3);
        }
    }
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(GP4_GLOBAL(uint8_t, kIsConnected), 0xffu));
}
GP4_IMPL(0x0054a7da, NetLink_MenuStart_SyncFocusedItem_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+state_0054b978+mode_007aafd3; model=0x54a2c3+0x54a848+0x54a86e; gfields={0x007aafd3:u8{=0xff,0xff,0xff,0}, 0x007ab1a0:u8{=0,0xff}, 0x0082fd34:ptr[0x40]:bytes, 0x0082fd45:u8}")
