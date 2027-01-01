#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kText = 0x00823100;  // g_szMenuDraw_NumberTextBuf
enum { kHighlight = 0x1f1f, kWhite = 0x7fff, kResolutions = 4, kFirstResolutionText = 0x5c1, kFirstDeviceText = 0xbd0 };

static __declspec(noinline) void SetColour(gp4::Regs* r, uint32_t colour)
{
    r->eax = colour;
    gp4::call_regs(0x0054cc96, *r);  // MenuText_SetColour15_EAX
}

static __declspec(noinline) void SetTextMode(gp4::Regs* r, uint32_t mode)
{
    r->eax = mode;
    gp4::call_regs(0x0054cb71, *r);  // MenuText_RemovedModeStub_EAX
}

static __declspec(noinline) void AppendText(gp4::Regs* r, uint32_t text)
{
    r->esi = text;
    gp4::call_regs(0x0054d798, *r);  // Text_AppendTextById_ESI_EDI
}

// g_anGfx_ChosenModeByDevRecord_3: with 3D hardware the devices follow the software entry.
static __declspec(noinline) uint32_t ChosenMode()
{
    if (GP4_GLOBAL(uint8_t, 0x007ad869) != 0)  // g_bGfx_D3DModeFlag_AlwaysFF
        return GP4_ARRAY(uint32_t, 0x007ad874)[GP4_GLOBAL(uint32_t, 0x007ad86c)];  // g_nGfx_SelectedD3DDeviceIndex
    return GP4_GLOBAL(uint32_t, 0x007ad870);
}

// Draws the screen mode and the device into the menu item esi.
// FUNCTION: GP4 0x0053c2f2
void __cdecl MenuDraw_ScreenModeText(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    SetTextMode(&regs, 0);
    SetColour(&regs, kHighlight);
    regs.edi = kText;
    const uint32_t resolution = GP4_GLOBAL(uint8_t, 0x008270dc + ChosenMode());
    regs.eax = resolution;
    if (resolution <= kResolutions) {
        regs.eax = resolution * 2 + kFirstResolutionText;
        AppendText(&regs, regs.eax);
        GP4_GLOBAL(uint8_t, regs.edi) = ' ';
        regs.edi += 1;
    }
    AppendText(&regs, GP4_GLOBAL(uint32_t, 0x00827056) + kFirstDeviceText);  // g_nGfxMenu_DeviceRecordChoice
    regs.esi = r->esi;
    gp4::call_regs(0x0053c16a, regs);  // MenuDraw_PrintNumberTextBufLeftClipped
    SetTextMode(&regs, 1);
    SetColour(&regs, kWhite);
    r->eflags = regs.eflags;
}
GP4_IMPL(0x0053c2f2, MenuDraw_ScreenModeText, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54cc96+0x54d798+0x53c16a; gfields={0x007ad869:u8{=0,0xff}, 0x007ad86c:u32{=0,1}, 0x007ad870:u32{=0,1,2,3}, 0x007ad874:u32{=0,2,4}, 0x007ad878:u32{=1,3,5}, 0x008270dc*6/1:u8{=0,1,2,3,4,5,9}, 0x00827056:u32{=0,1,2}}")
