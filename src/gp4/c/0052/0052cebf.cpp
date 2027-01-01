#include <gp4/gp4.h>
#include <gp4/flags.h>

// Car setup of the selected team's second car. Linked machines may open it only one at a time.
// FUNCTION: GP4 0x0052cebf
void __cdecl FUN_0052cebf(gp4::Regs* r)
{
    const uint32_t team = GP4_GLOBAL(uint32_t, 0x00823690);  // g_nDriverSelect_SelectedTeamIndex
    r->eax = team * 2 + 1;
    GP4_GLOBAL(uint32_t, 0x007c2f28) = r->eax;  // g_nCarSetup_DriverSlotIndex
    gp4::call_regs(0x0054acd3, *r);             // NetLink_EnterBusySection_CF
    if (!(r->eflags & gp4::flags::CF)) {
        return;
    }
    GP4_GLOBAL(uint8_t, 0x0081d1e9) = 0xff;  // g_bCarSetup_OpenedFromMenuFlag
    gp4::call_regs(0x00528b34, *r);          // CarSetup_RunMenuForDriver
    GP4_GLOBAL(uint8_t, 0x0081d1e9) = 0;
    gp4::call_regs(0x0054ad3c, *r);  // NetLink_LeaveBusySection
}
GP4_IMPL(0x0052cebf, FUN_0052cebf, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54acd3+0x528b34+0x54ad3c; gfields={0x00823690:u32[0..10]}")
