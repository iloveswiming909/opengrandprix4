#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kDescriptor = 0x00827db9;  // ".HO?"
static const uint32_t kSaveBuffer = 0x007a93e0;  // g_dwSaveBuf_BasePtr
static const uint32_t kLapCount = 0x00830bac;    // g_nDatalogging_LapCount
// Place of g_bSave_HotLapWithoutPerfData in the save buffer, whose first block starts at 0x007ad890.
static const uint32_t kNoPerfDataOffset = 0x007c2e73 - 0x007ad890;

static void RunLoadDialog(gp4::Regs* r)
{
    const uint32_t descriptor = kDescriptor;
    GP4_GLOBAL(uint32_t, descriptor + 0x34) = 0x2dd;  // title text
    GP4_GLOBAL(uint32_t, descriptor + 0x38) = GP4_GLOBAL(uint32_t, kSaveBuffer);
    GP4_GLOBAL(uint32_t, descriptor + 0x4c) = 0x4000;
    GP4_GLOBAL(uint8_t, descriptor + 0x50) = 0xe;
    GP4_GLOBAL(uint8_t, descriptor + 0x51) = 0;
    GP4_GLOBAL(uint8_t, descriptor + 0x52) = 0xff;
    GP4_GLOBAL(uint8_t, descriptor + 0x53) = 0xff;
    GP4_GLOBAL(uint8_t, descriptor + 0x54) = 0xff;
    GP4_GLOBAL(uint32_t, descriptor + 0x44) = GP4_GLOBAL(uint32_t, 0x007a93d4);  // g_dwSaveBuf_GlobalBlockSize
    GP4_GLOBAL(uint32_t, descriptor + 0x48) = GP4_GLOBAL(uint32_t, 0x007a93d8);  // g_dwSaveBuf_MaxSize
    r->esi = descriptor;
    gp4::call_regs(0x0052e1bc, *r);  // FileDlg_RunDialog_ESI
}

// Tells the 3D menu scene; the registers are kept (pushal/popal).
static __declspec(noinline) void NotifyScene(gp4::Regs* r)
{
    gp4::Regs saved = *r;
    const uint32_t args[1] = {0};
    gp4::call_regs_stdcall(0x00503530, saved, args);
    r->eflags = saved.eflags;
}

static __declspec(noinline) void ShowMessage(gp4::Regs* r, uint32_t message)
{
    r->esi = message;
    gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
}

// Loads a hot lap for the performance review and replays it to rebuild its data; the last lap is then loaded and marked.
// Returns CF set when there is nothing to show.
// FUNCTION: GP4 0x00531cc2
void __cdecl ReviewPerf_LoadHotLapAndExtractData_CF(gp4::Regs* r)
{
    RunLoadDialog(r);
    if (!(r->eflags & gp4::flags::CF)) {
        NotifyScene(r);
        gp4::call_regs(0x00535ccf, *r);  // File_ReadWithErrorBox_CF
        if (!(r->eflags & gp4::flags::CF)) {
            if (GP4_GLOBAL(uint8_t, GP4_GLOBAL(uint32_t, kSaveBuffer) + kNoPerfDataOffset) != 0) {
                ShowMessage(r, 0x00827da5);  // g_abHotLap_NoPerfDataMsgBox
            } else {
                ShowMessage(r, 0x00827d91);      // g_abHotLap_LoadedMsgBox
                gp4::call_regs(0x0051327f, *r);  // ReviewPerf_ResimulateLoadedHotLap_CF
                if (!(r->eflags & gp4::flags::CF)) {
                    r->eax = GP4_GLOBAL(uint32_t, kLapCount) - 1;
                    if (static_cast<int32_t>(r->eax) >= 0) {
                        gp4::call_regs(0x00537fb6, *r);  // Datalogging_LoadLapToWorkspace_EAX_CF
                        gp4::call_regs(0x005438a0, *r);  // Datalogging_ClearAllSelectFlags
                        const uint32_t lastLap = GP4_GLOBAL(uint32_t, kLapCount) - 1;
                        r->eax = 0x00830bb4 + lastLap * 0x20;  // g_abDatalogging_LapDir_40x0x20
                        GP4_GLOBAL(uint8_t, r->eax + 9) |= 0x80;
                        r->eflags &= ~gp4::flags::CF;
                        return;
                    }
                }
            }
        }
    }
    r->eflags |= gp4::flags::CF;
}
GP4_IMPL(0x00531cc2, ReviewPerf_LoadHotLapAndExtractData_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x52e1bc+0x535ccf+0x53c8c8+0x51327f+0x537fb6; gfields={0x0066a66c:u8, 0x00b2dd0c:nptr[0x100]:bytes, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,5,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}, 0x007a93e0:ptr[0x15600]:{0x155e3:u8{=0,0,0,1}}, 0x007a93d4:u32, 0x007a93d8:u32}")
