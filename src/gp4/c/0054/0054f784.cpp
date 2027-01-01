#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kRecords = 0x007ab760;         // the lap records, one entry per track
static const uint32_t kOriginalRecords = 0x007ac6c8;  // the records that the game came with
enum { kRecordSize = 0xe8, kRecordsSize = 0xf68 };
enum { kLeave = 0, kCancel = 1, kResetAll = 2, kResetTrack = 3, kLoad = 4, kSave = 5 };

// Asks a question; eax = 0 means yes.
static __declspec(noinline) bool Confirm(gp4::Regs* r, uint32_t message)
{
    r->esi = message;
    gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
    return (r->eax & 0xffu) == 0;
}

static __declspec(noinline) void ResetRecords(uint32_t offset, uint32_t size)
{
    for (uint32_t i = 0; i < size; ++i) {
        GP4_GLOBAL(uint8_t, kRecords + offset + i) = GP4_GLOBAL(uint8_t, kOriginalRecords + offset + i);
    }
}

// Lap records menu: reset, load and save the records. A copy of the records allows leaving without the changes.
// FUNCTION: GP4 0x0054f784
void __cdecl RecordsMenu_Run(gp4::Regs* r)
{
    r->eax = 0x322;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
    r->eax = kRecordsSize;
    gp4::call_regs(0x00538a77, *r);  // ImmFixed_ReserveAtTop_OrShowError_CF
    if (r->eflags & gp4::flags::CF) {
        return;
    }
    GP4_GLOBAL(uint32_t, 0x0083e498) = r->eax;  // g_dwRecords_TempBackupPtr
    gp4::call_regs(0x0054f889, *r);             // Records_BackupToTemp
    for (;;) {
        r->eax = GP4_GLOBAL(uint8_t, 0x007aafd3) == 0xff ? 0x3c : 0;  // g_bNetLink_IsConnected: only leave
        r->esi = 0x00846e40;                                          // g_abRecordsMenu_MenuDef
        gp4::call_regs(0x0053e4db, *r);                               // Menu_SetItemsLockedByMask32_ESI_EAX
        gp4::call_regs(0x0053c8af, *r);                               // Menu_RunMenuDef_ESI_RetEAX
        const uint32_t item = r->eax < kSave ? r->eax : kSave;
        if (item == kLeave) {
            break;
        }
        if (item == kCancel) {
            gp4::call_regs(0x0054f8af, *r);  // Records_CompareWithTemp_ZF
            if (r->eflags & gp4::flags::ZF) {
                break;
            }
            if (Confirm(r, 0x0083e520)) {        // g_anRecordsLoseChanges_MsgBoxDef
                gp4::call_regs(0x0054f89c, *r);  // Records_RestoreFromTemp
                break;
            }
        } else if (item == kResetAll) {
            if (Confirm(r, 0x0083e534)) {  // g_anRecordsResetAll_MsgBoxDef
                ResetRecords(0, kRecordsSize);
            }
        } else if (item == kResetTrack) {
            if (Confirm(r, 0x0083e548)) {  // g_anRecordsResetTrack_MsgBoxDef
                ResetRecords(GP4_GLOBAL(uint32_t, 0x007ad894) * kRecordSize, kRecordSize);  // trackIndex
            }
        } else if (item == kLoad) {
            gp4::call_regs(0x0054f9bd, *r);  // Records_LoadFromFileAndMerge
        } else {
            gp4::call_regs(0x0054fa17, *r);  // Records_SaveToFile
        }
    }
    r->eax = kRecordsSize;
    gp4::call_regs(0x00538a24, *r);  // ImmFixed_ReleaseAtTop_EAXsize_CF
}
GP4_IMPL(0x0054f784, RecordsMenu_Run, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+pool_005389b9+strs_0052ec6c; model=0x53c8af+0x53c8c8+0x549d26+0x54f889+0x54f8af+0x54f89c+0x54f9bd+0x54fa17; gfields={0x007a93e0:ptr[0x100]:u8{=0,0,0,1,2}, 0x007a93dc:u32[1..0x40], 0x007a93d4:i32[-0x100..0x100], 0x007a93d8:i32[-0x100..0x100], 0x0082fcb0:u32{=0xa06100,0xa06300,0xa27000,0xa27200,0xa28000}, 0x00826d25*8/4:u32, 0x00829298:u32{=0xffffffff,0,1}, 0x008292a0:u32[0..0x3ff], 0x008292a4:u32[0..0x3ff], 0x0082939c:u32{=0xffffffff,0,1}, 0x008293a4:u32[0..0x3ff], 0x008293a8:u32[0..0x3ff], 0x00a562e9:u8{=0}, 0x00829704:u32{=0xfffffffe}, 0x007aafd3:u8{=0xff,0xff,0,1}, 0x008293fc:u8{=0,0xff}, 0x00824566:u8{=0,1,0x17}, 0x007ad894:u32[0..16], 0x0066a66c:u8, 0x007aafd3:u8{=0,0,0xff}, 0x007ad894:u32[0..16]}")
