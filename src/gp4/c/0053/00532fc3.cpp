#include <gp4/gp4.h>
#include <gp4/flags.h>

// Menu command 9: the car setup menu. The registers pass through.
// FUNCTION: GP4 0x00532fc3
void __cdecl Menu_Op09_RunCarSetupMenu(gp4::Regs* r)
{
    gp4::call_regs(0x00528b34, *r);  // CarSetup_RunMenuForDriver
}
GP4_IMPL(0x00532fc3, Menu_Op09_RunCarSetupMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x528b34")
