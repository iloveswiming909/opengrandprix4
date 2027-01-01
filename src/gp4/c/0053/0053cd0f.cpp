#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kMenu = 0x0082fd34;       // g_dwMenu_CurrentMenuDefPtr
static const uint32_t kDrawMode = 0x0082fd61;   // g_bMenu_EnterLeaveMode
static const uint32_t kRunHook = 0x0082fd60;    // g_bMenu_RunDrawHookOnce
enum { kItemsOnly = 2, kDrawHook = 0x20, kLabels = 0x28, kLabelBytes = 6, kWhite = 0x7fff };

static __declspec(noinline) void SetWhite(gp4::Regs* r)
{
    r->eax = kWhite;
    gp4::call_regs(0x0054cc96, *r);  // MenuText_SetColour15_EAX
}

// Draws the current menu: panel and title, its own drawings, animations and items. In mode 2 only the items are drawn.
// FUNCTION: GP4 0x0053cd0f
void __cdecl Menu_DrawWholeMenu(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    gp4::call_regs(0x00500080, regs);  // MenuBridge_PollGuiEvents
    if (GP4_GLOBAL(uint8_t, kDrawMode) != kItemsOnly) {
        r->esi = GP4_GLOBAL(uint32_t, kMenu);
        gp4::call_regs(0x0053cda1, *r);  // Menu_DrawTeamPanelAndTitle
    }
    if (GP4_GLOBAL(uint8_t, kRunHook) == 0xff) {
        GP4_GLOBAL(uint8_t, kRunHook) = 0;
        r->eax = GP4_GLOBAL(uint32_t, kMenu);
        gp4::call_regs(GP4_GLOBAL(uint32_t, r->eax + kDrawHook), *r);
    }
    uint32_t labels = GP4_GLOBAL(uint32_t, kMenu) + kLabels;
    while (GP4_GLOBAL(uint16_t, labels) != 0)
        labels += kLabelBytes;
    r->esi = labels + 2;
    if (GP4_GLOBAL(uint8_t, kDrawMode) != kItemsOnly) {
        gp4::call_regs(0x00549d55, *r);  // MenuScreen_SaveToBuf1B
        r->eax = 0xffffffff;
        gp4::call_regs(0x0052822a, *r);  // MenuAnim_DrawSlots_ALforceAll
    }
    r->eax = 1;
    gp4::call_regs(0x0054cb71, *r);  // MenuText_RemovedModeStub_EAX
    SetWhite(r);
    gp4::call_regs(0x0053d214, *r);  // Menu_SyncAndDrawAllItems
    SetWhite(r);
    gp4::call_regs(0x0053cdfe, *r);  // StaticLabels_DrawAll_RemovedRetStub
    GP4_GLOBAL(uint8_t, 0x0082fd78) = 0;
}
GP4_IMPL(0x0053cd0f, Menu_DrawWholeMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x500080+0x53cda1+0x53ddba+0x549d55+0x52822a+0x54cc96+0x53d214; gfields={0x0082fd34:u32{=0x0084f066}, 0x0082fd61:u8{=0,1,2}, 0x0082fd60:u8{=0,0xff}}")
