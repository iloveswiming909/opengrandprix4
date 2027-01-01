#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kNoCdBackground = 0x30d, kCarry = 1, kIntroOn = 0xff };
static char* const kText = GP4_ARRAY(char, 0x00823100);  // g_szMenuDraw_NumberTextBuf
#define g_bCmdLine_IntroEnabled GP4_GLOBAL(uint8_t, 0x0081d424)

// Writes a line of the log: a text and a number.
static __declspec(noinline) void LogNumber(gp4::Regs* r, uint32_t text, uint32_t value, bool hexadecimal)
{
    const gp4::Regs saved = *r;
    r->eax = value;
    r->esi = text;
    r->edi = reinterpret_cast<uint32_t>(kText);
    gp4::call_regs(0x0054d7c0, *r);  // Text_AppendStringWithCtrlCodes_ESI_EDI
    r->eax = value;
    if (hexadecimal) {
        gp4::call_regs(0x00546256, *r);  // Text_WriteHexDword_EAX_ToEDI
        *reinterpret_cast<char*>(r->edi) = 'h';
        r->edi++;
    } else {
        r->ebx &= 0xffff00ff;  // no leading zeros
        gp4::call_regs(0x0054642c, *r);  // Text_WriteDecimal_EAX_ToEDI
    }
    char* const end = reinterpret_cast<char*>(r->edi);
    end[0] = '\r';
    end[1] = '\n';
    end[2] = 0;
    r->esi = reinterpret_cast<uint32_t>(kText);
    gp4::call_regs(0x005373bf, *r);  // DebugLog_WriteString_ESI
    const uint32_t flags = r->eflags;
    *r = saved;
    r->eflags = flags;
}

