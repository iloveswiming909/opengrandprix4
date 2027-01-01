#include <gp4/gp4.h>
#include <gp4/flags.h>

// Gauge of the plank with the scale on the left.
// FUNCTION: GP4 0x0053bd05
void __cdecl MenuDraw_PlankGauge_ScaleLeft(gp4::Regs* r)
{
    r->edx = (r->edx & 0xffffff00u) | 0xffu;
    gp4::call_regs(0x0053bd15, *r);  // MenuDraw_PlankGauge_DLside
}
GP4_IMPL(0x0053bd05, MenuDraw_PlankGauge_ScaleLeft, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:ptr[0x40]:bytes, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x539944+0x53bdcd")
