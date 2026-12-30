#include <gp4/gp4.h>

#define g_dwGfxAuto_FrameRateInitDone GP4_GLOBAL(int32_t, 0x00a4a2dc)
#define DAT_00a662dc GP4_GLOBAL(uint32_t, 0x00a662dc)
#define g_nGfxCard_DetectedPerfLevel GP4_GLOBAL(int32_t, 0x00a4a2a8)
#define g_nGfxAuto_TargetFrameRate_8to60 GP4_GLOBAL(int32_t, 0x007a8df4)

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_dwGfxAuto_FrameRateInitDone, g_nGfxAuto_TargetFrameRate_8to60, g_nGfxCard_DetectedPerfLevel.
// FUNCTION: GP4 0x00477cf0
int __cdecl GfxAuto_InitTargetFrameRateFromPerfLevel_Once() {
    if (g_dwGfxAuto_FrameRateInitDone == 0) {
        int32_t idx = (int32_t)(DAT_00a662dc & 0xf);
        if (idx == 9) idx = g_nGfxCard_DetectedPerfLevel;
        if (idx < 0) idx = 0;
        else if (idx > 7) idx = 7;
        int32_t v = GP4_ARRAY(int32_t, 0x00a4a2e0)[idx];
        if (v == 0) v = GP4_ARRAY(int32_t, 0x00642bf4)[idx];
        if (v < 8) v = 8;
        else if (v > 0x3c) v = 0x3c;
        int32_t* p = &GP4_GLOBAL(int32_t, 0x007ad650);
        for (int i = 8; i != 0; --i) {
            *p = v;
            p += 14;
        }
        g_nGfxAuto_TargetFrameRate_8to60 = v;
        int r = gp4::cdecl_<0x004789f0, int>();
        g_dwGfxAuto_FrameRateInitDone = 1;
        return r;
    }
    return g_dwGfxAuto_FrameRateInitDone;
}
GP4_IMPL(0x00477cf0, GfxAuto_InitTargetFrameRateFromPerfLevel_Once, "cdecl() -> i32; gfields={0x00a4a2dc:u32{=0,1}, 0x00a4a2a8:i32[-3..12], 0x00a662dc:u32{=9,9,9,0,3,7,8,0x15,0xf}, 0x00a4a2e0*8/4:i32{=0,0,3,8,30,60,75}, 0x00642bf4*8/4:i32{=5,8,30,60,90}}; maxinsn=100000000; wall=3600")
