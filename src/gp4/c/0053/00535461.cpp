#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kConnectionType = 0x007ab4b4;  // g_dwNetLink_ConnectionType

static __declspec(noinline) void OpenPopup(gp4::Regs* r, uint32_t window)
{
    r->esi = window;
    r->eax = (r->eax & 0xffffff00u) | 1;
    gp4::call_regs(0x0054faff, *r);  // WinStack_Push_ESIdef_ALtype
}

static __declspec(noinline) void ShowMessage(gp4::Regs* r, uint32_t message)
{
    r->esi = message;
    gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
}

static __declspec(noinline) bool EscapePressed(gp4::Regs* r)
{
    gp4::call_regs(0x0052d848, *r);  // Key_PopEventIsEscape_RetEAX
    return r->eax != 0;
}

// Gives the link up and brings the menu back to its state without a link.
static __declspec(noinline) void Abandon(gp4::Regs* r)
{
    GP4_GLOBAL(uint8_t, 0x007aafd3) = 0;  // g_bNetLink_IsConnected
    gp4::call_regs(0x0054fb87, *r);  // WinStack_Pop
    GP4_GLOBAL(uint8_t, 0x0082fd6c) = 0;  // g_bMenu_PopupNestDepth
    gp4::call_regs(0x0054eb70, *r);  // IconBar_UpdateLocksForPopupAndLink
    gp4::call_regs(0x005072f0, *r);  // DPlay_CloseLinkSession
    r->eax = 7;
    gp4::call_regs(0x0054eb33, *r);  // IconBar_SetItemsHiddenByMask_EAX
}

// The first packet of the partner: sequence number 0, two bytes, command 1.
static bool IsHello(gp4::Regs* r)
{
    const uint8_t header = GP4_GLOBAL(uint8_t, 0x007a97b0);  // g_abNetPacketBuf
    if ((header & 7) != 0 || GP4_GLOBAL(uint32_t, 0x007a97ac) != 2) return false;  // g_nNetPacketLen
    r->edx = (r->edx & 0xffffff00u) | (GP4_GLOBAL(uint8_t, 0x007a97b1) & 0x1f);
    return (r->edx & 0xff) == 1;
}

static bool WaitForHello(gp4::Regs* r)
{
    for (;;) {
        gp4::call_regs(0x00509b50, *r);  // Win_WaitWhileInactive_PumpMessages
        if (EscapePressed(r)) return false;
        const uint32_t ebx = r->ebx, ecx = r->ecx, edx = r->edx;
        gp4::call_regs(0x00507360, *r);  // DPlay_ReceiveMessage_RetEAX
        r->ebx = ebx;
        r->ecx = ecx;
        r->edx = edx;
        if (r->eax == 0) continue;
        gp4::call_regs(0x0052aca3, *r);  // Clock_StoreLinkStartTime
        if (IsHello(r)) return true;
    }
}

// Opens a link on this machine and waits until the partner calls. Returns CF set when that failed or the player stopped it.
// FUNCTION: GP4 0x00535461
void __cdecl LinkMenu_HostWaitForPartner_CF(gp4::Regs* r)
{
    OpenPopup(r, GP4_GLOBAL(uint32_t, kConnectionType) == 1 ? 0x00828eb0 : 0x00828e8c);
    gp4::call_regs(0x00506ee0, *r);  // DPlay_OpenCreateSessionAndPlayer
    if (r->eax != 0 && WaitForHello(r)) {
        gp4::call_regs(0x0054ba6b, *r);  // NetLink_AdvanceSeqNo
        gp4::call_regs(0x0054fb87, *r);  // WinStack_Pop
        GP4_GLOBAL(uint8_t, 0x007aafd9) = 0xff;  // g_bNetLink_HoldsTurnToken
        GP4_GLOBAL(uint8_t, 0x00833210) = 0;     // g_bNetLink_Flag833210_NoReader
        ShowMessage(r, 0x00828ed0);
        r->eflags &= ~gp4::flags::CF;
        return;
    }
    Abandon(r);
    ShowMessage(r, 0x00828ef8);
    gp4::call_regs(0x005ae990, *r);
    r->eflags |= gp4::flags::CF;
}
GP4_IMPL(0x00535461, LinkMenu_HostWaitForPartner_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54fb87+0x54eb70+0x5072f0+0x54eb33+0x53c8c8+0x54faff+0x52d848+0x509b50+0x506ee0+0x507360+0x52aca3; gfields={0x007ab4b4:u32{=0,1}}")
