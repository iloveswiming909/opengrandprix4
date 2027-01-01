#include <gp4/gp4.h>
#include <gp4/flags.h>

// Saves a linked game on both machines: the controlling one first, then control passes over and the other one
// saves under the same name. CF set when either pass failed, after a message that names the file error.
// FUNCTION: GP4 0x00535b1d
void __cdecl Savegame_SaveLinked_TwoPass_CF(gp4::Regs* r)
{
    r->eax = 0x325;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
    r->esi = 0x008292e4;  // g_abLinkedSaveInfo_MsgBoxDef
    gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
    gp4::call_regs(0x00535b9a, *r);  // Savegame_SaveDialogAndWriteFile
    gp4::call_regs(0x0054b6be, *r);  // NetLink_SendFileErrorCodeFromController_CF
    if (GP4_GLOBAL(uint8_t, 0x00824566) == 0) {  // g_bFileIO_ErrorCode
        gp4::call_regs(0x0054b6d5, *r);  // NetLink_SendSaveFileDescFromController
        gp4::call_regs(0x0054adb1, *r);  // NetLink_PassControlToOtherMachine_CF
        gp4::call_regs(0x00535b9a, *r);
        gp4::call_regs(0x0054b6be, *r);
        gp4::call_regs(0x0054adb1, *r);
        if (GP4_GLOBAL(uint8_t, 0x00824566) == 0) {
            r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(0u, 0u));  // CF clear
            return;
        }
    }

    const uint32_t kAbandonedMessage = 0x0082930c;  // g_abLinkSaveAbandoned_MsgBoxDef
    GP4_GLOBAL(int32_t, 0x0081ea40) += 1;  // g_nFileIO_RetryPromptNestCount
    uint32_t reason = GP4_GLOBAL(uint8_t, 0x00824566);
    if (reason == 1) {
        reason = 11;
    }
    r->eax = reason + 0x2e6;
    GP4_GLOBAL(uint32_t, kAbandonedMessage + 0x10) = r->eax;
    r->esi = kAbandonedMessage;
    gp4::call_regs(0x0053c8c8, *r);
    const uint32_t nest = GP4_GLOBAL(uint32_t, 0x0081ea40);
    GP4_GLOBAL(uint32_t, 0x0081ea40) = nest - 1;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::dec32(nest, gp4::flags::CF));
}
GP4_IMPL(0x00535b1d, Savegame_SaveLinked_TwoPass_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+pool_005389b9+strs_0052ec6c; model=0x52e1bc+0x53c8c8+0x54ad3c+0x54acd3+0x54b6be+0x54b6d5+0x54adb1; gfields={0x007a93e0:ptr[0x100]:u8{=0,0,0,1,2}, 0x007a93dc:u32[1..0x40], 0x007a93d4:i32[-0x100..0x100], 0x007a93d8:i32[-0x100..0x100], 0x0082fcb0:u32{=0xa06100,0xa06300,0xa27000,0xa27200,0xa28000}, 0x00826d25*8/4:u32, 0x00829298:u32{=0xffffffff,0,1}, 0x008292a0:u32[0..0x3ff], 0x008292a4:u32[0..0x3ff], 0x0082939c:u32{=0xffffffff,0,1}, 0x008293a4:u32[0..0x3ff], 0x008293a8:u32[0..0x3ff], 0x00a562e9:u8{=0}, 0x00829704:u32{=0xfffffffe}, 0x007aafd3:u8{=0xff,0xff,0,1}, 0x008293fc:u8{=0,0xff}, 0x00824566:u8{=0,1,0x17}, 0x007ad894:u32[0..16], 0x0066a66c:u8}")
