#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kCurrentDescriptor = 0x00826d11;  // g_dwFileIO_CurrentDescPtr
static const uint32_t kStateFile = 0x00826e62;          // descriptor of "f1gstate.sav"
enum { kDeleteFiles = 0, kRestoreOptions = 1, kSaveOptions = 2, kSetup = 3, kLeave = 4 };

static __declspec(noinline) void ShowMessage(gp4::Regs* r, uint32_t message)
{
    r->esi = message;
    gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
}

static void RestoreOptions(gp4::Regs* r)
{
    ShowMessage(r, 0x00827f41);  // really restore?
    if (r->eax != 0) {
        return;
    }
    GP4_GLOBAL(uint32_t, kCurrentDescriptor) = kStateFile;
    gp4::call_regs(0x0052f7ad, *r);  // GState_ReadOptionsBlockFromFile_CF
    if (!(r->eflags & gp4::flags::CF)) {
        ShowMessage(r, 0x00827f55);  // restored
    }
}

static void SaveOptions(gp4::Regs* r)
{
    ShowMessage(r, 0x00827f19);  // really save?
    if (r->eax != 0) {
        return;
    }
    gp4::call_regs(0x0052f647, *r);  // GState_SaveF1gstateSav_WithBak
    if (!(r->eflags & gp4::flags::CF)) {
        ShowMessage(r, 0x00827f2d);  // saved
    }
}

// Utilities menu: delete files, restore or save the options, set-up menu. Two items are locked while a link is up.
// FUNCTION: GP4 0x0053310d
void __cdecl Menu_Utilities_RunMenu(gp4::Regs* r)
{
    for (;;) {
        r->eax = 0x323;
        gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
        r->esi = 0x00844e31;
        r->eax = GP4_GLOBAL(uint8_t, 0x007aafd3) != 0 ? 6 : 0;  // g_bNetLink_IsConnected
        gp4::call_regs(0x0053e4db, *r);                         // Menu_SetItemsLockedByMask32_ESI_EAX
        gp4::call_regs(0x0053c8af, *r);                         // Menu_RunMenuDef_ESI_RetEAX
        const uint32_t item = r->eax < kLeave ? r->eax : kLeave;
        if (item == kLeave) {
            r->eax = 0x0053314c + kLeave * 4;  // the original leaves the address of its jump table entry
            r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(kLeave * 4, 0x0053314cu));
            return;
        }
        if (item == kDeleteFiles) {
            r->eax = 0x2e4;
            gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
            gp4::call_regs(0x0053272f, *r);  // Menu_Utilities_RunDeleteFilesMenu
        } else if (item == kRestoreOptions) {
            RestoreOptions(r);
        } else if (item == kSaveOptions) {
            SaveOptions(r);
        } else {
            gp4::call_regs(0x0053ebe1, *r);  // MenuSetup_RunMenu
        }
    }
}
GP4_IMPL(0x0053310d, Menu_Utilities_RunMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x53c8af+0x53c8c8+0x53272f+0x52f7ad+0x52f647+0x53ebe1; gfields={0x007aafd3:u8{=0,0xff}}")
