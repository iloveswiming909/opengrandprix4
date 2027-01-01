#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kAccept = 0, kLeave = 1, kApplyLanguage = 2, kPrinter = 3 };

static __declspec(noinline) void ApplyLanguage(gp4::Regs* r)
{
    gp4::call_regs(0x0054e513, *r);  // LangMenu_ApplySelectedLanguage
}

static __declspec(noinline) void CloseMenu(gp4::Regs* r)
{
    gp4::call_regs(0x0054fb87, *r);  // WinStack_Pop
}

// Draws the menu again in the new language.
static void RedrawMenu(gp4::Regs* r)
{
    gp4::call_regs(0x0053ecaf, *r);       // MenuSetup_UpdateItemLocks
    GP4_GLOBAL(uint8_t, 0x0081e4fa) = 0;  // g_bMenu_ExitItemReleased
    GP4_GLOBAL(uint8_t, 0x0082fd45) = 1;  // g_bMenu_FocusedItemNo
    gp4::call_regs(0x00527f81, *r);       // MenuScreen_DrawBackground
    gp4::call_regs(0x0053cd0f, *r);       // Menu_DrawWholeMenu
    gp4::call_regs(0x00549d12, *r);       // MenuScreen_PumpMsg404AndInvalidateCursorBg
}

static void RunMenu(gp4::Regs* r)
{
    gp4::call_regs(0x0054e2ac, *r);  // LangMenu_InitLanguageChoice
    r->eax = 0x2f0;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
    gp4::call_regs(0x0053ecaf, *r);  // MenuSetup_UpdateItemLocks
    r->esi = 0x00844f7f;             // g_abMenuSetup_MenuDef
    r->eax &= 0xffffff00u;
    gp4::call_regs(0x0054faff, *r);  // WinStack_Push_ESIdef_ALtype
    for (;;) {
        gp4::call_regs(0x0053d350, *r);                            // Menu_RunLoop
        const uint32_t item = GP4_GLOBAL(uint8_t, 0x0081e4f8);  // g_bMenu_SelectedItemIndex
        if (item == kAccept) {
            CloseMenu(r);
            ApplyLanguage(r);
            return;
        }
        if (item == kLeave) {
            CloseMenu(r);
            return;
        }
        if (item == kApplyLanguage) {
            ApplyLanguage(r);
            RedrawMenu(r);
        } else {
            gp4::call_regs(0x00544865, *r);  // PrinterMenu_RunPrintSetup
        }
    }
}

// Set-up menu: language, joystick control of the menus and the printer.
// FUNCTION: GP4 0x0053ebe1
void __cdecl MenuSetup_RunMenu(gp4::Regs* r)
{
    gp4::call_regs(0x0054acd3, *r);  // NetLink_EnterBusySection_CF
    if (r->eflags & gp4::flags::CF) {
        RunMenu(r);
        gp4::call_regs(0x0054ad3c, *r);  // NetLink_LeaveBusySection
    }
    gp4::Regs scratch = *r;  // the registers are kept (pushal/popal)
    const uint32_t args[1] = {GP4_GLOBAL(uint8_t, 0x007ab17e) == 0 ? 1u : 0u};  // g_bJoyMenu_Disabled
    gp4::call_regs_stdcall(0x00503670, scratch, args);                          // MenuBridge_SetJoystickMenuControl
    r->eflags = scratch.eflags;
}
GP4_IMPL(0x0053ebe1, MenuSetup_RunMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54acd3+0x54e2ac+0x53ecaf+0x54faff+0x53d350+0x54e513+0x527f81+0x53cd0f+0x549d12+0x544865+0x54fb87+0x54ad3c+0x503670; gfields={0x007ab17e:u8{=0,0xff}}")
