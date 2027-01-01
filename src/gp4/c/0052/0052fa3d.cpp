#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kModeAtEntry = 0x008270d3;  // g_nGfxMenu_ResolutionModeAtEntry

static __declspec(noinline) void RunLocal(gp4::Regs* r)
{
    gp4::call_regs(0x0052faa1, *r);  // GfxMenu_RunLocalLoop
}

static __declspec(noinline) void RunLinked(gp4::Regs* r)
{
    gp4::call_regs(0x0052fbca, *r);  // GfxMenu_RunLinked
}

// Graphics menu: notes the resolution mode and the render device, runs the menu (with the partner when linked), then
// applies the settings. A new resolution mode that has no calibration yet leads to a prompt.
// FUNCTION: GP4 0x0052fa3d
void __cdecl GfxMenu_RunGraphicsMenuAndApply(gp4::Regs* r)
{
    gp4::call_regs(0x00530774, *r);  // Gfx_GetCurrentResolutionMode_RetEAX
    GP4_GLOBAL(uint32_t, kModeAtEntry) = r->eax;
    if (GP4_GLOBAL(uint8_t, 0x007ad869) != 0) {  // g_bGfx_D3DModeFlag_AlwaysFF
        r->eax = (GP4_GLOBAL(uint32_t, 0x007ad86c) & 1u) + 1u;  // g_nGfx_SelectedD3DDeviceIndex
    } else {
        r->eax = 0;
    }
    GP4_GLOBAL(uint32_t, 0x00827056) = r->eax;  // g_nGfxMenu_DeviceRecordChoice

    if (GP4_GLOBAL(uint8_t, 0x007aafd3) == 0) {  // g_bNetLink_IsConnected
        RunLocal(r);
    } else {
        RunLinked(r);
    }

    gp4::call_regs(0x00530774, *r);  // Gfx_GetCurrentResolutionMode_RetEAX
    gp4::call_regs(0x0053162a, *r);  // GfxDetail_RebuildAutoProfileAndApply
    gp4::call_regs(0x00538a96, *r);  // MemBlocks_CalcSizesForCurrentSettings
    gp4::call_regs(0x00530012, *r);  // Cfg_UpdateTimeStepFromFrameRate
    gp4::call_regs(0x00530774, *r);  // Gfx_GetCurrentResolutionMode_RetEAX
    const uint32_t modeAtEntry = GP4_GLOBAL(uint32_t, kModeAtEntry);
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(r->eax, modeAtEntry));
    if (r->eax != modeAtEntry) {
        gp4::call_regs(0x0053135a, *r);  // GfxCalib_PromptIfCurrentModeUncalibrated
    }
}
GP4_IMPL(0x0052fa3d, GfxMenu_RunGraphicsMenuAndApply, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+cb_00531648; model=0x52faa1+0x52fbca+0x53162a+0x53135a; gfields={0x007ad87c:u32{=0,1,2,3}, 0x007ad869:u8{=0,0xff}, 0x007ad86c:u32{=0,1,2}, 0x007aafd3:u8{=0,0xff}, 0x007ad810:u32{=0x10000,0x190000,0x1e0000}}")
