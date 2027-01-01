#include <gp4/gp4.h>

#define g_nFpu_ScratchInt GP4_GLOBAL(int32_t, 0x006f2bf4)
#define g_dConst_2PowMinus14 GP4_GLOBAL(const double, 0x006f2b9c)

// A test loop of the programmers: finds the point for two fractions in a fixed four-sided figure and the fractions for
// that point again, without end. Nothing calls it.
// FUNCTION: GP4 0x00407ffb
void __cdecl TrackPos_QuadSolverSelfTest_EndlessLoop_Unused()
{
    static const int32_t kCornerX[4] = {0xc800, 0x19000, 0x1e000, 0x22600};
    static const int32_t kCornerZ[4] = {0xc800, 0x1c200, 0x19000, 0xfa00};
    for (int i = 0; i < 4; i++) {
        GP4_ARRAY(int32_t, 0x006279ac)[i] = kCornerX[i];  // g_anTrackPos_QuadCornerX_4
        GP4_ARRAY(int32_t, 0x006279cc)[i] = kCornerZ[i];  // g_anTrackPos_QuadCornerZ_4
    }
    for (;;) {
        g_nFpu_ScratchInt = GP4_GLOBAL(int32_t, 0x006279e4);  // g_nTrackPos_TestFracAlong_Fix14
        GP4_GLOBAL(double, 0x00627950) = g_nFpu_ScratchInt * g_dConst_2PowMinus14;  // g_dTrackPos_QuadFracAlong
        g_nFpu_ScratchInt = GP4_GLOBAL(int32_t, 0x006279e8);  // g_nTrackPos_TestFracAcross_Fix14
        GP4_GLOBAL(double, 0x00627958) = g_nFpu_ScratchInt * g_dConst_2PowMinus14;  // g_dTrackPos_QuadFracAcross
        gp4::Regs r = {};
        gp4::call_regs(0x00407ed5, r);  // TrackPos_QuadPointFromFractions_RetEAX_EDX_TestOnly
        gp4::call_regs(0x00407af6, r);  // TrackPos_SolveQuadFractions_Iterative
        GP4_GLOBAL(uint32_t, 0x006278bc) = r.eax;  // g_nTrackPos_SegEffLength
    }
}
GP4_IMPL(0x00407ffb, TrackPos_QuadSolverSelfTest_EndlessLoop_Unused, "cdecl() -> void; gfields={0x006279e4:i32, 0x006279e8:i32}; model=0x407ed5+0x407af6; stop=6")
