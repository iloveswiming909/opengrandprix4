#include <gp4/gp4.h>
#include <gp4/flags.h>

// Menu command 55: the car setup menu, opened from a menu and not from the cockpit.
// FUNCTION: GP4 0x00532fc9
void __cdecl Menu_Op55_RunCarSetupMenu_FromMenuFlag(gp4::Regs* r)
{
    GP4_GLOBAL(uint8_t, 0x0081d1e9) = 0xff;  // g_bCarSetup_OpenedFromMenuFlag
    gp4::call_regs(0x00528b34, *r);  // CarSetup_RunMenuForDriver
    GP4_GLOBAL(uint8_t, 0x0081d1e9) = 0x0;  // g_bCarSetup_OpenedFromMenuFlag
}
GP4_IMPL(0x00532fc9, Menu_Op55_RunCarSetupMenu_FromMenuFlag, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x528b34")
