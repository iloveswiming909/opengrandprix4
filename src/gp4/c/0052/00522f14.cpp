#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kIsD3DMode = 0x007ad869;       // g_bGfx_D3DModeFlag_AlwaysFF
static const uint32_t kPrecalcRequests = 0x00874b6c;  // three flags

// Resets the state of the frame loop when a session is entered.
// FUNCTION: GP4 0x00522f14
void __cdecl Session_ResetFrameStateOnEntry(gp4::Regs* r)
{
    gp4::call_regs(0x00527453, *r);  // Fpu_InitAndBuildRoundDownControlWord
    GP4_GLOBAL(uint8_t, 0x007ad8ae) = 0xff;
    r->eax = GP4_GLOBAL(uint8_t, kIsD3DMode) != 0 ? 0x700 : 0;
    GP4_GLOBAL(uint32_t, 0x0096a3b4) = r->eax;  // g_dwTexId_D3DBankOffset
    GP4_GLOBAL(uint8_t, 0x0088fdd6) = 0xff;     // g_bSession_IsResumedEntry
    GP4_GLOBAL(uint32_t, 0x00875428) = 0xffffffff;
    GP4_GLOBAL(uint32_t, 0x00874fb8) = 0;
    if (GP4_GLOBAL(uint8_t, 0x007ad844) == 0xff) {
        GP4_GLOBAL(uint32_t, 0x00874fb8) = 1;
    }
    GP4_GLOBAL(uint32_t, 0x00934e94) = 0;
    GP4_GLOBAL(uint32_t, 0x006f2bfc) = 0;  // g_nRaceLoop_FrameCounter
    GP4_GLOBAL(uint32_t, 0x0088ff40) = 0;  // g_nTvDirIcon_ShowUntilTime
    gp4::call_regs(0x0040857f, *r);  // Session_OnEntry_LimitLaunchCtrlAndResetHudState
    gp4::call_regs(0x0051ae07, *r);  // Cockpit_SetDefaultViewTypeOnSessionEntry
    GP4_GLOBAL(uint32_t, 0x00865c14) = 0;  // g_nLodCarList_Count
    gp4::call_regs(0x00553941, *r);  // Particles_ResetAll
    gp4::call_regs(0x00525270, *r);  // TrackCam_ResetState
    GP4_GLOBAL(uint8_t, 0x008914e0) = 0;         // g_bNetSync_LocalKeyFlags
    if (GP4_GLOBAL(uint8_t, 0x007a93b7) != 0) {  // g_bNetLink_DataMismatch
        gp4::call_regs(0x0052342b, *r);          // Session_EmptyHook_RetStub
    }
    GP4_GLOBAL(uint8_t, 0x007a93b7) = 0;
    gp4::call_regs(0x00518407, *r);  // Sound_CalcVolumeScalesFromSettings
    gp4::call_regs(0x00510f2e, *r);  // ScreenFade_CalcStepCountFromTimeStep
    gp4::call_regs(0x005515bc, *r);  // GfxDetail_BuildActiveMasksFromSettings
    GP4_GLOBAL(uint8_t, 0x006f2c29) = 0;  // g_bFFB_ZeroedWhilePausedLatch
    const uint32_t mode = GP4_GLOBAL(uint8_t, 0x007aafd4) != 0 ? 1 : 2;  // driverStatusEnabled
    r->eax = (r->eax & 0xffffff00u) | mode;
    GP4_GLOBAL(uint8_t, 0x007a9796) = static_cast<uint8_t>(mode);
    gp4::call_regs(0x0051dbf1, *r);  // ControlAxes_BindActiveSetToCalRecords
    gp4::call_regs(0x005516a6, *r);  // GfxDetail_SetSlotMasks_IfFlag7ab754_NoReader
    // The original tests this flag and does nothing with it.
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic8(GP4_GLOBAL(uint8_t, 0x007aafd4)));
    gp4::call_regs(0x0050ad28, *r);  // Light_RebuildSunVectorAndTables
    gp4::call_regs(0x0051ff93, *r);  // Cam_ResetMainTrackSegToFirstSeg
    gp4::call_regs(0x00551848, *r);  // TrackBuild_SetBufferPtrs_NoReader
    gp4::call_regs(0x0051fedd, *r);  // Session_ClearStateBlock852d2c
    GP4_GLOBAL(uint16_t, 0x007c2e94) = 0x8000;  // g_wRace_PlayerRetiredWingDamageCode
    GP4_GLOBAL(uint32_t, 0x00852d30) = 0;       // g_dwPlayerCar_ResolvedCarPtrCopy
    gp4::call_regs(0x0051ff02, *r);  // JoyAxis_ResetCurrentToCenter
    if (GP4_GLOBAL(uint8_t, kPrecalcRequests) == 0xff) {
        gp4::call_regs(0x00551988, *r);  // TrackBuild_RemovedPrecalc_RetStub
        GP4_GLOBAL(uint8_t, kPrecalcRequests) = 0;
    }
    if (GP4_GLOBAL(uint8_t, kPrecalcRequests + 1) == 0xff) {
        gp4::call_regs(0x0055198c, *r);  // TrackSideObj_PrecalcAllMarkedSegs
        GP4_GLOBAL(uint8_t, kPrecalcRequests + 1) = 0;
    }
    const uint8_t request = GP4_GLOBAL(uint8_t, kPrecalcRequests + 2);
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(request, 0xffu));
    if (request == 0xff) {
        GP4_GLOBAL(uint8_t, kPrecalcRequests + 2) = 0;
    }
}
GP4_IMPL(0x00522f14, Session_ResetFrameStateOnEntry, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x527453+0x40857f+0x51ae07+0x553941+0x525270+0x52342b+0x518407+0x510f2e+0x5515bc+0x51dbf1+0x5516a6+0x50ad28+0x51ff93+0x551848+0x51fedd+0x51ff02+0x551988+0x55198c; gfields={0x007ad869:u8{=0,0xff}, 0x007ad844:u8{=0,0xff}, 0x007a93b7:u8{=0,0xff}, 0x007aafd4:u8{=0,0xff}, 0x00874b6c:u8{=0,0xff}, 0x00874b6d:u8{=0,0xff}, 0x00874b6e:u8{=0,0xff}}")
