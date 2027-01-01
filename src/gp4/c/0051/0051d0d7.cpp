#include <gp4/gp4.h>
#include <gp4/flags.h>

// Loads the rain map and starts the session's weather. With the D3D mode flag set, the result is stored: 0 = loaded,
// 1 = failed. Keeps every register.
// FUNCTION: GP4 0x0051d0d7
void __cdecl TexLoad_LoadRainMapAndSetFailFlag(gp4::Regs* r)
{
    gp4::Regs saved = *r;
    gp4::call_regs(0x0051d036, saved);  // TexLoad_LoadWeatherPatternRainMap_CF
    const bool failed = (saved.eflags & gp4::flags::CF) != 0;
    if (!failed) {
        gp4::call_regs(0x0040bd57, saved);  // Weather_InitForSession_SaveRegs
    }
    const uint8_t d3dFlag = GP4_GLOBAL(uint8_t, 0x007ad869);  // g_bGfx_D3DModeFlag_AlwaysFF
    r->eflags = gp4::flags::merge(saved.eflags, gp4::flags::sub8(d3dFlag, 0u));
    if (d3dFlag != 0) {
        GP4_GLOBAL(uint8_t, 0x007c3c50) = failed ? 1 : 0;  // g_bRainMap_LoadFailed
    }
}
GP4_IMPL(0x0051d0d7, TexLoad_LoadRainMapAndSetFailFlag, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+state_0066d8c0+map_0040c43b+ring_0040c0ae+state_0040bec7+state_0040bce6; model=0x51d036; gfields={0x007ad869:u8{=0,0xff}}")
