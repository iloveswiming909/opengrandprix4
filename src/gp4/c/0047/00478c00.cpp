#include <gp4/gp4.h>

#define DAT_00a662dc GP4_GLOBAL(uint32_t, 0x00a662dc)
#define g_nGfxCard_DetectedPerfLevel GP4_GLOBAL(int32_t, 0x00a4a2a8)
#define DAT_00abc0f0 GP4_GLOBAL(int32_t, 0x00abc0f0)
#define DAT_007ad830 GP4_GLOBAL(int8_t, 0x007ad830)
#define g_nGfx_CurrentResolutionMode GP4_GLOBAL(int32_t, 0x007ad87c)
#define DAT_007ad84c GP4_ARRAY(int8_t, 0x007ad84c)
#define g_bGfxCalib_TestRunActive GP4_GLOBAL(uint8_t, 0x0082fd31)
#define g_bGfxCalib_RepeatTestRequest GP4_GLOBAL(uint8_t, 0x0082fd32)
#define g_nGfxAuto_TargetFrameRate_8to60 GP4_GLOBAL(int32_t, 0x007a8df4)
#define g_anGfxAuto_TestedFpsByPerfLevel_8 GP4_ARRAY(int32_t, 0x00a4a2e0)
#define g_anGfxAuto_DefaultFpsByPerfLevel_8 GP4_ARRAY(int32_t, 0x00642bf4)
#define DAT_007ad650 GP4_GLOBAL(int32_t, 0x007ad650)
#define g_nGfxDetail_ActiveFrameRate GP4_GLOBAL(int32_t, 0x007ad810)

// Records the frame rate just measured for the tested performance level, then either asks for another
// test at a different level or settles on the best one and sets the frame rate (after gp4-decomp's note, deoka31).
// Written as a register routine: callers read the ecx and edx left behind.
// FUNCTION: GP4 0x00478c00
void __cdecl GfxCalib_StoreTestedFpsAndPickPerfLevel(gp4::Regs* r) {
    uint32_t packed = DAT_00a662dc;
    int level = packed & 0xf;
    if (level == 9) level = g_nGfxCard_DetectedPerfLevel;
    if (level < 2) level = 2;
    else if (level > 6) level = 6;

    int offset;
    if (DAT_00abc0f0 == 1) offset = DAT_007ad830;
    else offset = DAT_007ad84c[g_nGfx_CurrentResolutionMode * 4];

    int tested = level - offset;
    if (tested < 0) tested = 0;
    else if (tested > 7) tested = 7;

    uint32_t outEcx = r->ecx;
    uint32_t outEdx = offset;
    if (g_bGfxCalib_TestRunActive == 1) {
        g_bGfxCalib_TestRunActive = 2;
        if (offset == 0) {
            for (int i = 0; i < 8; i++) g_anGfxAuto_TestedFpsByPerfLevel_8[i] = 0;
            outEcx = 0;
        }
    }

    int fps = g_nGfxAuto_TargetFrameRate_8to60;
    g_anGfxAuto_TestedFpsByPerfLevel_8[tested] = fps;
    if (offset == 0) {
        int next = (fps - g_anGfxAuto_DefaultFpsByPerfLevel_8[tested]) / 3 + tested;
        outEdx = next;
        if (next < 2) next = 2;
        else if (next > 6) next = 6;
        outEcx = next;
        if (next == tested) {
            fps = g_anGfxAuto_TestedFpsByPerfLevel_8[tested];
            DAT_00a662dc = (packed & 0xff0) + tested;
        } else {
            if (g_anGfxAuto_TestedFpsByPerfLevel_8[next] == 0) {
                DAT_00a662dc = (packed & 0xff0) + next;
                g_bGfxCalib_RepeatTestRequest = 1;
                r->eax = 0;
                r->ecx = outEcx;
                r->edx = outEdx;
                return;
            }
            int delta = next - tested;
            outEdx = delta >> 31;
            if (delta < 0) delta = -delta;
            if (delta > 1) {
                int middle = (next + tested) / 2;
                outEdx = 0;
                outEcx = g_anGfxAuto_TestedFpsByPerfLevel_8[middle];
                if (outEcx == 0) {
                    DAT_00a662dc = (packed & 0xff0) + middle;
                    g_bGfxCalib_RepeatTestRequest = 1;
                    r->eax = middle;
                    r->ecx = 0;
                    r->edx = 0;
                    return;
                }
            }
            int bestDiff = 0x3c;
            int best = 4;
            for (int i = 2; i <= 6; i++) {
                if (g_anGfxAuto_TestedFpsByPerfLevel_8[i] != 0) {
                    int diff = g_anGfxAuto_TestedFpsByPerfLevel_8[i] - g_anGfxAuto_DefaultFpsByPerfLevel_8[i];
                    outEdx = diff >> 31;
                    if (diff < 0) diff = -diff;
                    if (diff <= bestDiff) {
                        bestDiff = diff;
                        best = i;
                    }
                }
            }
            outEcx = 7;
            fps = g_anGfxAuto_TestedFpsByPerfLevel_8[best];
            DAT_00a662dc = (packed & 0xff0) + best;
        }
    }

    if (fps < 8) fps = 8;
    else if (fps > 0x3c) fps = 0x3c;
    DAT_007ad650 = fps;
    g_nGfxDetail_ActiveFrameRate = fps;
    g_nGfxAuto_TargetFrameRate_8to60 = fps;
    r->eax = fps;
    r->ecx = outEcx;
    r->edx = outEdx;
}
GP4_IMPL(0x00478c00, GfxCalib_StoreTestedFpsAndPickPerfLevel, "regs(ecx:u32) -> (eax, ecx, edx); gfields={0x00a662dc:u32{0,1,2,3,4,5,6,9,0x109,0x342}, 0x00a4a2a8:i32[0..9], 0x00abc0f0:u32{=0,1}, 0x007ad830:u8{=0,0,0,1,2,7,0xff,0xfe}, 0x007ad87c:u32{=0,1,2,3}, 0x007ad84c*4/4:u8{=0,0,0,1,2,7,0xff,0xfe}, 0x0082fd31:u8{=0,1,2}, 0x0082fd32:u8, 0x007a8df4:i32[0..75], 0x00a4a2e0*8/4:i32{=0,0,5,20,30,45,70}, 0x00642bf4*8/4:i32[0..60]}")
