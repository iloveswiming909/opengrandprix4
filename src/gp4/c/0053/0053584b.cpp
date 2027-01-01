#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kDescriptor = 0x0081e504;  // g_abSaveGame_FileDesc

// Loads a saved game into the save buffer: dialog, file, and a message that names a hot lap or a game. Returns CF clear
// and eax = 0 when it was loaded.
// FUNCTION: GP4 0x0053584b
void __cdecl Savegame_LoadDialogAndReadFile(gp4::Regs* r)
{
    gp4::call_regs(0x0054acd3, *r);  // NetLink_EnterBusySection_CF
    if (!(r->eflags & gp4::flags::CF)) {
        return;
    }
    r->esi = kDescriptor;
    GP4_GLOBAL(uint32_t, kDescriptor + 0x34) = 0x2d1;  // title text
    GP4_GLOBAL(uint32_t, kDescriptor + 0x38) = GP4_GLOBAL(uint32_t, 0x007a93e0);  // g_dwSaveBuf_BasePtr
    GP4_GLOBAL(uint32_t, kDescriptor + 0x44) = GP4_GLOBAL(uint32_t, 0x007a93d4);  // g_dwSaveBuf_GlobalBlockSize
    r->eax = GP4_GLOBAL(uint32_t, 0x007a93d8);                                    // g_dwSaveBuf_MaxSize
    GP4_GLOBAL(uint32_t, kDescriptor + 0x48) = r->eax;
    gp4::call_regs(0x00535c13, *r);  // Savegame_GetFileTypeBitAndMasks
    GP4_GLOBAL(uint32_t, r->esi + 0x4c) = r->ebx;
    GP4_GLOBAL(uint8_t, r->esi + 0x51) = 0xff;
    GP4_GLOBAL(uint8_t, r->esi + 0x52) = 0;
    GP4_GLOBAL(uint8_t, r->esi + 0x53) = 0xff;
    GP4_GLOBAL(uint8_t, r->esi + 0x54) = 0xff;
    gp4::call_regs(0x0052e1bc, *r);  // FileDlg_RunDialog_ESI
    if (!(r->eflags & gp4::flags::CF)) {
        gp4::call_regs(0x00535ccf, *r);  // File_ReadWithErrorBox_CF
        if (!(r->eflags & gp4::flags::CF)) {
            const uint8_t fileType = GP4_GLOBAL(uint8_t, 0x00826d29) & 0x7f;  // g_bFileIO_FileHeaderTypeByte
            r->eax = (r->eax & 0xffffff00u) | fileType;
            r->esi = fileType == 0x0e ? 0x008292bcu : 0x008292a8u;  // "hot lap loaded", "game loaded"
            gp4::call_regs(0x0053c8c8, *r);                         // MsgBox_RunFromDef_ESI
            gp4::call_regs(0x0054851d, *r);                         // Entry_CountActiveSlots
            r->eax = 0;
            r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(0u));
        }
    }
    const uint32_t resultFlags = r->eflags;
    gp4::call_regs(0x0054ad3c, *r);  // NetLink_LeaveBusySection
    r->eflags = resultFlags;
}
GP4_IMPL(0x0053584b, Savegame_LoadDialogAndReadFile, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+recv_00445423+tabs_0043ced2; model=0x54acd3+0x52e1bc+0x535ccf+0x53c8c8+0x54ad3c; gfields={0x007a93e0:u32, 0x007a93d4:u32, 0x007a93d8:u32}")
