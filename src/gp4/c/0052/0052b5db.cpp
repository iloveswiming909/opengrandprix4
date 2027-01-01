#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kEditName = 2, kLoad = 3, kSave = 4, kJoystick = 5, kKeyboard = 6 };

// Number of the control set in use, in eax.
static __declspec(noinline) void LoadSetNumber(gp4::Regs* r)
{
    r->eax = GP4_GLOBAL(uint8_t, 0x007ab544);  // g_bControlSet_CurrentIndex
}

static __declspec(noinline) void RefreshItems(gp4::Regs* r)
{
    gp4::call_regs(0x0052bae5, *r);  // ControlsMenu_RefreshAdvancedItems
}

// Advanced controls menu: name, load, save, calibrate or edit the keys of the control set.
// FUNCTION: GP4 0x0052b5db
void __cdecl Controls_RunAdvancedMenu(gp4::Regs* r)
{
    r->eax = (r->eax & 0xffffff00u) | GP4_GLOBAL(uint8_t, 0x007ab0f1);  // g_bJoyCal_ControlDrivenMode
    GP4_GLOBAL(uint8_t, 0x0081d697) = static_cast<uint8_t>(r->eax);
    for (;;) {
        r->eax = 0x2d5;
        gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
        RefreshItems(r);
        r->esi = 0x0084d8ec;
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        const uint32_t result = r->eax;
        LoadSetNumber(r);
        gp4::call_regs(0x0052ba29, *r);  // ControlSet_StoreMenuEditFieldsToSet_EAX
        const uint32_t item = result < kKeyboard ? result : kKeyboard;
        // The original leaves the address of its jump table entry in eax.
        r->eax = 0x0052b620 + item * 4;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(item * 4, 0x0052b620u));
        if (item < kEditName) {
            return;
        }
        if (item == kEditName) {
            gp4::call_regs(0x0052b67f, *r);  // ControlSet_RunEditNameMenu
        } else if (item == kLoad) {
            gp4::call_regs(0x0052b6aa, *r);  // ControlSet_LoadFromFileDialog
            LoadSetNumber(r);
            gp4::call_regs(0x0052b96d, *r);  // ControlSet_CopyToMenuEditFields_EAX
            gp4::call_regs(0x0052e131, *r);  // ControlSet_BuildKeyNameStrings_EAX
            RefreshItems(r);
        } else if (item == kSave) {
            gp4::call_regs(0x0052b76e, *r);  // ControlSet_SaveToFileDialog
        } else if (item == kJoystick) {
            gp4::call_regs(0x0052b7d4, *r);  // Controls_MenuCalibrateJoystick
        } else {
            gp4::call_regs(0x0052d860, *r);  // Menu_RunKeyboardSetup
        }
    }
}
GP4_IMPL(0x0052b5db, Controls_RunAdvancedMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+presets_007ab5b4+captions_0052e131; model=0x52bae5+0x53c8af+0x52b67f+0x52b6aa+0x52b76e+0x52b7d4+0x52d860; gfields={0x007ab5b4*208/2:u16{0,0x1e,0x2130,0x41,0x1c}, 0x007ab544:u8[0..7], 0x007ab0f1:u8}")
