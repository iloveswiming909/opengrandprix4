#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kAcceptA = 0, kAcceptB = 1, kAdvanced = 2, kCalibrate = 3, kKeyboard = 4, kAllAxes = 0xfff };
static const uint32_t kCurrentSet = 0x007ab544;      // g_bControlSet_CurrentIndex
static const uint32_t kCalibratedAxes = 0x007ab0ec;  // g_dwJoyCal_CalibratedAxisMask
static const uint32_t kCalibratedMode = 0x007ab0f1;  // g_bJoyCal_ControlDrivenMode

// Shows a control set (eax) in the menu.
static __declspec(noinline) void CopyToMenu(gp4::Regs* r)
{
    gp4::call_regs(0x0052b96d, *r);  // ControlSet_CopyToMenuEditFields_EAX
}

static __declspec(noinline) void BuildKeyNames(gp4::Regs* r)
{
    gp4::call_regs(0x0052e131, *r);  // ControlSet_BuildKeyNameStrings_EAX
}

static __declspec(noinline) void CopyToActive(gp4::Regs* r)
{
    gp4::call_regs(0x0052b942, *r);  // ControlSet_CopyToActive_EAX
}

// Axes that the control set needs (edx) and that are not calibrated; the result is left in eax.
static uint32_t MissingAxes(gp4::Regs* r)
{
    r->eax = (GP4_GLOBAL(uint32_t, kCalibratedAxes) ^ r->edx) & r->edx & kAllAxes;
    return r->eax;
}

// Takes the chosen control set over and calibrates the joystick for it. Returns false to go back to the menu: the
// calibration was not finished and the player does not want the first control set instead.
static bool AcceptControlSet(gp4::Regs* r)
{
    r->eax = GP4_GLOBAL(uint8_t, kCurrentSet);
    CopyToMenu(r);
    BuildKeyNames(r);
    CopyToActive(r);
    gp4::call_regs(0x0052be64, *r);  // ControlSet_GetRequiredAxisMask_EDX
    const uint8_t mode = GP4_GLOBAL(uint8_t, 0x0081d697);
    if (mode != GP4_GLOBAL(uint8_t, kCalibratedMode)) {
        GP4_GLOBAL(uint32_t, kCalibratedAxes) = 0;
        GP4_GLOBAL(uint8_t, kCalibratedMode) = mode;
    }
    if (MissingAxes(r) != 0) {
        gp4::call_regs(0x0052b81a, *r);  // JoyCal_RunCalibrationForAxisMask_EDX
    }
    if (MissingAxes(r) == 0) {
        return true;
    }
    r->esi = 0x0081da0b;
    gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
    if ((r->eax & 0xffu) != 1) {
        return false;
    }
    r->eax = 0;
    GP4_GLOBAL(uint8_t, kCurrentSet) = 0;
    CopyToActive(r);
    CopyToMenu(r);
    BuildKeyNames(r);
    return true;
}

static void RunControlsMenu(gp4::Regs* r)
{
    r->eax = GP4_GLOBAL(uint8_t, kCurrentSet);
    CopyToMenu(r);
    BuildKeyNames(r);
    gp4::call_regs(0x0052bae5, *r);  // ControlsMenu_RefreshAdvancedItems
    bool isBackFromQuestion = false;
    for (;;) {
        if (!isBackFromQuestion) {
            r->eax = 0x2d6;
            gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
        }
        gp4::call_regs(0x0052c55a, *r);  // ControlsMenu_LockEmptyUserSetItems
        r->esi = 0x0084300a;
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        const uint32_t item = r->eax;
        isBackFromQuestion = false;
        if (item <= kAcceptB) {
            if (AcceptControlSet(r)) {
                return;
            }
            isBackFromQuestion = true;
        } else if (item == kAdvanced) {
            gp4::call_regs(0x0052b5db, *r);  // Controls_RunAdvancedMenu
        } else if (item == kCalibrate) {
            gp4::call_regs(0x0052b7d4, *r);  // Controls_MenuCalibrateJoystick
        } else {
            gp4::call_regs(0x0052d860, *r);  // Menu_RunKeyboardSetup
        }
    }
}

// The menu of the controls. On a linked machine without control it waits instead; both machines then exchange their sets.
// FUNCTION: GP4 0x0052b4c3
void __cdecl Controls_RunControlsMenu(gp4::Regs* r)
{
    GP4_GLOBAL(uint8_t, 0x0081d696) = 0xff;  // g_bControls_StartupPromptDone
    gp4::call_regs(0x0054acd3, *r);          // NetLink_EnterBusySection_CF
    if (r->eflags & gp4::flags::CF) {
        RunControlsMenu(r);
        gp4::call_regs(0x0054ad3c, *r);  // NetLink_LeaveBusySection
    }
    gp4::call_regs(0x0052b8b8, *r);  // ControlSet_NetExchangeActive_A
}
GP4_IMPL(0x0052b4c3, Controls_RunControlsMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+presets_007ab5b4+captions_0052e131+menu_0084300a+flags_0052c55a; model=0x54acd3+0x52e131+0x52bae5+0x53c8af+0x52b7d4+0x52d860+0x52b5db+0x52b81a+0x53c8c8+0x54ad3c+0x52b8b8; gfields={0x007ab544:u8{=0,1,2,3,4,5,6,7}, 0x0081d697:u8{=0,0xff}, 0x007ab0f1:u8{=0,0xff}, 0x007ab0ec:u32{=0,0xfff,0xfff,1}}")
