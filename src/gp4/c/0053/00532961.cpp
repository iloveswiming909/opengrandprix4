#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kGameMode = 0x007ad898;       // g_nGameMode
static const uint32_t kQuickLapsMode = 0x007c2e75;  // quickLapsMode
static const uint32_t kBackupExists = 0x00827faf;   // g_bQuicklaps_OptionsBackupExists
enum { kModeQuickLaps = 5 };

// After the choice of a game mode: entering quick laps saves the options to a temporary file first; leaving it offers to
// restore them.
// FUNCTION: GP4 0x00532961
void __cdecl Quicklaps_EnterOrLeaveAfterModeSelect(gp4::Regs* r)
{
    if (GP4_GLOBAL(uint32_t, kGameMode) == kModeQuickLaps) {
        if (GP4_GLOBAL(uint8_t, kBackupExists) != 0xff) {
            gp4::call_regs(0x00532c61, *r);  // Quicklaps_BackupOptionsToTmpFile
        }
        gp4::call_regs(0x005329e2, *r);          // Quicklaps_ZeroSlotTrackBytes0And3
        GP4_GLOBAL(uint16_t, 0x007ad89e) = 0;    // g_nDifficultyLevel
        GP4_GLOBAL(uint8_t, kQuickLapsMode) = 0xff;
        gp4::call_regs(0x00529dea, *r);          // Quicklaps_MarkPlayerCarsHuman
        // g_nDriverSelect_SelectedTeamIndex = quickLapsCarTeams
        GP4_GLOBAL(uint32_t, 0x00823690) = GP4_GLOBAL(uint8_t, 0x007c2b24);
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(0u));
        return;
    }
    GP4_GLOBAL(uint8_t, kQuickLapsMode) = 0;
    const uint32_t backup = GP4_GLOBAL(uint8_t, kBackupExists);
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(backup, 0xffu));
    if (backup != 0xff) {
        return;
    }
    r->esi = 0x00827e15;             // g_abQuicklaps_RestoreOptionsMsgBoxDef
    gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
    const uint32_t answer = r->eax & 0xffu;
    if (answer != 0) {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic8(answer));
        GP4_GLOBAL(uint8_t, kBackupExists) = 0;
    } else {
        const uint32_t newMode = GP4_GLOBAL(uint32_t, kGameMode);
        gp4::call_regs(0x00532c9d, *r);  // Quicklaps_RestoreOptionsFromTmpFile
        GP4_GLOBAL(uint32_t, kGameMode) = newMode;
        GP4_GLOBAL(uint8_t, kQuickLapsMode) = 0;
    }
}
GP4_IMPL(0x00532961, Quicklaps_EnterOrLeaveAfterModeSelect, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+hdr_005329e2+drv22_0052d402+cnt_0081d229; model=0x532c61+0x53c8c8+0x532c9d; gfields={0x007ad898:u32{=0,1,4,5,5,5}, 0x00827faf:u8{=0,0xff,0xff}, 0x007c2b24:u8}")
