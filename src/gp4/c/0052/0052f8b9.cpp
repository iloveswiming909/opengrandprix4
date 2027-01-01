#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kOptionsBlock = 0x007ab028;     // g_wGState_BlockStart_VersionWord
static const uint32_t kOptionsBlockEnd = 0x007c2e70;  // g_wGameFlow_ResumeStageFromSave
static const uint32_t kCurrentDescriptor = 0x00826d11;  // g_dwFileIO_CurrentDescPtr

static __declspec(noinline) uint32_t BlockSize(uint32_t end, uint32_t start)
{
    return end - start;
}

// Writes the options block to the current descriptor's file, through a temporary copy. Returns CF set and shows a
// message when that fails; CF clear also when the busy section cannot be entered.
// FUNCTION: GP4 0x0052f8b9
void __cdecl GState_WriteOptionsBlockToFile_CF(gp4::Regs* r)
{
    gp4::call_regs(0x0054acd3, *r);  // NetLink_EnterBusySection_CF
    if (!(r->eflags & gp4::flags::CF)) {
        return;
    }
    const uint32_t size = BlockSize(kOptionsBlockEnd, kOptionsBlock);
    r->eax = size;
    gp4::call_regs(0x00538a77, *r);  // ImmFixed_ReserveAtTop_OrShowError_CF
    bool failed = (r->eflags & gp4::flags::CF) != 0;
    if (!failed) {
        GP4_GLOBAL(uint32_t, GP4_GLOBAL(uint32_t, kCurrentDescriptor) + 0x38) = r->eax;
        const uint32_t copy = GP4_GLOBAL(uint32_t, GP4_GLOBAL(uint32_t, kCurrentDescriptor) + 0x38);
        for (uint32_t i = 0; i < size; ++i) {
            GP4_GLOBAL(uint8_t, copy + i) = GP4_GLOBAL(uint8_t, kOptionsBlock + i);
        }
        r->esi = kOptionsBlockEnd;
        r->edi = copy + size;
        r->ecx = 0;
        gp4::call_regs(0x00536096, *r);  // File_WriteFromDescriptor
        const uint32_t writeFlags = r->eflags;
        r->eax = size;
        gp4::call_regs(0x00538a24, *r);  // ImmFixed_ReleaseAtTop_EAXsize_CF
        r->eflags = writeFlags;
        failed = (writeFlags & gp4::flags::CF) != 0;
    }
    if (failed) {
        r->esi = 0x00826f9e;             // g_abGState_NotSavedMsgBox
        gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
        r->eflags |= gp4::flags::CF;
    }
    const uint32_t resultFlags = r->eflags;
    gp4::call_regs(0x0054ad3c, *r);  // NetLink_LeaveBusySection
    r->eflags = resultFlags;
}
GP4_IMPL(0x0052f8b9, GState_WriteOptionsBlockToFile_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+pool_005389b9+strs_0052ec6c; model=0x53c8c8+0x54ad3c+0x54acd3+0x549d26+0x536096; gfields={0x007a93e0:ptr[0x100]:u8{=0,0,0,1,2}, 0x007a93dc:u32[1..0x40], 0x007a93d4:i32[-0x100..0x100], 0x007a93d8:i32[-0x100..0x100], 0x0082fcb0:u32{=0xa06100,0xa06300,0xa27000,0xa27200,0xa28000}, 0x00826d25*8/4:u32, 0x00829298:u32{=0xffffffff,0,1}, 0x008292a0:u32[0..0x3ff], 0x008292a4:u32[0..0x3ff], 0x0082939c:u32{=0xffffffff,0,1}, 0x008293a4:u32[0..0x3ff], 0x008293a8:u32[0..0x3ff], 0x00a562e9:u8{=0}, 0x00829704:u32{=0xfffffffe}, 0x007aafd3:u8{=0xff,0xff,0,1}, 0x008293fc:u8{=0,0xff}, 0x00824566:u8{=0,1,0x17}, 0x007ad894:u32[0..16], 0x0066a66c:u8, 0x00826d11:ptr[0x60]:bytes}")
