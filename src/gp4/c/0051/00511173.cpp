#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kCmdSetupMenu = 0x09, kCmdGarageMenu = 0x28, kCmdLoggedLaps = 0x2c, kCmdOpenDialog = 0x2d, kCmdCloseDialog = 0x2e };
enum { kFetchData = 0, kShowLaps = 1, kCarSetup = 2, kLeave = 3 };
static const uint32_t kIsDriving = 0x007aafd4;  // driverStatusEnabled

static __declspec(noinline) void RunCommand(gp4::Regs* r, uint32_t opcode)
{
    r->eax = (r->eax & 0xffff0000u) | opcode;
    gp4::call_regs(0x00531f9c, *r);  // DispatchCommand_ByOpcodeTable
}

// Menu of the pit garage during a session: data logging and car set-up. Without a car on the track it always opens; else
// only when the player's car stands in the garage.
// FUNCTION: GP4 0x00511173
void __cdecl Session_RunPitGarageMenu(gp4::Regs* r)
{
    RunCommand(r, kCmdOpenDialog);
    if (GP4_GLOBAL(uint8_t, kIsDriving) == 0 || GP4_GLOBAL(uint8_t, 0x007a90fc) == 0xff) {  // g_bPlayerCar_InGarageOutsideRace
        for (;;) {
            r->ecx = GP4_GLOBAL(uint8_t, kIsDriving) != 0 ? 0xc : 0xf;  // the items that can be chosen
            RunCommand(r, kCmdGarageMenu);
            if (r->eax >= kLeave) {
                break;
            }
            if (r->eax == kFetchData) {
                gp4::call_regs(0x00511062, *r);  // Garage_FetchLoggedData_ResimulateSession
            } else if (r->eax == kShowLaps) {
                RunCommand(r, kCmdLoggedLaps);
            } else {
                RunCommand(r, kCmdSetupMenu);
            }
        }
    }
    RunCommand(r, kCmdCloseDialog);
    gp4::call_regs(0x005204d0, *r);  // ReplayData_ClearPeriodicSnapsAndInputRing
}
GP4_IMPL(0x00511173, Session_RunPitGarageMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+rows_00520584+fill_005204d0; model=0x5328fe+0x532865+0x511062+0x541fc0+0x532fc3+0x53291b; gfields={0x007aafd4:u8{=0,0xff,0xff}, 0x007a90fc:u8{=0,0xff,0xff}}")
