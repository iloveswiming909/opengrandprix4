#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kExitMenu = 0x00842564;  // g_abExitConfirmMenu_Def
enum { kJoiner = 1 };

// Asks whether to leave the game. Yes ends the link, or saves the game state when that is configured, and saves the
// configuration. Returns 0 in eax to leave the game.
// FUNCTION: GP4 0x005335fd
void __cdecl Menu_ExitConfirmAndShutdown_Unreferenced(gp4::Regs* r)
{
    r->eax = 0x2eb;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
    r->esi = kExitMenu;
    gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(r->eax));
    if (r->eax != 0) {
        return;
    }
    if (GP4_GLOBAL(uint8_t, 0x007aafd3) == 0xff) {  // g_bNetLink_IsConnected
        if (GP4_GLOBAL(uint8_t, 0x007aafdb) == kJoiner) {  // g_bNetLink_LocalMachineRole_0Host_1Join
            gp4::call_regs(0x0054a25d, *r);  // NetLink_DisconnectAndShowMessage_PlusEmptyHook
            r->eax = 1;
            return;
        }
        gp4::call_regs(0x0054aec8, *r);  // NetLink_DisconnectAndShowMessage
    } else if (GP4_GLOBAL(uint8_t, 0x008339ac) == 0xff) {  // g_bSysCfg_SaveStateOnExit
        gp4::call_regs(0x0052f647, *r);  // GState_SaveF1gstateSav_WithBak
    }
    gp4::call_regs(0x0054c388, *r);  // SysCfg_SaveF1systemTxtIfSaveStateChanged
    r->eax = 0;
}
GP4_IMPL(0x005335fd, Menu_ExitConfirmAndShutdown_Unreferenced, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x53c8af+0x54a25d+0x54aec8+0x52f647+0x54c388; gfields={0x007aafd3:u8{=0,0xff}, 0x007aafdb:u8{=0,1}, 0x008339ac:u8{=0,0xff,0xff}}")
