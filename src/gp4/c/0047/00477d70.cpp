#include <gp4/gp4.h>

#define g_anGfxCfg_Settings_0x11f GP4_GLOBAL(int32_t, 0x00a662b8)
#define g_dwGfxDetail_UsingModeProfile GP4_GLOBAL(uint32_t, 0x00a4a2d4)
#define DAT_00a662dc GP4_GLOBAL(uint32_t, 0x00a662dc)
#define g_nGfxCard_DetectedPerfLevel GP4_GLOBAL(int32_t, 0x00a4a2a8)
#define DAT_00abc0f0 GP4_GLOBAL(int32_t, 0x00abc0f0)
#define DAT_007ad830 GP4_GLOBAL(int8_t, 0x007ad830)
#define g_nGfx_CurrentResolutionMode GP4_GLOBAL(int32_t, 0x007ad87c)
#define DAT_007ad650 GP4_GLOBAL(int32_t, 0x007ad650)
#define g_nGfxDetail_ActiveFrameRate GP4_GLOBAL(int32_t, 0x007ad810)
#define g_nGfxAuto_TargetFrameRate_8to60 GP4_GLOBAL(int32_t, 0x007a8df4)
#define DAT_00642bf0 GP4_GLOBAL(uint8_t*, 0x00642bf0)

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_anGfxCfg_Settings_0x11f, g_dwGfxDetail_UsingModeProfile, g_nGfxCard_DetectedPerfLevel, g_nGfx_CurrentResolutionMode, g_nGfxDetail_ActiveFrameRate, g_nGfxAuto_TargetFrameRate_8to60.
// The callers read ecx and edx after the call, so each path leaves them (and hands the clamp
// routine) the values the original holds at its exit.
// FUNCTION: GP4 0x00477d70
void __cdecl GfxAuto_BuildDetailProfileForPerfLevel(gp4::Regs* r) {
    int32_t skip = g_anGfxCfg_Settings_0x11f;
    if (skip != 0 || g_dwGfxDetail_UsingModeProfile != 0) {
        r->eax = (uint32_t)skip;
        r->ecx = 0;
        return;
    }

    int32_t level = (int32_t)(DAT_00a662dc & 0xf);
    if (level == 9) level = g_nGfxCard_DetectedPerfLevel;

    int32_t modeLevel;
    if (DAT_00abc0f0 == 1) modeLevel = DAT_007ad830;
    else modeLevel = GP4_ARRAY(int8_t, 0x007ad84c)[g_nGfx_CurrentResolutionMode * 4];

    int32_t detail = level - modeLevel;
    if (detail < 0) detail = 0;
    else if (detail > 7) detail = 7;

    int32_t fps = GP4_ARRAY(int32_t, 0x00a4a2e0)[detail];
    if (fps == 0) {
        int32_t step = level - detail;
        int32_t tested = GP4_ARRAY(int32_t, 0x00a4a2e0)[level];
        if (tested != 0) fps = tested + step * 4;
        else fps = GP4_ARRAY(int32_t, 0x00642bf4)[level] + step * 4;
    }
    if (fps < 8) fps = 8;
    else if (fps > 0x3c) fps = 0x3c;

    DAT_007ad650 = fps;
    g_nGfxDetail_ActiveFrameRate = fps;
    g_nGfxAuto_TargetFrameRate_8to60 = fps;

    DAT_00642bf0[0x28] = 0;
    DAT_00642bf0[0x29] = 0xff;
    DAT_00642bf0[0x2a] = 0;
    DAT_00642bf0[0x1c] = 3;
    DAT_00642bf0[0x1d] = 0xff;
    DAT_00642bf0[0x1e] = 0xff;
    DAT_00642bf0[0x1f] = 0xff;
    DAT_00642bf0[0x24] = 0xff;
    DAT_00642bf0[0x26] = 1;
    DAT_00642bf0[0x2c] = 0;
    DAT_00642bf0[0x2d] = 1;
    DAT_00642bf0[0x2e] = 0;
    DAT_00642bf0[0x2f] = 0;
    DAT_00642bf0[0x30] = 0;
    DAT_00642bf0[0x31] = 0;
    DAT_00642bf0[0x32] = 0;
    DAT_00642bf0[0x33] = 0;
    DAT_00642bf0[0x34] = 0;
    DAT_00642bf0[0x35] = 0;
    DAT_00642bf0[0x36] = 0;

    r->eax = (uint32_t)(detail - 1);
    r->ecx = 0;
    r->edx = ((uint32_t)DAT_00642bf0 & 0xffffff00u) | 3;

    switch (detail) {
    case 1:
        DAT_00642bf0[0x36] = 1;
        r->eax = (uint32_t)DAT_00642bf0;
        break;
    case 2:
        DAT_00642bf0[0x2c] = 0;
        DAT_00642bf0[0x2e] = 0;
        DAT_00642bf0[0x35] = 1;
        DAT_00642bf0[0x36] = 1;
        r->eax = r->ecx = r->edx = (uint32_t)DAT_00642bf0;
        break;
    case 3:
        DAT_00642bf0[0x2c] = 0;
        DAT_00642bf0[0x2d] = 1;
        DAT_00642bf0[0x2e] = 1;
        DAT_00642bf0[0x30] = 1;
        DAT_00642bf0[0x31] = 1;
        DAT_00642bf0[0x35] = 1;
        DAT_00642bf0[0x36] = 2;
        DAT_00642bf0[0x2f] = 1;
        r->eax = r->ecx = r->edx = (uint32_t)DAT_00642bf0;
        break;
    case 4:
        DAT_00642bf0[0x2c] = 1;
        DAT_00642bf0[0x2d] = 1;
        DAT_00642bf0[0x2e] = 2;
        DAT_00642bf0[0x30] = 2;
        DAT_00642bf0[0x31] = 1;
        DAT_00642bf0[0x35] = 2;
        DAT_00642bf0[0x36] = 2;
        DAT_00642bf0[0x2f] = 1;
        r->eax = r->ecx = r->edx = (uint32_t)DAT_00642bf0;
        break;
    case 5:
        DAT_00642bf0[0x2c] = 2;
        DAT_00642bf0[0x2d] = 1;
        DAT_00642bf0[0x2e] = 2;
        DAT_00642bf0[0x30] = 2;
        DAT_00642bf0[0x31] = 2;
        DAT_00642bf0[0x32] = 1;
        DAT_00642bf0[0x34] = 0;
        DAT_00642bf0[0x35] = 2;
        DAT_00642bf0[0x36] = 3;
        DAT_00642bf0[0x2f] = 2;
        r->eax = 2;
        r->ecx = r->edx = (uint32_t)DAT_00642bf0;
        break;
    case 6:
        DAT_00642bf0[0x2c] = 2;
        DAT_00642bf0[0x2d] = 2;
        DAT_00642bf0[0x2e] = 2;
        DAT_00642bf0[0x30] = 2;
        DAT_00642bf0[0x31] = 2;
        DAT_00642bf0[0x32] = 1;
        DAT_00642bf0[0x33] = 1;
        DAT_00642bf0[0x34] = 0;
        DAT_00642bf0[0x35] = 2;
        DAT_00642bf0[0x36] = 4;
        DAT_00642bf0[0x2f] = 2;
        r->eax = 2;
        r->ecx = r->edx = (uint32_t)DAT_00642bf0;
        break;
    case 7:
        DAT_00642bf0[0x2c] = 2;
        DAT_00642bf0[0x2d] = 2;
        DAT_00642bf0[0x2e] = 3;
        DAT_00642bf0[0x30] = 2;
        DAT_00642bf0[0x31] = 3;
        DAT_00642bf0[0x32] = 1;
        DAT_00642bf0[0x33] = 2;
        DAT_00642bf0[0x34] = 1;
        DAT_00642bf0[0x35] = 2;
        DAT_00642bf0[0x36] = 4;
        DAT_00642bf0[0x2f] = 3;
        r->eax = r->ecx = (uint32_t)DAT_00642bf0;
        r->edx = (r->eax & 0xffffff00u) | 3;
        break;
    }
    gp4::call_regs(0x004789f0, *r);
}
GP4_IMPL(0x00477d70, GfxAuto_BuildDetailProfileForPerfLevel, "regs(edx:u32) -> (eax, ecx, edx); gfields={0x00a662b8:u32{=0,0,0,1}, 0x00a4a2d4:u32{=0,0,0,1}, 0x00a662dc:u32[0..31], 0x00a4a2a8:i32[0..8], 0x00abc0f0:u32{=0,1}, 0x007ad830:u8[0..8], 0x007ad87c:i32[0..3], 0x007ad84c*4/4:u32[0..8], 0x00a4a2e0*16/4:u32{=0,0,5,30,70}, 0x00642bf4*16/4:i32[0..70], 0x00642bf0:ptr[0x40]:bytes}")
