#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_00a51fa8 GP4_GLOBAL(float, 0x00a51fa8)
#define DAT_00a51fac GP4_GLOBAL(float, 0x00a51fac)
#define DAT_00a51fb0 GP4_GLOBAL(float, 0x00a51fb0)
#define DAT_00a502d8 GP4_GLOBAL(float, 0x00a502d8)
#define DAT_00a502dc GP4_GLOBAL(float, 0x00a502dc)
#define DAT_00a502e0 GP4_GLOBAL(float, 0x00a502e0)
#define DAT_00a53294 GP4_GLOBAL(float, 0x00a53294)
#define DAT_00a53298 GP4_GLOBAL(float, 0x00a53298)
#define DAT_00a5329c GP4_GLOBAL(float, 0x00a5329c)

// Inverts the view matrix at 0xa51f58 into 0xa53378, then extracts the transformed
// axes and heading angle from the inverse matrix: zero vector (stored at 0xa51fa8),
// the normal transform of (0,0,1) (stored at 0xa53294), the normal transform of
// (0,1,0) (stored at 0xa502d8), and an atan(x/z) rotation matrix at 0xa4f560.
// Leaves the rotation call's return value in eax.
// FUNCTION: GP4 0x00494b00
int __cdecl FUN_00494b00() {
    uint32_t* invDst = GP4_ARRAY(uint32_t, 0x00a53378);
    const uint32_t* viewSrc = GP4_ARRAY(uint32_t, 0x00a51f58);
    gp4::stdcall_<0x0055c8fa, int>(invDst, (float*)nullptr, viewSrc);

    float matrix[16];
    const uint32_t* inv = GP4_ARRAY(uint32_t, 0x00a53378);
    for (int i = 0; i < 16; ++i)
        reinterpret_cast<uint32_t*>(matrix)[i] = inv[i];

    float v[3];
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    gp4::stdcall_<0x0055bdef, float*>(v, v, matrix);
    DAT_00a51fa8 = v[0];
    DAT_00a51fac = v[1];
    DAT_00a51fb0 = v[2];

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 1.0f;
    gp4::stdcall_<0x0055be02, float*>(v, v, matrix);
    DAT_00a53294 = v[0];
    DAT_00a53298 = v[1];
    DAT_00a5329c = v[2];

    v[0] = 0.0f;
    v[1] = 1.0f;
    v[2] = 0.0f;
    gp4::stdcall_<0x0055be02, float*>(v, v, matrix);
    DAT_00a502d8 = v[0];
    DAT_00a502dc = v[1];
    DAT_00a502e0 = v[2];

    float angle = gp4::x87::narrow_f32(
        gp4::x87::fpatan(gp4::x87::ext_f32(DAT_00a53294), gp4::x87::ext_f32(DAT_00a5329c)));

    return gp4::stdcall_<0x0055ce65, int>(GP4_ARRAY(float, 0x00a4f560), angle);
}
GP4_IMPL(0x00494b00, FUN_00494b00, "cdecl() -> i32; gfields={0x00a51f58*16/4:f32[-4..4], 0x00a53378*16/4:f32[-4..4]}")
