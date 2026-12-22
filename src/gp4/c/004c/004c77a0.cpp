#include <gp4/gp4.h>

#define trackIndex GP4_GLOBAL(int, 0x007ad894)
#define g_fWdt_DirectionalFogScalar GP4_GLOBAL(float, 0x00a71800)
#define g_fWdt_AmbientConstant GP4_GLOBAL(float, 0x00a71804)
#define g_fWdt_AmbientFogConstant GP4_GLOBAL(float, 0x00a71808)
#define g_fWdt_AmbientFogScalar GP4_GLOBAL(float, 0x00a7180c)
#define g_fWdt_AmbientLevelRebalance GP4_GLOBAL(float, 0x00a71810)
#define g_fWdt_DirectionalLevelRebalance GP4_GLOBAL(float, 0x00a71814)
#define g_fWdt_MinFogBright GP4_GLOBAL(float, 0x00a71818)
#define g_fWdt_FogWetScalar GP4_GLOBAL(float, 0x00a7181c)
#define g_fWdt_GreyBlueRampSplit GP4_GLOBAL(float, 0x00a71820)
#define g_fWdt_GreySkyScalar GP4_GLOBAL(float, 0x00a71824)
#define g_fWdt_Blue_R GP4_GLOBAL(float, 0x00a71828)
#define g_fWdt_Blue_G GP4_GLOBAL(float, 0x00a7182c)
#define g_fWdt_Blue_B GP4_GLOBAL(float, 0x00a71830)
#define g_fWdt_FarBlue_R GP4_GLOBAL(float, 0x00a71834)
#define g_fWdt_FarBlue_G GP4_GLOBAL(float, 0x00a71838)
#define g_fWdt_FarBlue_B GP4_GLOBAL(float, 0x00a7183c)
#define g_fWdt_FogBlueSkyLerpFactor GP4_GLOBAL(float, 0x00a71840)
#define g_fWdt_NearFarBlueSkyFactor GP4_GLOBAL(float, 0x00a71844)
#define g_fWdt_SkyColourCentreDeltaX GP4_GLOBAL(float, 0x00a71848)
#define g_fWdt_SkyColourCentreDeltaY GP4_GLOBAL(float, 0x00a7184c)
#define g_fWdt_SkyColourCentreDeltaZ GP4_GLOBAL(float, 0x00a71850)
#define g_fWdt_SkydomeHorizonHeight GP4_GLOBAL(float, 0x00a71854)
#define g_fWdt_SkydomeDomeHeight GP4_GLOBAL(float, 0x00a71858)
#define g_fWdt_SkydomeHorizonHeightForReflections GP4_GLOBAL(float, 0x00a7185c)

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004c77a0
int __cdecl Weather_SetLightingConfigDefaults() {
    int track = trackIndex;
    g_fWdt_DirectionalFogScalar = 1.0f;
    g_fWdt_AmbientConstant = 0.25f;
    g_fWdt_AmbientFogConstant = 0.75f;
    g_fWdt_AmbientFogScalar = 0.25f;
    g_fWdt_AmbientLevelRebalance = 0.5f;
    g_fWdt_DirectionalLevelRebalance = 1.5f;
    g_fWdt_MinFogBright = 0.5f;
    g_fWdt_FogWetScalar = 1.0f;
    g_fWdt_GreyBlueRampSplit = 0.0f;
    g_fWdt_GreySkyScalar = 0.0f;
    g_fWdt_Blue_R = 90.0f;
    g_fWdt_Blue_G = 110.0f;
    g_fWdt_Blue_B = 255.0f;
    g_fWdt_FarBlue_R = 180.0f;
    g_fWdt_FarBlue_G = 210.0f;
    g_fWdt_FarBlue_B = 255.0f;
    g_fWdt_FogBlueSkyLerpFactor = 0.3f;
    g_fWdt_NearFarBlueSkyFactor = 1.2f;
    g_fWdt_SkyColourCentreDeltaX = 0.0f;
    g_fWdt_SkyColourCentreDeltaY = 0.0f;
    g_fWdt_SkyColourCentreDeltaZ = 0.0f;
    g_fWdt_SkydomeHorizonHeight = -1.0f;
    g_fWdt_SkydomeDomeHeight = -1.0f;
    g_fWdt_SkydomeHorizonHeightForReflections = 0.0f;
    if (track == 3) {
        g_fWdt_SkydomeHorizonHeight = -75.0f;
        g_fWdt_SkydomeHorizonHeightForReflections = -450.0f;
    } else if (track == 6) {
        g_fWdt_SkydomeHorizonHeight = 0.0f;
        g_fWdt_SkydomeDomeHeight = 1000.0f;
    }
    return track;
}
GP4_IMPL(0x004c77a0, Weather_SetLightingConfigDefaults, "cdecl() -> i32; gfields={0x007ad894:i32{=0,3,6}}")
