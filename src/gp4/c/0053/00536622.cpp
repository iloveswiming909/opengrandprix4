#include <gp4/gp4.h>
#include <gp4/flags.h>

// Dialog that deletes saved games of linked play, until the player leaves it.
// FUNCTION: GP4 0x00536622
void __cdecl Savegame_RunDeleteLinkedSavedGameDialog(gp4::Regs* r)
{
    gp4::call_regs(0x0052f5bd, *r);  // FileDlg_SetButtonsDeleteExit
    for (;;) {
        const uint32_t desc = 0x0081e504;  // g_abSaveGame_FileDesc
        r->esi = desc;
        GP4_GLOBAL(uint8_t, desc) = 0;  // no name preselected
        GP4_GLOBAL(uint32_t, desc + 0x34) = 0x622;  // title text
        GP4_GLOBAL(uint32_t, desc + 0x38) = GP4_GLOBAL(uint32_t, 0x007a93e0);  // g_dwSaveBuf_BasePtr
        GP4_GLOBAL(uint32_t, desc + 0x4c) = 0x9e00;
        GP4_GLOBAL(uint8_t, desc + 0x51) = 0xff;
        GP4_GLOBAL(uint8_t, desc + 0x52) = 0;
        GP4_GLOBAL(uint8_t, desc + 0x53) = 0xff;
        GP4_GLOBAL(uint8_t, desc + 0x54) = 0xff;
        GP4_GLOBAL(uint32_t, desc + 0x44) = GP4_GLOBAL(uint32_t, 0x007a93d4);  // g_dwSaveBuf_GlobalBlockSize
        r->eax = GP4_GLOBAL(uint32_t, 0x007a93d8);                             // g_dwSaveBuf_MaxSize
        GP4_GLOBAL(uint32_t, desc + 0x48) = r->eax;
        gp4::call_regs(0x0052e1bc, *r);  // FileDlg_RunDialog_ESI
        if (r->eflags & gp4::flags::CF) {
            break;
        }
        gp4::call_regs(0x00536679, *r);  // File_DeleteSelectedFile_CheckSizeAndHeader
    }
    gp4::call_regs(0x0052f5d7, *r);  // FileDlg_SetButtonsOkCancel
}
GP4_IMPL(0x00536622, Savegame_RunDeleteLinkedSavedGameDialog, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+cell_00845192; model=0x52e1bc+0x536679; gfields={0x007a93e0:u32, 0x007a93d4:u32, 0x007a93d8:u32}")