static bool InitSubsystems(gp4::Regs* r)
{
    gp4::call_regs(0x0052f933, *r);  // GState_SetFileDescSizes
    gp4::call_regs(0x0052ac8f, *r);  // Clock_StoreStartupTime
    gp4::call_regs(0x0054beac, *r);  // SysInfo_QueryCpuRamAndOsVersion
    gp4::call_regs(0x0054e59e, *r);  // Timer_QPC_InitFrequency_CF
    if ((r->eflags & kCarry) != 0) return false;
    gp4::call_regs(0x005372de, *r);  // DebugLog_OpenGp3logTxt
    gp4::call_regs(0x0054bf31, *r);  // DebugLog_WriteCmdLineAndProcessorType
    gp4::call_regs(0x0054c746, *r);  // SpeedTest_MeasureMachineSpeedAtStartup
    gp4::call_regs(0x00537470, *r);  // MemBlocks_InitAtStartup
    gp4::call_regs(0x00538282, *r);  // Hotlap_SetupBuffers
    gp4::call_regs(0x00537e90, *r);  // DataLog_Setup
    gp4::call_regs(0x0053871d, *r);  // HandleHeap_InitCounterAndReset
    gp4::call_regs(0x00549d81, *r);  // CopyRects_ResetList
    r->eax = 0;
    gp4::call_regs(0x00549d26, *r);  // MenuScreen_FillWithColor_EAX
    gp4::call_regs(0x00531af3, *r);  // Gfx2D_RemovedInitStub_531af3
    gp4::call_regs(0x00539ecc, *r);  // MenuDraw_StartupInit_RetStub
    gp4::call_regs(0x00541e38, *r);  // ScreenFade_InitAtStartup_RetStub
    gp4::call_regs(0x00528114, *r);  // MenuAnim_ResetAllSlots
    gp4::call_regs(0x00534a9a, *r);  // JoyCal_ClearPromptLines_Thunk
    gp4::call_regs(0x0054faf7, *r);  // WinStack_ResetDepth
    gp4::call_regs(0x0053edda, *r);  // MenuMouse_SetMouseAvailable
    r->eax = GP4_GLOBAL(uint8_t, 0x008339ae);  // g_bSysCfg_InstallLevel
    LogNumber(r, 0x008337c7, r->eax, false);   // "Install level: "
    gp4::call_regs(0x00527cd7, *r);  // BmpBank_Init_RemovedStub_RetCF
    gp4::call_regs(0x005370bd, *r);  // CdDrive_FindCdRomAndSetCdPathLetter
    while (r->eax == 0) {
        r->eax = kNoCdBackground;
        gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
        gp4::call_regs(0x005369ae, *r);  // CdDrive_AskInsertCdRetryCancel_RetEAX
        if (r->eax != 0) return false;
        gp4::call_regs(0x005370bd, *r);  // CdDrive_FindCdRomAndSetCdPathLetter
    }
    gp4::call_regs(0x00509f00, *r);  // F1AudioData_CreateObjects
    if (r->eax != 0) {
        gp4::call_regs(0x00518a9a, *r);  // Sound_BuildVolumeToDsDbTable
        gp4::call_regs(0x005ae9a0, *r);  // FUN_005ae9a0
        if (r->eax == 0) return false;
        gp4::call_regs(0x005ae9a0, *r);  // FUN_005ae9a0
    }
    gp4::call_regs(0x00504760, *r);  // Bink_InitDone
    r->eflags = gp4::flags::sub8(g_bCmdLine_IntroEnabled, kIntroOn);  // a test without an effect
    gp4::call_regs(0x0052f5f1, *r);  // GState_LoadF1gstateSavAtStartup
    gp4::call_regs(0x00478120, *r);  // GfxCfg_ApplyMenuToggleBytesAndSave
    gp4::call_regs(0x0053162a, *r);  // GfxDetail_RebuildAutoProfileAndApply
    gp4::call_regs(0x0052f922, *r);  // Music_ForceVolumeZeroIfNoMusicSwitch
    gp4::call_regs(0x00530012, *r);  // Cfg_UpdateTimeStepFromFrameRate
    gp4::call_regs(0x0054ca5e, *r);  // Lang_Load3dFile
    gp4::call_regs(0x0054c164, *r);  // Lang_SetDefaultControlSetAndSessionNames
    gp4::call_regs(0x00507a20, *r);  // FUN_00507a20
    gp4::call_regs(0x0054481f, *r);  // PrinterMenu_UpdateForPrinterCount
    if (g_bCmdLine_IntroEnabled != kIntroOn) gp4::call_regs(0x0054c159, *r);  // Startup_ShowCopyrightBoxInsteadOfIntro
    gp4::call_regs(0x005347f9, *r);  // JoyMenu_DisableIfJoystickStuck
    gp4::call_regs(0x0054851d, *r);  // Entry_CountActiveSlots
    r->eax = GP4_GLOBAL(uint32_t, 0x00b1c7e8);
    LogNumber(r, 0x008337d7, r->eax, true);  // "Main thread id    : "
    r->eax = GP4_GLOBAL(uint32_t, 0x00b1c8b8);
    LogNumber(r, 0x008337ec, r->eax, true);  // "Game thread id    : "
    r->eax = GP4_GLOBAL(uint32_t, 0x00b1c884);
    LogNumber(r, 0x00833801, r->eax, true);  // "MM timer thread id: "
    return true;
}

// Starts every part of the game up. Returns 1, or 0 when it cannot run.
// FUNCTION: GP4 0x0054bb3d
void __cdecl GameStartup_InitAllSubsystems_RetOk(gp4::Regs* r)
{
    r->eax = InitSubsystems(r);
    GP4_GLOBAL(uint8_t, 0x007a8e0e) = 0;  // g_bStartup_InitInProgress
}
GP4_IMPL(0x0054bb3d, GameStartup_InitAllSubsystems_RetOk, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax); gfields={0x0081d424:u8{=0xff,0}, 0x008339ae:u8, 0x00b1c7e8:u32, 0x00b1c8b8:u32, 0x00b1c884:u32}; model=0x54e59e+0x549d26+0x54faf7+0x54d7c0+0x54642c+0x5373bf+0x5370bd+0x5369ae+0x509f00+0x5ae9a0+0x546256+0x52f933+0x52ac8f+0x54beac+0x5372de+0x54bf31+0x54c746+0x537470+0x538282+0x537e90+0x53871d+0x549d81+0x531af3+0x539ecc+0x541e38+0x528114+0x534a9a+0x53edda+0x527cd7+0x527f80+0x518a9a+0x504760+0x52f5f1+0x478120+0x53162a+0x52f922+0x530012+0x54ca5e+0x54c164+0x507a20+0x54481f+0x54c159+0x5347f9+0x54851d")
