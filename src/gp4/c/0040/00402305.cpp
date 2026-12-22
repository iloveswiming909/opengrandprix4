#include <gp4/gp4.h>
#include <gp4/x87.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_dDirVec_X, g_dDirVec_Y, g_dDirVec_Z, g_dQuat_EulerPitch, g_dQuat_EulerRoll, g_dQuat_EulerYaw.
// FUNCTION: GP4 0x00402305
// Vector (x = g_dDirVec_X, y = g_dDirVec_Y, z = g_dDirVec_Z, doubles) to two angles:
//   g_dQuat_EulerPitch = atan2(y, sqrt(x*x + z*z))   (elevation)
//   g_dQuat_EulerYaw = atan2(x, z)                 (heading)
//   g_dQuat_EulerRoll = 0
// The original keeps the sqrt result on the x87 stack (80-bit) into fpatan, so the
// intermediate chain is computed on extended values and narrowed only at each qword store.
// Hand-written callers read edx after the call, so this is a regs routine that leaves every
// register alone.
void __cdecl DirVec_ToEulerYawPitch(gp4::Regs* /*r*/) {
    using namespace gp4::x87;
    const Ext x = ext(GP4_GLOBAL(double, 0x00622c80));
    const Ext z = ext(GP4_GLOBAL(double, 0x00622c90));
    const Ext y = ext(GP4_GLOBAL(double, 0x00622c88));
    const Ext horizontal = fsqrt(x * x + z * z);
    GP4_GLOBAL(double, 0x00622c98) = narrow(fpatan(y, horizontal));
    GP4_GLOBAL(double, 0x00622ca0) = narrow(fpatan(x, z));
    GP4_GLOBAL(double, 0x00622ca8) = 0.0;
}
GP4_IMPL(0x00402305, DirVec_ToEulerYawPitch, "regs() -> (); globals=fuzz:f64")
