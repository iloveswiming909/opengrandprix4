#include <gp4/gp4.h>
#include <gp4/flags.h>

// Menu command 58: the race type menu. Quick laps (item 4) is locked while linked. The choice then sets or ends the
// quick laps mode.
// FUNCTION: GP4 0x005331ce
void __cdecl Menu_Op58_RunRaceTypeMenu(gp4::Regs* r)
{
    r->eax = 0x310;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
    r->esi = 0x00842628;
    r->eax = GP4_GLOBAL(uint8_t, 0x007aafd4) != 0 ? 8u : 0u;
    gp4::call_regs(0x0053e4db, *r);  // Menu_SetItemsLockedByMask32_ESI_EAX
    gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
    gp4::call_regs(0x00532961, *r);  // Quicklaps_EnterOrLeaveAfterModeSelect
}
GP4_IMPL(0x005331ce, Menu_Op58_RunRaceTypeMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x53c8af+0x532961; gfields={0x007aafd4:u8{=0,0xff}}")
