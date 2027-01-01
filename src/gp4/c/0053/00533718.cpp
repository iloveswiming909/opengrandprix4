#include <gp4/gp4.h>
#include <gp4/flags.h>

// Menu command 76: the weather and last-minute changes. The registers pass through.
// FUNCTION: GP4 0x00533718
void __cdecl Menu_Op76_RunWeatherAndLastMinuteChanges(gp4::Regs* r)
{
    gp4::call_regs(0x0052a30f, *r);  // WeatherChanges_RunWithLinkWait
}
GP4_IMPL(0x00533718, Menu_Op76_RunWeatherAndLastMinuteChanges, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x52a30f")
