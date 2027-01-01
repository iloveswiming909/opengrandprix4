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

static const uint32_t kTextBuffer = 0x00823300;  // g_abTextScratchB

static __declspec(noinline) void AppendText(gp4::Regs* r, uint32_t text)
{
    r->esi = text;
    gp4::call_regs(0x0054d798, *r);  // Text_AppendTextById_ESI_EDI
}

static __declspec(noinline) void WaitTicks(gp4::Regs* r, uint32_t ticks)
{
    r->eax = ticks;
    gp4::call_regs(0x0052cb10, *r);  // MenuWait_AXticks_PumpAndUpdate
}

static void OpenWaitingPopup(gp4::Regs* r)
{
    if (GP4_GLOBAL(uint32_t, kConnectionType) != 1) {
        OpenPopup(r, 0x00828e98);
        return;
    }
    r->edi = kTextBuffer;
    AppendText(r, 0x937);
    r->esi = 0x007ab4cc;  // g_szNet_ConnectAddress
    gp4::call_regs(0x0054d7c0, *r);  // Text_AppendStringWithCtrlCodes_ESI_EDI
    AppendText(r, 0x938);
    OpenPopup(r, 0x00828ea4);
}

enum Result { kJoined, kFailed, kStopped };

// Looks for the session of the partner until it is found.
static Result Connect(gp4::Regs* r)
{
    for (;;) {
        gp4::call_regs(0x00507650, *r);  // DPlay_EnumAndPickSession_RetEAX
        if (r->eax == 0) {
            gp4::call_regs(0x00506f70, *r);  // DPlay_OpenJoinSessionAndPlayer
            if (r->eax != 0) return kJoined;
            continue;
        }
        if (GP4_GLOBAL(uint32_t, kConnectionType) == 1 && (r->eax == 2 || r->eax == 3)) return kFailed;
        GP4_GLOBAL(uint16_t, 0x007a9476) = 9;  // g_wTimer_Countdown4Ticks
        while (GP4_GLOBAL(uint16_t, 0x007a9476) != 0) {
            if (EscapePressed(r)) return kStopped;
            gp4::call_regs(0x00509b50, *r);  // Win_WaitWhileInactive_PumpMessages
        }
    }
}

// Connects to the partner that waits for a call. Returns CF set when that failed or the player stopped it.
// FUNCTION: GP4 0x00535538
void __cdecl LinkMenu_JoinFindAndEnterSession_CF(gp4::Regs* r)
{
    OpenWaitingPopup(r);
    const Result result = Connect(r);
    if (result == kJoined) {
        gp4::call_regs(0x0052aca3, *r);  // Clock_StoreLinkStartTime
        GP4_GLOBAL(uint8_t, 0x00833210) = 0;  // g_bNetLink_Flag833210_NoReader
        WaitTicks(r, 4);
        r->eax = (r->eax & 0xffffff00u) | 1;
        gp4::call_regs(0x0054ac8b, *r);  // NetLink_SendCommand_AL
        WaitTicks(r, 1);
        gp4::call_regs(0x0054ab3b, *r);  // NetLink_ResendCurrentPacket3x
        gp4::call_regs(0x0054ba6b, *r);  // NetLink_AdvanceSeqNo
        GP4_GLOBAL(uint8_t, 0x007aafd9) = 0;  // g_bNetLink_HoldsTurnToken
        gp4::call_regs(0x0054fb87, *r);  // WinStack_Pop
        GP4_GLOBAL(uint8_t, 0x00833210) = 0;
        ShowMessage(r, 0x00828ee4);
        r->eflags &= ~gp4::flags::CF;
        return;
    }
    Abandon(r);
    if (result == kFailed) {
        r->edi = kTextBuffer;
        AppendText(r, 0x939);
        AppendText(r, 0x30f);
        ShowMessage(r, 0x00828f0c);
    } else {
        ShowMessage(r, 0x00828ef8);
    }
    gp4::call_regs(0x005ae990, *r);
    r->eflags |= gp4::flags::CF;
}
GP4_IMPL(0x00535538, LinkMenu_JoinFindAndEnterSession_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54fb87+0x54eb70+0x5072f0+0x54eb33+0x53c8c8+0x54faff+0x52d848+0x509b50+0x507650+0x506f70+0x52aca3+0x52cb10+0x54ac8b+0x54ab3b+0x54d798+0x54d7c0; gfields={0x007ab4b4:u32{=0,1,1}}")
