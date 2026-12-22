#include <gp4/gp4.h>

#define g_anMath_CosTable_0to180_4096 GP4_ARRAY(int16_t, 0x007c5c5c)
#define g_wVec_InYawAngle GP4_GLOBAL(uint16_t, 0x0089120e)
#define g_wVec_InPitchAngle GP4_GLOBAL(uint16_t, 0x00891210)
#define g_nVec_WorkX GP4_GLOBAL(int32_t, 0x009630a8)
#define g_nVec_WorkY GP4_GLOBAL(int32_t, 0x009630ac)
#define g_nVec_WorkZ GP4_GLOBAL(int32_t, 0x009630b0)

static int16_t SinTab(uint16_t angle) {
    if (static_cast<int16_t>(angle) < 0) angle = static_cast<uint16_t>(-angle);
    return g_anMath_CosTable_0to180_4096[((angle >> 2) & 0xfffe) >> 1];
}

// Q14 multiply of two table values, rounded the way the original shifts through dx:ax.
static int32_t MulQ(int16_t a, int16_t b) {
    uint32_t p = static_cast<uint32_t>(static_cast<int32_t>(a) * static_cast<int32_t>(b));
    uint16_t lo = static_cast<uint16_t>(p);
    uint16_t hi = static_cast<uint16_t>(p >> 16);
    return static_cast<int16_t>(static_cast<uint16_t>((hi << 2) | (lo >> 14)));
}

// Hand-written routine (pushal/popal wrapper): from the two angles at 0x0089120e/0x00891210 stores
// three Q14 products into 0x009630a8/ac/b0 (a direction vector from sines and cosines).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_anMath_CosTable_0to180_4096, g_nVec_WorkX, g_nVec_WorkY, g_nVec_WorkZ, g_wVec_InPitchAngle, g_wVec_InYawAngle.
// FUNCTION: GP4 0x0050a87c
void __cdecl Vec_CalcUnitVectorFromYawPitch(gp4::Regs* r) {
    (void)r;
    const uint16_t a = g_wVec_InYawAngle;
    const uint16_t b = g_wVec_InPitchAngle;
    const int16_t cosA = SinTab(static_cast<uint16_t>(0x4000 - a));
    const int16_t sinA = SinTab(a);
    const int16_t cosB = SinTab(static_cast<uint16_t>(0x4000 - b));
    const int16_t sinB = SinTab(b);
    g_nVec_WorkY = cosB;
    g_nVec_WorkZ = MulQ(sinA, sinB);
    g_nVec_WorkX = MulQ(cosA, sinB);
}
GP4_IMPL(0x0050a87c, Vec_CalcUnitVectorFromYawPitch, "regs() -> (); globals=fuzz:i32")
