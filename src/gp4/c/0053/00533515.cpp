#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kLeaveSeason = 2 };
enum { kSaveFirst = 0, kLeaveWithoutSaving = 1, kBackToMenu = 2 };

static void ShowMenuBackground(gp4::Regs* r, uint32_t picture)
{
    r->eax = picture;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
}

// Season menu. Returns the chosen item in eax; leaving with unsaved progress asks first whether to save the game.
// FUNCTION: GP4 0x00533515
void __cdecl Menu_Op68_RunSeasonMenu(gp4::Regs* r)
{
    for (;;) {
        ShowMenuBackground(r, 0x2dd);
        r->esi = 0x00849674;
        r->eax = GP4_GLOBAL(uint8_t, 0x007aafd8) != 0 ? 1 : 0;  // g_bNetLink_LinkLostFlag: lock the first item
        gp4::call_regs(0x0053e4db, *r);                         // Menu_SetItemsLockedByMask32_ESI_EAX
        gp4::call_regs(0x0053c8af, *r);                         // Menu_RunMenuDef_ESI_RetEAX
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(r->eax, static_cast<uint32_t>(kLeaveSeason)));
        if (r->eax != kLeaveSeason) {
            return;
        }
        const uint32_t unsaved = GP4_GLOBAL(uint8_t, 0x007c2e80);  // g_bGame_UnsavedProgress
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(unsaved, 0xffu));
        if (unsaved != 0xff) {
            return;
        }
        ShowMenuBackground(r, 0x2f9);
        r->esi = 0x00827ff4;
        gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
        if (r->eax == kLeaveWithoutSaving) {
            // The flags of the original's jump table address.
            r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(kLeaveWithoutSaving * 4, 0x00533578u));
            break;
        }
        if (r->eax == kSaveFirst) {
            gp4::call_regs(0x00513c83, *r);  // Savegame_SaveGameForStage
            if (GP4_GLOBAL(uint8_t, 0x00824566) == 0) {  // g_bFileIO_ErrorCode
                r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(0u, 0u));
                break;
            }
        }
    }
    r->eax = kLeaveSeason;
}
GP4_IMPL(0x00533515, Menu_Op68_RunSeasonMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x53c8af+0x53c8c8+0x513c83; gfields={0x007aafd8:u8{=0,0xff}, 0x007c2e80:u8{=0,0xff,0xff}}")
