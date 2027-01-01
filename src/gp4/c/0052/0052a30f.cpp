#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_bNetLink_IsConnected GP4_GLOBAL(uint8_t, 0x007aafd3)
#define g_bNetLink_Cmd0FReceived GP4_GLOBAL(uint8_t, 0x007aafdf)
#define g_bNetLink_LocalDialogActive GP4_GLOBAL(uint8_t, 0x007aafe0)

static const uint8_t kLinked = 0xff;
static const uint32_t kPleaseWaitWindowDef = 0x0081d2a4;  // "the other player is in the ... menus"
static const uint32_t kWindowTypeMessage = 1;

static bool LinkConnected(gp4::Regs* r)
{
    const uint8_t link = g_bNetLink_IsConnected;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(link, kLinked));
    return link == kLinked;
}

// Runs the weather and last minute changes menus. With a link the other player's machine is told that a dialog is open
// here, and a window asks the player to wait until both have finished (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0052a30f
void __cdecl WeatherChanges_RunWithLinkWait(gp4::Regs* r)
{
    const bool linked = LinkConnected(r);
    if (linked) {
        g_bNetLink_Cmd0FReceived = 0;
        g_bNetLink_LocalDialogActive = 0xff;
        gp4::call_regs(0x0054b0ea, *r);  // NetLink_SendLocalDialogState_Cmd12
    }
    gp4::call_regs(0x0052a36d, *r);  // WeatherChanges_RunMenus_RetEAX
    if (!linked || !LinkConnected(r)) {
        return;
    }

    gp4::call_regs(0x0052863f, *r);  // NetLink_SignalDoneCmd0F
    r->esi = kPleaseWaitWindowDef;
    r->eax = (r->eax & 0xffffff00u) | kWindowTypeMessage;
    gp4::call_regs(0x0054faff, *r);  // WinStack_Push_ESIdef_ALtype
    gp4::call_regs(0x0052865a, *r);  // NetLink_WaitForOtherPcDoneCmd0F
    g_bNetLink_LocalDialogActive = 0;
    gp4::call_regs(0x0054b0ea, *r);  // NetLink_SendLocalDialogState_Cmd12
    gp4::call_regs(0x0054b0ab, *r);  // NetLink_WaitUntilLocalDialogStatesMatch
    gp4::call_regs(0x0054fb87, *r);  // WinStack_Pop
}
GP4_IMPL(0x0052a30f, WeatherChanges_RunWithLinkWait, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); model=0x52a36d+0x54b0ea+0x52863f+0x52865a+0x54b0ab+0x54faff+0x54fb87; gfields={0x007aafd3:u8{=0,1,0xff,0xff,0xff}, 0x007aafdf:u8, 0x007aafe0:u8}")
