#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kGraphicsMenu = 0x00843404;  // g_abGraphicsMenu_Def
enum { kMenuAccept = 0, kMenuCancel = 1, kMenuAdvanced = 2 };
static const uint32_t kActiveFrameRate = 0x007ad810;  // g_nGfxDetail_ActiveFrameRate
static const uint32_t kSelectedItem = 0x0081e4f8;     // g_bMenu_SelectedItemIndex

static __declspec(noinline) void StoreChoices(gp4::Regs* r)
{
    gp4::call_regs(0x00501260, *r);  // copies the menu's choices to the settings
}

static __declspec(noinline) void RestoreChoices(gp4::Regs* r)
{
    gp4::call_regs(0x005012a0, *r);  // GfxMenu_CopyCfgTogglesToMenuBytes
}

// Graphics menu with a link. Only the machine that gets the turn runs the menu; the choice then goes to the partner.
// Both machines use one frame rate, which is asked for when the menu was accepted; otherwise the old one returns.
// FUNCTION: GP4 0x0052fbca
void __cdecl GfxMenu_RunLinked(gp4::Regs* r)
{
    r->eax = GP4_GLOBAL(uint32_t, kActiveFrameRate);
    gp4::call_regs(0x004126e2, *r);               // Math_Reciprocal16_Rounded
    GP4_GLOBAL(uint32_t, 0x008270cb) = r->eax;    // g_nGfxLinkMenu_SavedFrameTime_fx16
    gp4::call_regs(0x0053069d, *r);               // GfxLink_ExchangeFrameRateWithPartner_CF
    r->esi = 0x0082705a;                          // g_abGfxLink_FrameRateBothMachinesMsgBox
    gp4::call_regs(0x0053c8c8, *r);               // MsgBox_RunFromDef_ESI
    gp4::call_regs(0x0054acd3, *r);               // NetLink_EnterBusySection_CF
    bool running = (r->eflags & gp4::flags::CF) != 0;
    if (running) {
        gp4::call_regs(0x0052fe4b, *r);  // GfxMenu_SetupRenderDeviceItem
    }
    while (running) {
        r->eax = 0x2f5;
        gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
        gp4::call_regs(0x0052fe95, *r);  // GfxMenu_RefreshItems
        r->esi = kGraphicsMenu;
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        const uint32_t choice = r->eax < kMenuAdvanced ? r->eax : kMenuAdvanced;
        // The original leaves the address of its jump table entry in eax.
        r->eax = 0x0052fc24 + choice * 4;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(choice * 4, 0x0052fc24u));
        if (choice == kMenuAdvanced) {
            gp4::call_regs(0x0052fcbf, *r);  // GfxDetailMenu_RunAdvancedLoop
            continue;
        }
        if (choice == kMenuAccept) {
            StoreChoices(r);
        } else {
            RestoreChoices(r);
        }
        gp4::call_regs(0x0054ad3c, *r);  // NetLink_LeaveBusySection
        running = false;
    }

    r->ebx = kSelectedItem;
    r->ecx = 1;
    gp4::call_regs(0x0054b6ff, *r);  // NetLink_GetControllingRole_RetAL
    r->edx = (r->edx & 0xffffff00u) | 0x1au;
    gp4::call_regs(0x0054b10c, *r);  // NetLink_TransferBlock_ALdir_EBX_ECX_CF
    if (r->eflags & gp4::flags::CF) {
        return;
    }
    if (GP4_GLOBAL(uint8_t, kSelectedItem) != kMenuCancel) {
        gp4::call_regs(0x00530774, *r);  // Gfx_GetCurrentResolutionMode_RetEAX
        gp4::call_regs(0x0053069d, *r);  // GfxLink_ExchangeFrameRateWithPartner_CF
        if (r->eflags & gp4::flags::CF) {
            return;
        }
        gp4::call_regs(0x00530745, *r);  // GfxLink_TransferFrameRateToPartner
        r->esi = 0x0084c500;             // g_abGfxLinkFrameRateMenu_Def
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(r->eax));
        if (r->eax == 0) {
            return;
        }
    }
    r->eax = GP4_GLOBAL(uint32_t, 0x008270cb);
    gp4::call_regs(0x004126bc, *r);  // Math_Reciprocal16_Rounded_B
    GP4_GLOBAL(uint32_t, kActiveFrameRate) = r->eax;
}
GP4_IMPL(0x0052fbca, GfxMenu_RunLinked, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+count_007a97a4+flag_00827164+dev_0053106d+cb_00531648+bits_007ad844+menu_0052fe95; model=0x53c8af+0x53c8c8+0x52fcbf+0x53069d+0x530745+0x54acd3+0x54ad3c+0x54b10c+0x501260; gfields={0x007ad830:u8, 0x007ad832:u8{=0,1,2,3}, 0x00a662b8:u32{=0,1}, 0x007ad835*6/1:u8{=0,1}, 0x007ad87c:u32{=0,1,2,3}, 0x007ad810:u32{=0x10000,0x190000,0x1e0000,0x3c0000}, 0x007aafd3:u8{=0xff}, 0x007ab020:u8{=0}, 0x007ab1a0:u8{=0,0xff}, 0x007aafdb:u8{=0,1}}")
