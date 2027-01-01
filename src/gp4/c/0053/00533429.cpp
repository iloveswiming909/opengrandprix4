#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kMenu = 0x0084d602;
enum { kLeaveItem = 5, kSave = 0, kLeave = 1, kBack = 2 };

static __declspec(noinline) void SelectBackground(gp4::Regs* r, uint32_t picture)
{
    r->eax = picture;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
}

// Asks whether to save the game before leaving; saves it when the player wants that. Returns false to go back to the menu.
static bool ConfirmLeave(gp4::Regs* r)
{
    SelectBackground(r, 0x2f9);
    // g_bLeaveMenus_UseRaceTexts
    r->esi = GP4_GLOBAL(uint8_t, 0x007c2e90) == 0 ? 0x00827ff4 : 0x00827fe0;
    gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
    const uint32_t answer = r->eax < kBack ? r->eax : kBack;
    // The original leaves the address of its jump table entry in eax.
    r->eax = 0x0053349c + answer * 4;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(answer * 4, 0x0053349cu));
    if (answer == kSave) {
        gp4::call_regs(0x00513c83, *r);  // Savegame_SaveGameForStage
        const uint8_t error = GP4_GLOBAL(uint8_t, 0x00824566);  // g_bFileIO_ErrorCode
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(error, 0u));
        return error == 0;
    }
    return answer == kLeave;
}

// Menu command 64: the menu of the race weekend after a race; without a link partner the first two items are locked.
// Returns the chosen item in eax; 5 leaves the weekend.
// FUNCTION: GP4 0x00533429
void __cdecl Menu_Op64_RunWeekendRaceMenu(gp4::Regs* r)
{
    gp4::call_regs(0x00548e66, *r);  // Results_SetNumRowsForRace
    for (;;) {
        SelectBackground(r, 0x31a);
        r->esi = kMenu;
        r->eax = GP4_GLOBAL(uint8_t, 0x007aafd8) == 0xff ? 3 : 0;  // g_bNetLink_LinkLostFlag
        gp4::call_regs(0x0053e4db, *r);                          // Menu_SetItemsLockedByMask32_ESI_EAX
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(r->eax, kLeaveItem));
        if (r->eax != kLeaveItem) {
            return;
        }
        if (ConfirmLeave(r)) {
            r->eax = kLeaveItem;
            return;
        }
    }
}
GP4_IMPL(0x00533429, Menu_Op64_RunWeekendRaceMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+drv_005117d3+tabs_0043ced2; model=0x53e4db+0x53c8af+0x53c8c8+0x513c83; gfields={0x007aafd8:u8{=0,0xff}, 0x007c2e90:u8{=0,0xff}}")
