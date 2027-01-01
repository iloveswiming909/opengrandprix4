#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kDeviceRecords = 0x00827160;  // g_abGfxCalib_DeviceRecords_3x0x3C
static const uint32_t kTestRunActive = 0x0082fd31;  // g_bGfxCalib_TestRunActive
static const uint32_t kRepeatTest = 0x0082fd32;     // g_bGfxCalib_RepeatTestRequest
enum { kRecordState = 5, kStateDone = 4 };

static __declspec(noinline) void RebuildProfile(gp4::Regs* r)
{
    gp4::call_regs(0x0053162a, *r);  // GfxDetail_RebuildAutoProfileAndApply
}

// Marks the first device as handled and saves the settings.
static __declspec(noinline) void FinishRecord(gp4::Regs* r)
{
    r->ebx = kDeviceRecords;
    GP4_GLOBAL(uint8_t, r->ebx + kRecordState) = kStateDone;
    gp4::call_regs(0x0053118d, *r);  // SaveGConfigTxt
}

// Runs the test until no repeat is asked for, and takes the frame rate from each result.
static void RunTests(gp4::Regs* r)
{
    GP4_GLOBAL(uint8_t, 0x0082741f) = 0xff;  // g_bGfxCalib_UserAcceptedPrompt_NoReader
    gp4::call_regs(0x00530bd3, *r);          // GfxCalib_ResetAllRecordsAndFrameTimes
    GP4_GLOBAL(uint8_t, kTestRunActive) = 1;
    do {
        RebuildProfile(r);
        GP4_GLOBAL(uint8_t, kRepeatTest) = 0;
        gp4::call_regs(0x0052fc9e, *r);  // GfxCalib_ApplySettingsAndRunTest
        r->eax = GP4_GLOBAL(uint32_t, 0x007a8df0);  // g_nGfxCalib_MeasuredFrameTime_fx16
        if (r->ecx < GP4_GLOBAL(uint32_t, 0x007a8dca)) {  // g_nGfx_MinFrameTime_fx16
            r->ecx = GP4_GLOBAL(uint32_t, 0x007a8dca);
        }
        if (r->ecx > GP4_GLOBAL(uint32_t, 0x007a8dce)) {  // g_nGfx_MaxFrameTime_fx16
            r->ecx = GP4_GLOBAL(uint32_t, 0x007a8dce);
        }
        gp4::call_regs(0x004126bc, *r);             // Math_Reciprocal16_Rounded_B
        GP4_GLOBAL(uint32_t, 0x007a8df4) = r->eax;  // g_nGfxAuto_TargetFrameRate_8to60
        gp4::call_regs(0x00478c00, *r);             // GfxCalib_StoreTestedFpsAndPickPerfLevel
    } while (GP4_GLOBAL(uint8_t, kRepeatTest) == 1);
    GP4_GLOBAL(uint8_t, kTestRunActive) = 0;
    RebuildProfile(r);
}

static __declspec(noinline) void ShowMessage(gp4::Regs* r, uint32_t message)
{
    r->esi = message;
    gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
}

// Offers the graphics calibration when the first device has not been tested yet.
// FUNCTION: GP4 0x0053081f
void __cdecl GfxCalib_PromptAndRunIfDevice0Untested(gp4::Regs* r)
{
    GP4_GLOBAL(uint8_t, 0x008270c9) = 0xff;  // g_bGfxCalib_PromptStarted
    GP4_GLOBAL(uint8_t, 0x008270ca) = 0xff;  // g_bGfxCalib_InProgress
    gp4::call_regs(0x00530ba4, *r);          // GfxCalib_IsRecord0Untested_RetEAX
    if (r->eax == 0) {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(0u));
        return;
    }
    ShowMessage(r, 0x008272df);  // g_abGfxCalib_AskCalibrateMsgBox
    if (r->eax == 0) {
        RunTests(r);
        FinishRecord(r);
    } else {
        ShowMessage(r, 0x00827307);  // g_abGfxCalib_CalibrateLaterHintMsgBox
        FinishRecord(r);
        GP4_GLOBAL(uint32_t, 0x00827421) = 0xffffffff;  // g_nGfxCalib_DeclinedMarker_NoReader
    }
}
GP4_IMPL(0x0053081f, GfxCalib_PromptAndRunIfDevice0Untested, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); model=0x530ba4+0x53c8c8+0x530bd3+0x53162a+0x52fc9e+0x4126bc+0x478c00+0x53118d; gfields={0x007a8dca:u32{=1,0x4444,0x10000}, 0x007a8dce:u32{=0x10000,0x20000,0x7fffffff}}")
