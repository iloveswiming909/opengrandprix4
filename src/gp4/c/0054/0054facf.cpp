#include <gp4/gp4.h>
#include <gp4/flags.h>

// Dialog that deletes saved record files, until the player leaves it.
// FUNCTION: GP4 0x0054facf
void __cdecl Records_RunDeleteSavedRecordsDialog(gp4::Regs* r)
{
    gp4::call_regs(0x0052f5bd, *r);  // FileDlg_SetButtonsDeleteExit
    for (;;) {
        r->esi = 0x0083e49c;                    // file descriptor of the records
        GP4_GLOBAL(uint8_t, r->esi) = 0;        // no name preselected
        GP4_GLOBAL(uint32_t, r->esi + 0x34) = 0x629;  // title text
        gp4::call_regs(0x0052e1bc, *r);  // FileDlg_RunDialog_ESI
        if (r->eflags & gp4::flags::CF) {
            break;
        }
        gp4::call_regs(0x00536679, *r);  // File_DeleteSelectedFile_CheckSizeAndHeader
    }
    gp4::call_regs(0x0052f5d7, *r);  // FileDlg_SetButtonsOkCancel
}
GP4_IMPL(0x0054facf, Records_RunDeleteSavedRecordsDialog, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+cell_00845192; model=0x52e1bc+0x536679")
