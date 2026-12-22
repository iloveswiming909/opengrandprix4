#include <gp4/gp4.h>
#include <gp4/x87.h>

// Transforms the point (x, y, z) by the 4x3 matrix (rows at +0, +0x10, +0x20, +0x30), outputs its length and
// the x and z components divided by it. Returns 1 in al on success; the upper eax bits are the leftover pointer.
// FUNCTION: GP4 0x005a9a40
int32_t __stdcall Matrix_TransformPointNorm(float x, float y, float z, const float* m, float* outX, float* outZ, float* outLen) {
    using namespace gp4::x87;
    if (m == 0 || outX == 0 || outLen == 0) {
        return (int32_t)((uint32_t)(uintptr_t)m & ~0xffu);
    }
    float tx = narrow_f32(ext_f32(y) * ext_f32(m[4]) + ext_f32(z) * ext_f32(m[8]) + ext_f32(x) * ext_f32(m[0]) + ext_f32(m[12]));
    Ext ty = ext_f32(x) * ext_f32(m[1]) + ext_f32(y) * ext_f32(m[5]) + ext_f32(z) * ext_f32(m[9]) + ext_f32(m[13]);
    Ext tz = ext_f32(x) * ext_f32(m[2]) + ext_f32(y) * ext_f32(m[6]) + ext_f32(z) * ext_f32(m[10]) + ext_f32(m[14]);
    float tzf = narrow_f32(tz);
    float sum = narrow_f32(tz * ext_f32(tzf) + ty * ty + ext_f32(tx) * ext_f32(tx));
    double len = gp4::cdecl_<0x005a7a30, double>(sum);
    *outLen = (float)len;
    *outX = narrow_f32(ext_f32(tx) / ext(len));
    *outZ = narrow_f32(ext_f32(tzf) / ext_f32(*outLen));
    return (int32_t)(((uint32_t)(uintptr_t)outZ & ~0xffu) | 1u);
}
GP4_IMPL(0x005a9a40, Matrix_TransformPointNorm, "stdcall(f32[-100..100], f32[-100..100], f32[-100..100], nptr[0x40]:f32[-10..10], nptr[8]:bytes, ptr[8]:bytes, nptr[8]:bytes) -> i32")
