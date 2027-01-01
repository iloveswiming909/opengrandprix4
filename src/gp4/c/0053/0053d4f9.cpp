#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kMenu = 0x0082fd34;       // g_dwMenu_CurrentMenuDefPtr
static const uint32_t kRedrawAll = 0x0081e4fb;  // g_bMenu_RedrawAllItems
static const uint32_t kPainted = 0x0081e4fc;    // g_bMenu_FullRedrawAfterPaint
static const uint32_t kRunHook = 0x0082fd60;    // g_bMenu_RunDrawHookOnce
enum { kDrawHook = 0x20, kItemNumber = 0xc, kItemVariable = 0xe, kItemDraw = 0x16, kItemState = 0x1f, kDirty = 0x40, kSet = 0xff };

static void DrawItem(gp4::Regs* r, uint32_t item)
{
    GP4_FIELD(uint8_t, item, kItemState) &= static_cast<uint8_t>(~kDirty);
    r->esi = item;
    r->eax = (r->eax & 0xffffff00u) | GP4_FIELD(uint8_t, item, kItemNumber);
    r->ebx = GP4_FIELD(uint32_t, item, kItemVariable);
    gp4::stdcall_<0x004fddd0, void>(item);  // MenuBridge_SyncLegacyItemEnabledToGuiControl
    gp4::call_regs(GP4_FIELD(uint32_t, item, kItemDraw), *r);
}

static void DrawItems(gp4::Regs* r)
{
    for (uint32_t item = GP4_GLOBAL(uint32_t, GP4_GLOBAL(uint32_t, kMenu)); item != 0; item = GP4_GLOBAL(uint32_t, item)) {
        if ((GP4_FIELD(uint8_t, item, kItemState) & kDirty) || GP4_GLOBAL(uint8_t, kRedrawAll) == kSet) DrawItem(r, item);
    }
    r->esi = 0;
    GP4_GLOBAL(uint8_t, kRedrawAll) = 0;
}

// Draws what has changed in the current menu. After Windows has painted the window it is only brought to the screen again.
// FUNCTION: GP4 0x0053d4f9
void __cdecl Menu_UpdateFrame_RedrawDirtyItems(gp4::Regs* r)
{
    gp4::call_regs(0x0053d23c, *r);  // Menu_AdvanceItemAnimations
    if (GP4_GLOBAL(uint8_t, kPainted) != 0) {
        GP4_GLOBAL(uint8_t, kPainted) = 0;
        gp4::call_regs(0x00549d12, *r);  // MenuScreen_PumpMsg404AndInvalidateCursorBg
        GP4_GLOBAL(uint8_t, 0x00838e90) = 0;  // g_bTooltip_BgSaved
    } else {
        gp4::call_regs(0x0054ef46, *r);  // Tooltip_RemoveBox_RestoreBackground
        if (GP4_GLOBAL(uint8_t, kRunHook) == kSet) {
            GP4_GLOBAL(uint8_t, kRunHook) = 0;
            r->eax = GP4_GLOBAL(uint32_t, kMenu);
            gp4::call_regs(GP4_GLOBAL(uint32_t, r->eax + kDrawHook), *r);
        }
        DrawItems(r);
        gp4::call_regs(0x0053d589, *r);  // Menu_FrameHook_RemovedRetStub
        gp4::call_regs(0x0054efa4, *r);  // Tooltip_DrawBoxIfShowing
        gp4::call_regs(0x00549e2c, *r);  // Win_FrameSyncMsg407AndSleep4
    }
    gp4::call_regs(0x0054a129, *r);  // Gfx2D_RemovedRetStub_54a129
}
GP4_IMPL(0x0053d4f9, Menu_UpdateFrame_RedrawDirtyItems, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x53d23c+0x549d12+0x54ef46+0x53ddba+0x4fddd0+0x54efa4+0x549e2c+0x539f53+0x53aa05+0x53a15d+0x53a27f+0x53aba9+0x52962d+0x53abb6+0x53a393+0x5297e4+0x53ae38; gfields={0x0082fd34:u32{=0x0084f066}, 0x0081e4fb:u8{=0,0,0xff}, 0x0081e4fc:u8{=0,0,0xff}, 0x0082fd60:u8{=0,0xff}}")
