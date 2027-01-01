#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kModeHighlight = 1, kModeChoose = 2, kModeCancel = 5, kModeClose = 6 };
enum { kItemFlags = 0x1f, kItemValue = 0x26, kItemSelected = 0x80 };
enum { kSetSize = 0x34, kTypeCustom = 4, kSetCaption = 0x21 };
static const uint32_t kControlSets = 0x007ab5b4;  // g_abControlSets_0x34each
static const uint32_t kPresetChoice = 0x0081d633;

static void SetFlags(gp4::Regs* r, uint32_t flags)
{
    r->eflags = gp4::flags::merge(r->eflags, flags);
}

// The set is a custom one: asks for a preset to start from. Returns the preset in eax, or 0 after going back to set 0.
static void ChoosePreset(gp4::Regs* r)
{
    const uint32_t controlSet = r->edi;
    GP4_GLOBAL(uint8_t, kPresetChoice) = kTypeCustom;
    r->esi = 0x0084e86d;
    r->eax = 1;
    gp4::call_regs(0x0053e4db, *r);  // Menu_SetItemsLockedByMask32_ESI_EAX
    gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
    if (r->eax != 0) {
        r->eax = 0;
        GP4_GLOBAL(uint8_t, 0x007ab544) = 0;  // g_bControlSet_CurrentIndex
        return;
    }
    r->eax = GP4_GLOBAL(uint8_t, kPresetChoice);
    r->esi = r->eax + 0x74d;  // name of the preset
    r->edi = controlSet + kSetCaption;
    gp4::call_regs(0x0054d798, *r);  // Text_AppendTextById_ESI_EDI
    gp4::call_regs(0x00527f81, *r);  // MenuScreen_DrawBackground
    gp4::call_regs(0x0053cd0f, *r);  // Menu_DrawWholeMenu
    gp4::call_regs(0x00549d12, *r);  // MenuScreen_PumpMsg404AndInvalidateCursorBg
    r->eax = GP4_GLOBAL(uint8_t, kPresetChoice);
}

// Shows the newly chosen control set in the menu; the registers are kept (pushal/popal).
static __declspec(noinline) void ShowControlSet(gp4::Regs* r)
{
    gp4::Regs saved = *r;
    saved.edi = kControlSets + saved.eax * kSetSize;
    if (GP4_GLOBAL(uint8_t, saved.edi) == kTypeCustom) {
        ChoosePreset(&saved);
    }
    gp4::call_regs(0x0052b96d, saved);  // ControlSet_CopyToMenuEditFields_EAX
    gp4::call_regs(0x0052e131, saved);  // ControlSet_BuildKeyNameStrings_EAX
    gp4::call_regs(0x0052bae5, saved);  // ControlsMenu_RefreshAdvancedItems
    r->eflags = saved.eflags;
}

// Handler of the items that choose the control set (edx = what the menu asks for). Returns edx = 0.
// FUNCTION: GP4 0x0052c43d
void __cdecl FUN_0052c43d(gp4::Regs* r)
{
    const uint32_t mode = r->edx;
    r->edx = 0;
    SetFlags(r, gp4::flags::sub32(mode, mode == kModeCancel ? 5u : 6u));
    if (mode == kModeCancel || mode == kModeClose) {
        GP4_GLOBAL(uint32_t, 0x0082fd88) = 0;  // g_nMenuMouse_CapturedItemNo
        return;
    }
    if (mode != kModeHighlight && mode != kModeChoose) {
        return;
    }
    const uint32_t item = r->esi;
    if (mode == kModeChoose) {
        r->edx = mode;
        gp4::call_regs(0x00539944, *r);  // MenuItem_GetVarUnsigned_EBX_RetEAX
        SetFlags(r, gp4::flags::sub32(r->eax, GP4_GLOBAL(uint32_t, item + kItemValue)));
        if (r->eax == GP4_GLOBAL(uint32_t, item + kItemValue)) {
            r->edx = 0;
            return;
        }
        gp4::call_regs(0x0052ba29, *r);  // ControlSet_StoreMenuEditFieldsToSet_EAX
        r->eax = GP4_GLOBAL(uint32_t, item + kItemValue);
        gp4::call_regs(0x00539a13, *r);  // MenuItem_SetVar_EBX_EAX
        ShowControlSet(r);
    }
    GP4_GLOBAL(uint8_t, item + kItemFlags) &= 0x7f;
    r->eax = GP4_GLOBAL(uint32_t, item + kItemValue);
    gp4::call_regs(0x005398c4, *r);  // MenuItem_CompareEAXWithVar_EBX_ZF
    if (r->eflags & gp4::flags::ZF) {
        const uint32_t itemFlags = GP4_GLOBAL(uint8_t, item + kItemFlags) | kItemSelected;
        GP4_GLOBAL(uint8_t, item + kItemFlags) = static_cast<uint8_t>(itemFlags);
        SetFlags(r, gp4::flags::logic8(itemFlags));
    }
    r->edx = 0;
}
GP4_IMPL(0x0052c43d, FUN_0052c43d, "regs(eax:u32, ebx:ptr[8]:{0:u32{=0,1,2,3}, 4:u32}, ecx:u32, edx:u32{=2,2,2,2,2,1,1,5,6,0,3}, esi:ptr[0x40]:{0x1f:u8, 0x26:u32{=0,1,2,3}}, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+presets_007ab5b4+captions_0052e131; model=0x53c8af+0x527f81+0x53cd0f+0x549d12+0x52bae5; gfields={0x007ab5b4*208/2:u16{0,0x1e,0x2130,0x41,0x1c}, 0x007ab5b4*0x34/8:u8{=4,4,0,1,2}}")
