#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kSaveGameDesc = 0x0081e504;  // g_abSaveGame_FileDesc

// Runs the menu picture routine with all bits set; the registers are kept (pushal/popal).
static void ResetMenuPicture(gp4::Regs* r)
{
    gp4::Regs saved = *r;
    const uint32_t args[1] = {0xffffffffu};
    gp4::call_regs_stdcall(0x00503530, saved, args);
    r->eflags = saved.eflags;
}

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

// Saves a hot lap: eax is the title text id of the file dialog. File type 14 is the hot lap.
// FUNCTION: GP4 0x00535c56
void __cdecl Savegame_SaveHotLapDialog_EAXtitle(gp4::Regs* r)
{
    ResetMenuPicture(r);
    const uint32_t kHotLapType = 14;
    GP4_GLOBAL(uint32_t, kSaveGameDesc + 0x34) = r->eax;
    r->ecx = (r->ecx & 0xffffff00u) | kHotLapType;
    FillDescriptor(1u << kHotLapType, kHotLapType);
    ChooseNameAndWrite(r, 0x00829348);  // g_abHotLapSaved_MsgBoxDef
}
GP4_IMPL(0x00535c56, Savegame_SaveHotLapDialog_EAXtitle, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+pool_005389b9+strs_0052ec6c; model=0x52e1bc+0x53c8c8+0x54ad3c; gfields={0x007a93e0:ptr[0x100]:u8{=0,0,0,1,2}, 0x007a93dc:u32[1..0x40], 0x007a93d4:i32[-0x100..0x100], 0x007a93d8:i32[-0x100..0x100], 0x0082fcb0:u32{=0xa06100,0xa06300,0xa27000,0xa27200,0xa28000}, 0x00826d25*8/4:u32, 0x00829298:u32{=0xffffffff,0,1}, 0x008292a0:u32[0..0x3ff], 0x008292a4:u32[0..0x3ff], 0x0082939c:u32{=0xffffffff,0,1}, 0x008293a4:u32[0..0x3ff], 0x008293a8:u32[0..0x3ff], 0x00a562e9:u8{=0}, 0x00829704:u32{=0xfffffffe}, 0x007aafd3:u8{=0xff,0xff,0,1}, 0x008293fc:u8{=0,0xff}, 0x00824566:u8{=0,1,0x17}, 0x007ad894:u32[0..16], 0x0066a66c:u8}")
