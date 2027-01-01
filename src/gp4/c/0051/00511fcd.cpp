#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kSelectedTeam = 0x00823690;  // g_nDriverSelect_SelectedTeamIndex
enum { kLeave = 0, kAccept = 1, kLoadNames = 2, kSaveNames = 3, kFirstDriverItem = 9, kItemsPerDriver = 3 };
enum { kKeyLeave = 0x4b, kKeyAccept = 0x4f };

// Takes the chosen drivers over; the registers are kept (pushal/popal).
static __declspec(noinline) void AcceptDrivers(gp4::Regs* r)
{
    gp4::Regs saved = *r;
    gp4::call_regs(0x00529dea, saved);  // Quicklaps_MarkPlayerCarsHuman
    gp4::call_regs(0x00502ef0, saved);  // MenuVarTbl_PushAllVarsToControls
    r->eflags = saved.eflags;
}

// Driver selection of the quick laps mode, with the car set-up of each driver line. Returns the chosen item in eax and the
// selected team from before the menu in ebx.
// FUNCTION: GP4 0x00511fcd
void __cdecl Menu_RunQuicklapsDriverSelect(gp4::Regs* r)
{
    const uint32_t teamBefore = GP4_GLOBAL(uint32_t, kSelectedTeam);
    r->ebx = GP4_GLOBAL(uint8_t, 0x007c2b24);  // quickLapsCarTeams
    GP4_GLOBAL(uint32_t, kSelectedTeam) = r->ebx;
    for (;;) {
        r->eax = 0x2e9;
        gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
        r->esi = 0x00840fd2;             // g_abQuicklapsDriverSelectMenu_Def
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        const uint32_t item = r->eax;
        if (item == kLeave || item == kKeyLeave) {
            r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(0u));
            break;
        }
        if (item == kAccept || item == kKeyAccept) {
            GP4_GLOBAL(uint32_t, kSelectedTeam) = teamBefore;
            r->ebx = teamBefore;
            AcceptDrivers(r);
            break;
        }
        if (item == kLoadNames) {
            gp4::call_regs(0x0052cdbf, *r);  // DriverSelect_LoadNamesFile
        } else if (item == kSaveNames) {
            gp4::call_regs(0x0052ce28, *r);  // DriverSelect_SaveNamesFile
        } else {
            const uint32_t line = (item - kFirstDriverItem) / kItemsPerDriver;
            r->eax = line;
            r->ebx = kItemsPerDriver;
            GP4_GLOBAL(uint8_t, 0x007c2e76) = static_cast<uint8_t>(line);  // g_bQuicklaps_SetupRowIndex
            GP4_GLOBAL(uint32_t, 0x007c2f28) = line;                       // g_nCarSetup_DriverSlotIndex
            gp4::call_regs(0x00528b34, *r);                                // CarSetup_RunMenuForDriver
        }
    }
    r->ebx = teamBefore;
}
GP4_IMPL(0x00511fcd, Menu_RunQuicklapsDriverSelect, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+drv22_0052d402+cnt_0081d229; model=0x53c8af+0x52cdbf+0x52ce28+0x528b34; gfields={0x0066b0c8:u32{=0,1}, 0x0066b194:u32{=0,1}, 0x0066b1a0:u32{=0}, 0x00823690:u32, 0x007c2b24:u8}")
