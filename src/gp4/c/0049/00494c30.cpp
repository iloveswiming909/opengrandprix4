#include <gp4/gp4.h>
#include <gp4/x87.h>

using gp4::x87::Ext;

#define g_dwBridgeVar_878 GP4_GLOBAL(int32_t, 0x00a69878)
#define g_dwBridgeVar_87C GP4_GLOBAL(int32_t, 0x00a6987c)
#define g_dwBridgeVar_880 GP4_GLOBAL(int32_t, 0x00a69880)
#define g_dwBridgeVar_884 GP4_GLOBAL(int32_t, 0x00a69884)
#define g_dwBridgeVar_888 GP4_GLOBAL(int32_t, 0x00a69888)
#define g_dwBridgeVar_88C GP4_GLOBAL(int32_t, 0x00a6988c)
#define DAT_00a4f5ac GP4_GLOBAL(int32_t, 0x00a4f5ac)
#define DAT_00a4f5b0 GP4_GLOBAL(int32_t, 0x00a4f5b0)
#define DAT_00a4f5b4 GP4_GLOBAL(int32_t, 0x00a4f5b4)
#define DAT_00a532d8 GP4_GLOBAL(int32_t, 0x00a532d8)
#define DAT_00a532dc GP4_GLOBAL(int32_t, 0x00a532dc)
#define DAT_00a532e0 GP4_GLOBAL(int32_t, 0x00a532e0)
#define DAT_00645990 GP4_GLOBAL(int32_t, 0x00645990)
#define DAT_00645994 GP4_GLOBAL(int32_t, 0x00645994)
#define DAT_00645998 GP4_GLOBAL(int32_t, 0x00645998)
#define DAT_0064599c GP4_GLOBAL(int32_t, 0x0064599c)
#define DAT_006459a0 GP4_GLOBAL(int32_t, 0x006459a0)
#define DAT_006459a4 GP4_GLOBAL(int32_t, 0x006459a4)
#define DAT_005f0828 GP4_GLOBAL(float, 0x005f0828)
#define DAT_005f082c GP4_GLOBAL(float, 0x005f082c)
#define DAT_005f0a34 GP4_GLOBAL(float, 0x005f0a34)
#define DAT_00a53978 GP4_GLOBAL(float, 0x00a53978)
#define DAT_00a5397c GP4_GLOBAL(float, 0x00a5397c)
#define DAT_00a53984 GP4_GLOBAL(float, 0x00a53984)

static int32_t wrap16(int32_t v) {
    if (v > 0x8000) v -= 0x10000;
    return v;
}

// Builds the view matrix from the integer camera position/angles (x, y, z, three 16-bit angles):
// translation, then three rotations, multiplied into the caller's matrix. Cached: does nothing
// when the six inputs equal the last applied ones.
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_dwBridgeVar_878, g_dwBridgeVar_87C, g_dwBridgeVar_880, g_dwBridgeVar_884, g_dwBridgeVar_888, g_dwBridgeVar_88C.
// FUNCTION: GP4 0x00494c30
void __cdecl Camera_BuildViewMatrix(float* matrix) {
    int32_t px = g_dwBridgeVar_878, py = g_dwBridgeVar_87C, pz = g_dwBridgeVar_880;
    int32_t a0 = g_dwBridgeVar_884, a1 = g_dwBridgeVar_888, a2 = g_dwBridgeVar_88C;
    DAT_00a4f5ac = px;
    DAT_00a4f5b0 = py;
    DAT_00a4f5b4 = pz;
    DAT_00a532d8 = a0;
    DAT_00a532dc = a1;
    DAT_00a532e0 = a2;
    if (DAT_00645990 == px && DAT_00645994 == py && DAT_00645998 == pz &&
        DAT_0064599c == a0 && DAT_006459a0 == a1 && DAT_006459a4 == a2)
        return;

    float tx = gp4::x87::narrow_f32(gp4::x87::ext_i32(px) * gp4::x87::ext_f32(DAT_005f082c) * gp4::x87::ext_f32(DAT_005f0828));
    float ty = gp4::x87::narrow_f32(gp4::x87::ext_i32(py) * gp4::x87::ext_f32(DAT_005f082c) * gp4::x87::ext_f32(DAT_005f0828));
    float tz = gp4::x87::narrow_f32(gp4::x87::ext_i32(pz) * gp4::x87::ext_f32(DAT_005f082c) * gp4::x87::ext_f32(DAT_005f0828));
    float ang0 = gp4::x87::narrow_f32(gp4::x87::ext_i32(wrap16(a0)) * gp4::x87::ext_f32(DAT_005f0a34));
    float ang1 = gp4::x87::narrow_f32(gp4::x87::ext_i32(wrap16(a1)) * gp4::x87::ext_f32(DAT_005f0a34));
    int32_t a2w = wrap16(a2);

    gp4::stdcall_<0x0055cd4b, int>(matrix, tx, ty, tz);

    float rotA[16];
    float rotB[16];
    float rotC[16];
    DAT_00a53984 = ang1;
    DAT_00a53978 = gp4::x87::narrow_f32(gp4::x87::fchs(gp4::x87::ext_i32(a2w) * gp4::x87::ext_f32(DAT_005f0a34)));
    float nang0 = -ang0;
    DAT_00a5397c = nang0;
    gp4::stdcall_<0x0055cf02, int>(rotA, DAT_00a53978);
    gp4::stdcall_<0x0055cdc9, int>(rotB, nang0);
    gp4::stdcall_<0x0055c3ee, int>(rotA, rotA, rotB);
    gp4::stdcall_<0x0055ce65, int>(rotB, ang1);
    gp4::stdcall_<0x0055c3ee, int>(rotC, rotA, rotB);
    gp4::stdcall_<0x0055c3ee, int>(matrix, rotC, matrix);

    DAT_00645990 = DAT_00a4f5ac;
    DAT_00645994 = DAT_00a4f5b0;
    DAT_00645998 = DAT_00a4f5b4;
    DAT_0064599c = DAT_00a532d8;
    DAT_006459a0 = DAT_00a532dc;
    DAT_006459a4 = DAT_00a532e0;
}
GP4_IMPL(0x00494c30, Camera_BuildViewMatrix, "cdecl(ptr[0x48]:f32) -> void; gfields={0x00a69878*6/4:i32{=0,1,0x7fff,0x8000,0x8001,0xffff}, 0x00645990*6/4:i32{=0,1,0x7fff,0x8000,0x8001,0xffff}}")
