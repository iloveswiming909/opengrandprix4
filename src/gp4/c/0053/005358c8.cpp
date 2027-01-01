#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kErrorCode = 0x00824566;   // g_bFileIO_ErrorCode
static const uint32_t kPromptNesting = 0x0081ea40;  // g_nFileIO_RetryPromptNestCount

// Loads on the machine with control and tells the partner the result. Returns false when the link is lost.
static bool LoadAndReport(gp4::Regs* r)
{
    gp4::call_regs(0x0053584b, *r);  // Savegame_LoadDialogAndReadFile
    gp4::call_regs(0x0054b6be, *r);  // NetLink_SendFileErrorCodeFromController_CF
    return (r->eflags & gp4::flags::CF) == 0;
}

// Loads the same saved game on both linked machines, one after the other, and compares them. Returns CF set when that
// fails on either machine, with a message, or when the link is lost.
// FUNCTION: GP4 0x005358c8
void __cdecl Savegame_LoadLinked_TwoPass_CF(gp4::Regs* r)
{
    r->esi = 0x008292d0;             // g_abLinkedLoadInfo_MsgBoxDef
    gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
    if (!LoadAndReport(r)) {
        r->eflags |= gp4::flags::CF;
        return;
    }
    uint8_t error = GP4_GLOBAL(uint8_t, kErrorCode);
    if (error == 0) {
        gp4::call_regs(0x0054b6d5, *r);  // NetLink_SendSaveFileDescFromController
        gp4::call_regs(0x0054adb1, *r);  // NetLink_PassControlToOtherMachine_CF
        if ((r->eflags & gp4::flags::CF) || !LoadAndReport(r)) {
            r->eflags |= gp4::flags::CF;
            return;
        }
        gp4::call_regs(0x0054adb1, *r);  // NetLink_PassControlToOtherMachine_CF
        if (r->eflags & gp4::flags::CF) {
            return;
        }
        error = GP4_GLOBAL(uint8_t, kErrorCode);
        if (error == 0) {
            gp4::call_regs(0x00535946, *r);  // Savegame_LinkedLoad_CompareBothPCs_CF
            if (r->eflags & gp4::flags::CF) {
                return;
            }
            r->eax &= 0xffff0000u;
            r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic16(0u));
            return;
        }
    }
    GP4_GLOBAL(uint32_t, kPromptNesting) += 1;
    r->esi = 0x008292f8;  // g_abLinkLoadAbandoned_MsgBoxDef
    r->eax = GP4_GLOBAL(uint8_t, kErrorCode) + 0x2e6u;  // text of the error
    GP4_GLOBAL(uint32_t, r->esi + 0x10) = r->eax;
    gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
    const uint32_t nesting = GP4_GLOBAL(uint32_t, kPromptNesting);
    GP4_GLOBAL(uint32_t, kPromptNesting) = nesting - 1;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(nesting, 1u)) | gp4::flags::CF;
}
GP4_IMPL(0x005358c8, Savegame_LoadLinked_TwoPass_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x53c8c8+0x53584b+0x54b6be+0x54b6d5+0x54adb1+0x535946; gfields={0x0081ea40:u32{=0,1}, 0x00824566:u8{=0,1}}")
