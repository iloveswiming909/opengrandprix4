#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kMenu = 0x0082fd34;      // g_dwMenu_CurrentMenuDefPtr
static const uint32_t kMode = 0x0082fd61;      // g_bMenu_EnterLeaveMode
static const uint32_t kEntry = 0x0082fd62;     // g_dwMenu_WindowStackEntryPtr
static const uint32_t kSnapshot = 0x0082fd38;  // g_dwMenuPrsrv_CurSnapshotPtr
static const uint32_t kFocus = 0x0082fd45;     // g_bMenu_FocusedItemNo
enum { kClose = 0, kCover = 1, kItemsOnly = 2, kNoItem = 0xff, kSnapshotBytes = 0x12, kEntrySnapshot = 8, kLastFocus = 0xd };

// Keeps the state of the menu in the entry of the window stack.
static void SaveState(gp4::Regs* r)
{
    gp4::call_regs(0x0053ee11, *r);  // MenuMouse_GetCursorVisible_RetAL
    GP4_GLOBAL(uint8_t, 0x0082fd48) = static_cast<uint8_t>(r->eax);
    const uint32_t to = GP4_GLOBAL(uint32_t, kEntry) + kEntrySnapshot;
    for (uint32_t i = 0; i < kSnapshotBytes; ++i)
        GP4_GLOBAL(uint8_t, to + i) = GP4_GLOBAL(uint8_t, kSnapshot + i);
    r->ecx = 0;
    r->edi = to + kSnapshotBytes;
}

// Leaves the current menu; edi is its entry in the window stack, dl the reason.
// FUNCTION: GP4 0x0053ca14
void __cdecl Menu_Leave_EDI_DLmode(gp4::Regs* r)
{
    const uint32_t menu = GP4_GLOBAL(uint32_t, kMenu);
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(menu, 0));
    if (menu == 0) return;
    GP4_GLOBAL(uint8_t, kMode) = static_cast<uint8_t>(r->edx);
    GP4_GLOBAL(uint32_t, kEntry) = r->edi;
    gp4::call_regs(0x0054ec64, *r);  // Tooltip_FreeBackgroundBuffer
    const uint8_t mode = GP4_GLOBAL(uint8_t, kMode);
    if (mode != kClose && mode != kItemsOnly) SaveState(r);
    const uint8_t focus = GP4_GLOBAL(uint8_t, kFocus);
    r->eax = (r->eax & 0xffffff00u) | (focus == kNoItem ? 0 : focus);
    r->esi = GP4_GLOBAL(uint32_t, kMenu);
    GP4_FIELD(uint8_t, r->esi, kLastFocus) = static_cast<uint8_t>(r->eax);
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(mode, kCover));
    if (mode == kCover) {
        gp4::call_regs(0x0053ccc7, *r);  // Menu_UnfocusFocusedItem
        GP4_GLOBAL(uint8_t, kFocus) = kNoItem;
        gp4::call_regs(0x0053d4f9, *r);  // Menu_UpdateFrame_RedrawDirtyItems
    }
    GP4_GLOBAL(uint32_t, kMenu) = 0;
}
GP4_IMPL(0x0053ca14, Menu_Leave_EDI_DLmode, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32{=0,1,2,3,0x101}, esi:u32, edi:ptr[0x20]:bytes, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54ec64+0x53ccc7+0x53d4f9; gfields={0x0082fd34:u32{=0x0084f066,0x0084f066,0x0084f066,0}, 0x0082fd45:u8{=0,1,5,0xff}}")
