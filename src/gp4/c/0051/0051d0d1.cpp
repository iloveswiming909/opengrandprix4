#include <gp4/gp4.h>
#include <gp4/flags.h>

// Loads the rain map of the weather pattern; CF set when that fails. The registers pass through.
// FUNCTION: GP4 0x0051d0d1
void __cdecl TexLoad_LoadWeatherPatternRainMap_Thunk(gp4::Regs* r)
{
    gp4::call_regs(0x0051d036, *r);  // TexLoad_LoadWeatherPatternRainMap_CF
}
GP4_IMPL(0x0051d0d1, TexLoad_LoadWeatherPatternRainMap_Thunk, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x51d036")
