#include <gp4/gp4.h>
#include <gp4/flags.h>

// Options menu: graphics (menu command 52).
// FUNCTION: GP4 0x00513bf1
void __cdecl Options_RunGraphicsMenu(gp4::Regs* r)
{
    r->eax = (r->eax & 0xffff0000u) | 0x52u;
    gp4::call_regs(0x00531f9c, *r);  // DispatchCommand_ByOpcodeTable
}
GP4_IMPL(0x00513bf1, Options_RunGraphicsMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x532ec8")
