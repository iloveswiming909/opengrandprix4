#include <gp4/gp4.h>
#include <gp4/flags.h>

// Menu command 23: loads the calibration game into the save buffer. Returns eax = 1 when that failed.
// FUNCTION: GP4 0x005325a8
void __cdecl FUN_005325a8(gp4::Regs* r)
{
    gp4::call_regs(0x005357d8, *r);  // GCalib_LoadGcalibXxxToSaveBuf_CF
    const uint32_t failed = r->eflags & gp4::flags::CF;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(failed));
    r->eax = failed;
}
GP4_IMPL(0x005325a8, FUN_005325a8, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x5357d8")
