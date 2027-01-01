#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kInProgress = 0x008270ca;  // g_bGfxCalib_InProgress
enum { kTestedSlots = 6, kFrameTimes = 0x28 };

static __declspec(noinline) void CalcBlockSizes(gp4::Regs* r)
{
    gp4::call_regs(0x00538a96, *r);  // MemBlocks_CalcSizesForCurrentSettings
}

// Calibrates the resolution in use: marks its slot as tested, plays the calibration replay, stores the frame time and
// builds the automatic detail profile from it. The registers are kept (pushal/popal).
// FUNCTION: GP4 0x005313ed
void __cdecl GfxCalib_RunForCurrentModeAndSave(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    GP4_GLOBAL(uint8_t, kInProgress) = 0xff;
    gp4::call_regs(0x00530774, regs);  // Gfx_GetCurrentResolutionMode_RetEAX
    gp4::call_regs(0x005313bd, regs);  // GfxCalib_FindRecordAndSlotByModeId_EAX_CF
    const uint32_t record = regs.ebx;
    const uint32_t slot = regs.edx;
    regs.ecx = slot;
    regs.eax = 1u << (slot & 31);
    GP4_GLOBAL(uint8_t, record + kTestedSlots) |= static_cast<uint8_t>(regs.eax);
    gp4::call_regs(0x00530dda, regs);  // GfxDetail_LoadCalibTestSettingsToActive
    CalcBlockSizes(&regs);
    gp4::call_regs(0x005134c4, regs);  // GfxCalib_LoadAndPlayCalibReplay_CF
    regs.eax = GP4_GLOBAL(uint32_t, 0x007a8df0);  // g_nGfxCalib_MeasuredFrameTime_fx16
    GP4_GLOBAL(uint32_t, record + slot * 4 + kFrameTimes) = regs.eax;
    gp4::call_regs(0x0053162a, regs);  // GfxDetail_RebuildAutoProfileAndApply
    gp4::call_regs(0x005303f7, regs);  // GfxDetail_CopyProfileToActiveSettings
    CalcBlockSizes(&regs);
    gp4::call_regs(0x00530012, regs);  // Cfg_UpdateTimeStepFromFrameRate
    GP4_GLOBAL(uint8_t, kInProgress) = 0;
    gp4::call_regs(0x0053118d, regs);  // SaveGConfigTxt
    r->eflags = regs.eflags;
}
GP4_IMPL(0x005313ed, GfxCalib_RunForCurrentModeAndSave, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+sel_00531859; model=0x530dda+0x538a96+0x5134c4+0x53162a+0x5303f7+0x53118d")
