#include <gp4/gp4.h>
#include <gp4/x87.h>

// Stores round(g_dCarSpec_FinalDriveRatio * g_dConst_60 * g_dConst_16384 / (double)g_nTyre_RearCircumferenceConst * g_dConst_256)
// into g_nGearbox_RpmPerSpeedBase. The whole chain stays on the x87 stack (80-bit) until the fistp.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_dCarSpec_FinalDriveRatio, g_dConst_16384, g_dConst_256, g_dConst_60, g_nGearbox_RpmPerSpeedBase, g_nTyre_RearCircumferenceConst.
// FUNCTION: GP4 0x00412408
void __cdecl Gearbox_CalcRpmPerSpeedBase() {
    using namespace gp4::x87;
    Ext value = ext(GP4_GLOBAL(double, 0x0062ed48));
    value = value * ext(GP4_GLOBAL(double, 0x006f2aac));
    value = value * ext(GP4_GLOBAL(double, 0x006f2b04));
    const Ext divisor = ext_i32(GP4_GLOBAL(int32_t, 0x006037a0));
    value = value / divisor;
    value = value * ext(GP4_GLOBAL(double, 0x006f2ad4));
    GP4_GLOBAL(int32_t, 0x00679b48) = fistp32(value);
}
GP4_IMPL(0x00412408, Gearbox_CalcRpmPerSpeedBase, "cdecl() -> void; globals=fuzz:f64")
