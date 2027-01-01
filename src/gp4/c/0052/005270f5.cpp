#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kViewOutside = 0x80, kViewOnCar = 0x40, kViewChase = 0x20 };

static __declspec(noinline) void Call(gp4::Regs* r, uint32_t routine)
{
    gp4::call_regs(routine, *r);
}

static __declspec(noinline) void ResolveSegments(gp4::Regs* r)
{
    gp4::call_regs(0x00527095, *r);  // Cam_ResolveMainAndPitSegFromCamSeg
}

static __declspec(noinline) void CalcHeading(gp4::Regs* r)
{
    gp4::call_regs(0x00526f21, *r);  // ViewDir_CalcVsTrackHeading_EDI
}

// Sets the camera up for the current kind of view: on the car, behind it, or beside the track.
// FUNCTION: GP4 0x005270f5
void __cdecl View_UpdateCameraForViewMode(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    regs.esi = GP4_GLOBAL(uint32_t, 0x00679d30);  // g_dwView_FocusCarPtr
    GP4_GLOBAL(uint32_t, 0x00679b64) = 0;  // g_nHorizonCalc_GroundAheadDY
    GP4_GLOBAL(uint32_t, 0x00679b70) = 0;  // g_nCam_StateMarker70_NoReader
    GP4_GLOBAL(uint32_t, 0x00679b74) = 0;  // g_nCam_StateMarker74_NoReader
    GP4_GLOBAL(uint32_t, 0x00679d2c) = 0;  // g_dwView_CockpitCarPtr
    GP4_GLOBAL(uint32_t, 0x00679be4) = 0;
    const uint8_t mode = GP4_GLOBAL(uint8_t, 0x0066d7a4);  // g_bView_Mode
    // A view from the car unless only bit 7 is set.
    if (!(mode & kViewOutside) || (mode & kViewOnCar)) {
        gp4::call_regs(0x00526787, regs);  // CarCam_UpdateView_CockpitOrOnCar
        ResolveSegments(&regs);
        CalcHeading(&regs);
    } else if (mode & kViewChase) {
        gp4::call_regs(0x00526ac7, regs);  // ChaseCam_SetupViewBehindFocusCar
        gp4::call_regs(0x005270d0, regs);  // ChaseCam_FindCamSegFromCamPos
        ResolveSegments(&regs);
        CalcHeading(&regs);
    } else {
        gp4::call_regs(0x00526da3, regs);  // TrackCam_SetupViewFromCurrentCamera
        ResolveSegments(&regs);
        gp4::call_regs(0x00526fae, regs);  // ViewDir_CalcVsTrackForTrackCam
    }
    gp4::call_regs(0x0052702d, regs);  // ViewDir_SelectUnusedOffset_NoReader
    gp4::call_regs(0x00527329, regs);  // Cam_CalcHorizonScreenY_NoReader
    r->eflags = regs.eflags;
}
GP4_IMPL(0x005270f5, View_UpdateCameraForViewMode, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x526787+0x527095+0x526f21+0x526ac7+0x5270d0+0x526da3+0x526fae+0x52702d+0x527329; gfields={0x0066d7a4:u8{=0,0x80,0xa0,0xc0,0x3f,0xbf,0x9f}, 0x00679d30:u32{=0x0066fef0,0x0067030c}}")
