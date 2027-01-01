#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kOptionsBlock = 0x007ab028;      // g_wGState_BlockStart_VersionWord
static const uint32_t kOptionsBlockEnd = 0x007c2e70;   // g_wGameFlow_ResumeStageFromSave
static const uint32_t kCurrentDescriptor = 0x00826d11; // g_dwFileIO_CurrentDescPtr
static const uint32_t kF1gstateSav = 0x00826e62;       // "f1gstate.sav"
static const uint32_t kNotRestoredMsgBox = 0x00826f8a; // g_abGState_NotRestoredMsgBox

static __declspec(noinline) uint32_t BlockSize(uint32_t end, uint32_t start)
{
    return end - start;
}

// Reads the options block from the file of the current descriptor. A file starting with word 0x3a is
// converted by 0x0052f971, otherwise it is copied into the block. The saved resolution mode is written
// back to the current mode and device record 0's chosen mode. Then the joystick poll mask and active
// slots are refreshed, the replay snap buffer is rebuilt when length / 3 changed, and the time step is
// updated from the frame rate. Returns CF set and shows the message box on failure.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0052f7ad
void __cdecl GState_ReadOptionsBlockFromFile_CF(gp4::Regs* r)
{
    gp4::call_regs(0x0054acd3, *r);  // NetLink_EnterBusySection_CF
    if (!(r->eflags & gp4::flags::CF)) {
        return;
    }

    const uint32_t size = BlockSize(kOptionsBlockEnd, kOptionsBlock);
    bool showError = false;
    r->eax = size;
    gp4::call_regs(0x00538a77, *r);  // ImmFixed_ReserveAtTop_OrShowError_CF
    if (r->eflags & gp4::flags::CF) {
        showError = true;
    } else {
        const uint32_t desc = GP4_GLOBAL(uint32_t, kCurrentDescriptor);
        r->esi = desc;
        GP4_GLOBAL(uint32_t, desc + 0x38u) = r->eax;
        gp4::call_regs(0x00535d14, *r);  // File_ReadIntoDescriptor
        const bool readFailed = (r->eflags & gp4::flags::CF) != 0;
        showError = readFailed;
        if (!readFailed) {
            const uint32_t savedMode = GP4_GLOBAL(uint32_t, 0x007ad87c);
            const uint32_t desc2 = GP4_GLOBAL(uint32_t, kCurrentDescriptor);
            r->esi = GP4_GLOBAL(uint32_t, desc2 + 0x38u);
            r->edi = kOptionsBlock;
            if (GP4_GLOBAL(uint16_t, r->esi) == 0x003au) {
                gp4::call_regs(0x0052f971, *r);  // GState_ConvertOldFormat3A_ESI_EDI
            } else {
                const uint32_t n = BlockSize(kOptionsBlockEnd, kOptionsBlock);
                const uint32_t src = r->esi;
                r->ecx = n;
                for (uint32_t i = 0; i < n; ++i) {
                    GP4_GLOBAL(uint8_t, kOptionsBlock + i) = GP4_GLOBAL(uint8_t, src + i);
                }
                r->ecx = 0u;
                r->esi = src + n;
                r->edi = kOptionsBlock + n;
            }
            GP4_GLOBAL(uint32_t, 0x007ad87c) = savedMode;
            GP4_GLOBAL(uint32_t, 0x007ad870) = savedMode;
            if (GP4_GLOBAL(uint32_t, kCurrentDescriptor) == kF1gstateSav) {
                GP4_GLOBAL(uint8_t, 0x007a97a3) = 0xffu;
            }
            gp4::call_regs(0x0052beab, *r);  // JoyCal_GetDevA_XYCalibrated_RetEAX
            GP4_GLOBAL(uint32_t, 0x007a93c8) = r->eax;
            GP4_GLOBAL(uint8_t, 0x007a9796) = 0u;
            gp4::call_regs(0x0054851d, *r);  // Entry_CountActiveSlots
            gp4::call_regs(0x005312b7, *r);  // GfxCalib_GetReapplyFlag_RetEAX
            if (r->eax != 0u) {
                gp4::call_regs(0x00531025, *r);  // GfxCalib_ReplaceUnlistedChosenModes
                gp4::call_regs(0x0053162a, *r);  // GfxDetail_RebuildAutoProfileAndApply
                gp4::call_regs(0x00530774, *r);  // Gfx_GetCurrentResolutionMode_RetEAX
            }
            const uint32_t seconds = GP4_GLOBAL(uint16_t, 0x007ad88c);
            r->edx = 0u;
            r->ecx = 3u;
            r->eax = seconds;
            const uint32_t quotient = r->eax / 3u;
            r->edx = r->eax % 3u;
            r->eax = quotient;
            if (GP4_GLOBAL(uint32_t, 0x007a8e1c) != r->eax) {
                gp4::call_regs(0x00537508, *r);  // ReplaySnap_ReallocBufferAndInitLayout
            }
            gp4::call_regs(0x00530012, *r);  // Cfg_UpdateTimeStepFromFrameRate
            r->eflags &= ~gp4::flags::CF;
        }
        const uint32_t savedFlags = r->eflags;
        r->eax = size;
        gp4::call_regs(0x00538a24, *r);  // ImmFixed_ReleaseAtTop_EAXsize_CF
        r->eflags = savedFlags;
    }

    if (showError) {
        r->eax = 0x000002feu;
        gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
        r->esi = kNotRestoredMsgBox;
        gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
        r->eflags |= gp4::flags::CF;
    }

    const uint32_t resultFlags = r->eflags;
    gp4::call_regs(0x0054ad3c, *r);  // NetLink_LeaveBusySection
    r->eflags = resultFlags;
}
GP4_IMPL(0x0052f7ad, GState_ReadOptionsBlockFromFile_CF,
         "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54acd3+0x538a77+0x535d14+0x52f971+0x52beab+0x54851d+0x5312b7+0x531025+0x53162a+0x530774+0x537508+0x530012+0x538a24+0x53c8c8+0x54ad3c; gfields={0x007a8e1c:u32{=0,1,2}, 0x007ad88c:u16{=0,1,2,3,4,6}, 0x007ad87c:u32{=0,1,2}, 0x007a97a3:u8{=0,0xff}, 0x00826d11:u32{=0x826e62,0x826f1a}}")
