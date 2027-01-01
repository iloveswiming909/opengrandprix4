#include <gp4/gp4.h>
#include <gp4/flags.h>

// Prints the performance graph of the telemetry screen on one page.
// FUNCTION: GP4 0x00543c1f
void __cdecl PerfPrint_PrintGraphPage(gp4::Regs* r)
{
    const uint32_t orientation[1] = {2};
    gp4::call_regs_stdcall(0x00544911, *r, orientation);  // PrintJob_Begin_StackOrientation_CF
    if (r->eflags & gp4::flags::CF) return;
    gp4::call_regs(0x00543c42, *r);  // PerfPrint_CalcGraphRectOnPage
    gp4::call_regs(0x00543ca5, *r);  // PerfPrint_DrawTitleLegendAndLapInfo
    gp4::call_regs(0x005442e1, *r);  // PerfPrint_DrawGraphFrameAndTraces
    r->ecx = 0x30;
    gp4::call_regs(0x00544993, *r);  // PrintJob_End_ECXlines
}
GP4_IMPL(0x00543c1f, PerfPrint_PrintGraphPage, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x544911+0x543c42+0x543ca5+0x5442e1+0x544993; gfields={0x007ab53c:u8{=0,1}}")
