#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kGameMode = 0x007ad898;      // g_nGameMode
static const uint32_t kBackupExists = 0x00827faf;  // g_bQuicklaps_OptionsBackupExists
static const uint32_t kConnected = 0x007aafd3;     // g_bNetLink_IsConnected
enum { kModeQuickLaps = 5, kItemExit = 9 };

static void ShowMenuBackground(gp4::Regs* r, uint32_t picture)
{
    r->eax = picture;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
}

// Leaving the game from quick laps mode: offers to put the options back that were saved on entering it.
static void OfferOptionsRestore(gp4::Regs* r)
{
    if (GP4_GLOBAL(uint32_t, kGameMode) != kModeQuickLaps || GP4_GLOBAL(uint8_t, kBackupExists) != 0xff) {
        return;
    }
    r->esi = 0x00827e15;             // g_abQuicklaps_RestoreOptionsMsgBoxDef
    gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
    if ((r->eax & 0xffu) != 0) {
        GP4_GLOBAL(uint8_t, kBackupExists) = 0;
    } else {
        gp4::call_regs(0x00532c9d, *r);  // Quicklaps_RestoreOptionsFromTmpFile
        GP4_GLOBAL(uint32_t, kGameMode) = 1;
        GP4_GLOBAL(uint8_t, 0x007c2e75) = 0;  // quickLapsMode
    }
}

// Main menu. Returns the chosen item in eax. The exit item asks first, ends the link and saves the options; a joined
// machine only leaves the link and stays in the menu.
// FUNCTION: GP4 0x00532170
void __cdecl Menu_Op07_RunMainMenu(gp4::Regs* r)
{
    for (;;) {
        gp4::call_regs(0x0052f732, *r);  // GState_OfferRestoreOptionsAfterLinkLost
        gp4::call_regs(0x0053f72f, *r);  // Net_ClearEndedSessionState
        ShowMenuBackground(r, 0x2eb);
        r->eax = GP4_GLOBAL(uint32_t, kGameMode) == kModeQuickLaps ? 0x48 : 0;
        r->esi = 0x00841ec0;             // g_abMainMenu_Def
        gp4::call_regs(0x0053e4db, *r);  // Menu_SetItemsLockedByMask32_ESI_EAX
        r->esi = 0x00841ec0;
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        const uint32_t item = r->eax;
        gp4::call_regs(0x0052f732, *r);  // GState_OfferRestoreOptionsAfterLinkLost
        gp4::call_regs(0x0053257c, *r);  // NetLink_CopyConnectedToLinkedGameFlag
        r->eax = item;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(item, static_cast<uint32_t>(kItemExit)));
        if (item != kItemExit) {
            return;
        }
        OfferOptionsRestore(r);
        ShowMenuBackground(r, 0x300);
        r->esi = 0x00842564;             // g_abExitConfirmMenu_Def
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        if (r->eax != 0) {
            continue;
        }
        if (GP4_GLOBAL(uint8_t, kConnected) == 0xff) {
            if (GP4_GLOBAL(uint8_t, 0x007aafdb) == 1) {  // g_bNetLink_LocalMachineRole_0Host_1Join
                gp4::call_regs(0x0054a25d, *r);          // NetLink_DisconnectAndShowMessage_PlusEmptyHook
                continue;
            }
            gp4::call_regs(0x0054aec8, *r);  // NetLink_DisconnectAndShowMessage
        } else if (GP4_GLOBAL(uint8_t, 0x008339ac) == 0xff) {  // g_bSysCfg_SaveStateOnExit
            gp4::call_regs(0x0052f647, *r);                    // GState_SaveF1gstateSav_WithBak
        }
        gp4::call_regs(0x0054c388, *r);  // SysCfg_SaveF1systemTxtIfSaveStateChanged
        r->eax = kItemExit;
        return;
    }
}
GP4_IMPL(0x00532170, Menu_Op07_RunMainMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x52f732+0x53c8af+0x53c8c8+0x532c9d+0x54a25d+0x54aec8+0x52f647+0x54c388; gfields={0x007aafd3:u8{=0,0xff}, 0x007aafdb:u8{=0,1}, 0x008339ac:u8{=0,0xff}, 0x00827faf:u8{=0,0xff,0xff}, 0x007ad898:u32{=0,1,5,5}}")
