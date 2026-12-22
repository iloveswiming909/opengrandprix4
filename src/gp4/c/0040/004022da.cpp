#include <gp4/gp4.h>
#include <gp4/x87.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_dDirVec_Length, g_dDirVec_X, g_dDirVec_Y, g_dDirVec_Z.
// FUNCTION: GP4 0x004022da
// g_dDirVec_Length = sqrt(x*x + z*z + y*y) for the doubles x = g_dDirVec_X, y = g_dDirVec_Y,
// z = g_dDirVec_Z (the vector length). Every intermediate stays on the x87 stack (80-bit) and is
// narrowed only at the qword store.
void __cdecl DirVec_CalcLength_Unused() {
    using namespace gp4::x87;
    const Ext x = ext(GP4_GLOBAL(double, 0x00622c80));
    const Ext z = ext(GP4_GLOBAL(double, 0x00622c90));
    const Ext y = ext(GP4_GLOBAL(double, 0x00622c88));
    GP4_GLOBAL(double, 0x00622bf8) = narrow(fsqrt(x * x + z * z + y * y));
}
GP4_IMPL(0x004022da, DirVec_CalcLength_Unused, "cdecl() -> void; globals=fuzz:f64")
