#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kSaveGameDesc = 0x0081e504;  // g_abSaveGame_FileDesc

// Points the shared save descriptor at the save buffer (address, used size, block sizes) and sets its flags.
static void FillDescriptor(uint32_t typeBit, uint8_t type)
{
    const uint32_t desc = kSaveGameDesc;
    GP4_GLOBAL(uint32_t, desc + 0x38) = GP4_GLOBAL(uint32_t, 0x007a93e0);  // g_dwSaveBuf_BasePtr
    GP4_GLOBAL(uint32_t, desc + 0x3c) = GP4_GLOBAL(uint32_t, 0x007a93dc);  // g_dwSaveBuf_UsedSize
    GP4_GLOBAL(uint32_t, desc + 0x4c) = typeBit;
    GP4_GLOBAL(uint8_t, desc + 0x50) = type;
    GP4_GLOBAL(uint8_t, desc + 0x51) = 0;
    GP4_GLOBAL(uint8_t, desc + 0x52) = 0xff;
    GP4_GLOBAL(uint8_t, desc + 0x53) = 0xff;
    GP4_GLOBAL(uint8_t, desc + 0x54) = 0xff;
    GP4_GLOBAL(uint32_t, desc + 0x44) = GP4_GLOBAL(uint32_t, 0x007a93d4);  // g_dwSaveBuf_GlobalBlockSize
    GP4_GLOBAL(uint32_t, desc + 0x48) = GP4_GLOBAL(uint32_t, 0x007a93d8);  // g_dwSaveBuf_MaxSize
}

// Lets the player choose a name in the file dialog, writes the file and reports success with the given message.
static void ChooseNameAndWrite(gp4::Regs* r, uint32_t doneMessage)
{
    r->eax = GP4_GLOBAL(uint32_t, 0x007a93d8);
    r->esi = kSaveGameDesc;
    gp4::call_regs(0x0052e1bc, *r);  // FileDlg_RunDialog_ESI
    if (r->eflags & gp4::flags::CF) {
        GP4_GLOBAL(uint16_t, 0x007a93e4) = 0x8000;  // g_wMenuOp_ResultFlags: cancelled
    } else {
        gp4::call_regs(0x00536096, *r);  // File_WriteFromDescriptor
        if (!(r->eflags & gp4::flags::CF)) {
            r->esi = doneMessage;
            gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
        }
    }
    gp4::call_regs(0x0054ad3c, *r);  // NetLink_LeaveBusySection
}

// Saves the game under a name the player chooses. Nothing happens on the machine that does not control the link.
// FUNCTION: GP4 0x00535b9a
void __cdecl Savegame_SaveDialogAndWriteFile(gp4::Regs* r)
{
    gp4::call_regs(0x0054acd3, *r);  // NetLink_EnterBusySection_CF
    if (!(r->eflags & gp4::flags::CF)) {
        return;
    }
    GP4_GLOBAL(uint32_t, kSaveGameDesc + 0x34) = 0x2d3;  // dialog title
    r->eax = GP4_GLOBAL(uint32_t, 0x007a93dc);
    r->esi = kSaveGameDesc;
    gp4::call_regs(0x00535c13, *r);  // Savegame_GetFileTypeBitAndMasks: eax = type bit, cl = type
    FillDescriptor(r->eax, static_cast<uint8_t>(r->ecx));
    ChooseNameAndWrite(r, 0x00829334);  // g_abSaveGame_DoneMsgBoxDef
}
GP4_IMPL(0x00535b9a, Savegame_SaveDialogAndWriteFile, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+pool_005389b9+strs_0052ec6c; model=0x52e1bc+0x53c8c8+0x54ad3c+0x54acd3; gfields={0x007a93e0:ptr[0x100]:u8{=0,0,0,1,2}, 0x007a93dc:u32[1..0x40], 0x007a93d4:i32[-0x100..0x100], 0x007a93d8:i32[-0x100..0x100], 0x0082fcb0:u32{=0xa06100,0xa06300,0xa27000,0xa27200,0xa28000}, 0x00826d25*8/4:u32, 0x00829298:u32{=0xffffffff,0,1}, 0x008292a0:u32[0..0x3ff], 0x008292a4:u32[0..0x3ff], 0x0082939c:u32{=0xffffffff,0,1}, 0x008293a4:u32[0..0x3ff], 0x008293a8:u32[0..0x3ff], 0x00a562e9:u8{=0}, 0x00829704:u32{=0xfffffffe}, 0x007aafd3:u8{=0xff,0xff,0,1}, 0x008293fc:u8{=0,0xff}, 0x00824566:u8{=0,1,0x17}, 0x007ad894:u32[0..16], 0x0066a66c:u8}")
