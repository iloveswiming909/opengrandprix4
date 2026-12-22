#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

using gp4::x87::Ext;
using gp4::x87::ext;
using gp4::x87::ext_i32;
using gp4::x87::ext_f32;
using gp4::x87::narrow_f32;
using gp4::x87::fcom;
using gp4::x87::fchs;
using gp4::x87::fptan;
using gp4::x87::fpatan;

#define g_dwBridgeVar_878 GP4_GLOBAL(int32_t, 0x00a69878)
#define g_dwBridgeVar_87C GP4_GLOBAL(int32_t, 0x00a6987c)
#define g_dwBridgeVar_880 GP4_GLOBAL(int32_t, 0x00a69880)
#define g_dwBridgeVar_884 GP4_GLOBAL(int32_t, 0x00a69884)
#define g_dwBridgeVar_888 GP4_GLOBAL(int32_t, 0x00a69888)
#define g_dwBridgeVar_88C GP4_GLOBAL(int32_t, 0x00a6988c)
#define g_dwBridgeVar_890 GP4_GLOBAL(int32_t, 0x00a69890)
#define g_dwBridgeVar_894 GP4_GLOBAL(int32_t, 0x00a69894)
#define DAT_00a69898 GP4_GLOBAL(int32_t, 0x00a69898)
#define DAT_00a6989c GP4_GLOBAL(int32_t, 0x00a6989c)
#define DAT_00645950 GP4_GLOBAL(int32_t, 0x00645950)
#define DAT_00645958 GP4_GLOBAL(float, 0x00645958)
#define DAT_0064596c GP4_GLOBAL(int32_t, 0x0064596c)
#define DAT_00645970 GP4_GLOBAL(int32_t, 0x00645970)
#define DAT_00645974 GP4_GLOBAL(int32_t, 0x00645974)
#define DAT_00645978 GP4_GLOBAL(int32_t, 0x00645978)
#define DAT_0064597c GP4_GLOBAL(int32_t, 0x0064597c)
#define DAT_00645980 GP4_GLOBAL(int32_t, 0x00645980)
#define DAT_00645984 GP4_GLOBAL(int32_t, 0x00645984)
#define DAT_00645988 GP4_GLOBAL(int32_t, 0x00645988)
#define DAT_0064598c GP4_GLOBAL(int32_t, 0x0064598c)
#define g_pD3DEngine GP4_GLOBAL(uint8_t*, 0x00a4dc28)
#define DAT_00a4f5a4 GP4_GLOBAL(float, 0x00a4f5a4)
#define DAT_00a4f5b8 GP4_GLOBAL(uint8_t, 0x00a4f5b8)
#define DAT_00a4fbc0 GP4_GLOBAL(float, 0x00a4fbc0)
#define DAT_00a4fccc GP4_GLOBAL(float, 0x00a4fccc)
#define DAT_00a4fd50 GP4_GLOBAL(float, 0x00a4fd50)
#define DAT_00a50ab8 GP4_GLOBAL(int32_t, 0x00a50ab8)
#define DAT_00a50abc GP4_GLOBAL(int32_t, 0x00a50abc)
#define DAT_00a50ac0 GP4_GLOBAL(int32_t, 0x00a50ac0)
#define DAT_00a51fc0 GP4_GLOBAL(float, 0x00a51fc0)
#define DAT_00a53290 GP4_GLOBAL(float, 0x00a53290)
#define DAT_00a532a0 GP4_GLOBAL(float, 0x00a532a0)
#define DAT_00a532a8 GP4_GLOBAL(int32_t, 0x00a532a8)
#define DAT_00a532ac GP4_GLOBAL(int32_t, 0x00a532ac)
#define DAT_00a532b0 GP4_GLOBAL(int32_t, 0x00a532b0)
#define DAT_00a533f8 GP4_GLOBAL(float, 0x00a533f8)
#define DAT_00a533fc GP4_GLOBAL(int32_t, 0x00a533fc)
#define DAT_00a53400 GP4_GLOBAL(int32_t, 0x00a53400)
#define DAT_00a53404 GP4_GLOBAL(int32_t, 0x00a53404)
#define DAT_00a53a70 GP4_GLOBAL(float, 0x00a53a70)
#define g_bView_ModeForRenderer GP4_GLOBAL(uint8_t, 0x00a6e21c)
#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f07c0 GP4_GLOBAL(double, 0x005f07c0)
#define DAT_005f07c8 GP4_GLOBAL(double, 0x005f07c8)
#define DAT_005f0828 GP4_GLOBAL(float, 0x005f0828)
#define DAT_005f082c GP4_GLOBAL(float, 0x005f082c)
#define DAT_005f09fc GP4_GLOBAL(float, 0x005f09fc)
#define DAT_005f0a34 GP4_GLOBAL(float, 0x005f0a34)
#define DAT_005f0a38 GP4_GLOBAL(float, 0x005f0a38)

static int32_t wrap16(int32_t v) {
    if (v > 0x8000) v -= 0x10000;
    return v;
}
static uint32_t fbits(float f) { union { float f; uint32_t u; } c; c.f = f; return c.u; }

// Per-frame camera transform refresh for currentView. Recomputes a zoom clamp into 0xa53a70,
// copies the packed camera position/direction/angles from 0xa698xx into the live slots, returns
// early when they match the cached 0x6459xx set (then the saved matrix 0xa51348 is re-copied to
// 0xa51f58). Otherwise builds the view matrix at 0xa51f58 (look-at when 0xa6e21c == 0x80, else
// translate + three Euler rotations through the D3DX thunks), stores it at obj+0x2058, its
// inverse at obj+0x2420 (plus an extra roll rotation derived from obj+0x20e0) and a scaled
// composite at obj+0x2460, issues SetTransform(D3DTS_VIEW), caches the inputs, then rebuilds the
// projection matrix at 0xa50ac8 (same math as FUN_004939e0, fov picked by 0xa6e21c), stores it at
// obj+0x2098 and issues SetTransform(D3DTS_PROJECTION).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_bView_ModeForRenderer, g_dwBridgeVar_878, g_dwBridgeVar_87C, g_dwBridgeVar_880, g_dwBridgeVar_884, g_dwBridgeVar_888, g_dwBridgeVar_88C, g_dwBridgeVar_890, g_dwBridgeVar_894, g_pD3DEngine.
// FUNCTION: GP4 0x00493fe0
void __cdecl FUN_00493fe0()
{
    Ext fVar2 = ext_i32(g_dwBridgeVar_890);
    Ext d420 = ext_f32(DAT_005f0420);
    Ext mx = (fcom(d420, fVar2) & 0x4100) ? fVar2 : d420;
    Ext prod = ext_f32(DAT_005f0a38) * mx;
    uint16_t sw = fcom(ext_f32(DAT_005f0428), prod) & 0x500;   // test ah,5; jp on even parity
    if (sw == 0 || sw == 0x500)
        DAT_00a53a70 = narrow_f32(prod);
    else
        DAT_00a53a70 = 1.0f;

    if (DAT_00645950 == -1) return;

    DAT_00a50ac0 = g_dwBridgeVar_880;
    DAT_00a533fc = g_dwBridgeVar_894;
    DAT_00a50ab8 = g_dwBridgeVar_878;
    DAT_00a53400 = DAT_00a69898;
    DAT_00a50abc = g_dwBridgeVar_87C;
    DAT_00a53404 = DAT_00a6989c;
    DAT_00a532a8 = g_dwBridgeVar_884;
    DAT_00a532ac = g_dwBridgeVar_888;
    DAT_00a532b0 = g_dwBridgeVar_88C;
    if (!(DAT_00a4f5b8 & 1)) {
        DAT_00a4f5b8 |= 1;
        gp4::cdecl_<0x005daa79, int>(0x00494680);   // CRT atexit(FUN_00494680)
    }

    if (DAT_0064596c == DAT_00a50ab8 && DAT_00645970 == DAT_00a50abc &&
        DAT_00645974 == DAT_00a50ac0 && DAT_00645984 == DAT_00a533fc &&
        DAT_00645988 == DAT_00a53400 && DAT_0064598c == DAT_00a53404 &&
        DAT_00645978 == DAT_00a532a8 && DAT_0064597c == DAT_00a532ac &&
        DAT_00645980 == DAT_00a532b0) {
        const uint32_t* src = GP4_ARRAY(uint32_t, 0x00a51348);
        uint32_t* dst = GP4_ARRAY(uint32_t, 0x00a51f58);
        for (int i = 0; i < 16; ++i) dst[i] = src[i];
        return;
    }

    int32_t wA8 = wrap16(DAT_00a532a8);
    float angA8 = narrow_f32(ext_i32(wA8) * ext_f32(DAT_005f0a34));
    int32_t wAC = wrap16(DAT_00a532ac);
    float angAC = narrow_f32(ext_i32(wAC) * ext_f32(DAT_005f0a34));
    int32_t wB0 = wrap16(DAT_00a532b0);
    float px = narrow_f32(ext_i32(DAT_00a50ab8) * ext_f32(DAT_005f082c) * ext_f32(DAT_005f0828));
    float py = narrow_f32(ext_i32(DAT_00a50abc) * ext_f32(DAT_005f082c) * ext_f32(DAT_005f0828));
    float pz = narrow_f32(ext_i32(DAT_00a50ac0) * ext_f32(DAT_005f082c) * ext_f32(DAT_005f0828));

    float* M = GP4_ARRAY(float, 0x00a51f58);
    if (g_bView_ModeForRenderer == 0x80) {
        float eye[3] = {px, py, pz};
        float dir[3] = {
            narrow_f32(ext_i32(DAT_00a533fc) * ext_f32(DAT_005f082c) * ext_f32(DAT_005f0828)),
            narrow_f32(ext_i32(DAT_00a53400) * ext_f32(DAT_005f082c) * ext_f32(DAT_005f0828)),
            narrow_f32(ext_i32(DAT_00a53404) * ext_f32(DAT_005f082c) * ext_f32(DAT_005f0828))};
        float up[3] = {0.0f, 1.0f, 0.0f};
        gp4::stdcall_<0x0055d435, int>(M, eye, dir, up);
    } else {
        gp4::stdcall_<0x0055cd4b, int>(M, -px, -py, -pz);   // translation
        float rot[16];
        gp4::stdcall_<0x0055ce65, int>(rot, -angAC);
        gp4::stdcall_<0x0055c3ee, int>(M, M, rot);
        gp4::stdcall_<0x0055cdc9, int>(rot, angA8);
        gp4::stdcall_<0x0055c3ee, int>(M, M, rot);
        gp4::stdcall_<0x0055cf02, int>(rot, narrow_f32(ext_i32(wB0) * ext_f32(DAT_005f0a34)));
        gp4::stdcall_<0x0055c3ee, int>(M, M, rot);
    }

    uint8_t* obj = g_pD3DEngine;
    uint32_t* o32 = reinterpret_cast<uint32_t*>(obj);
    const uint32_t* mu = reinterpret_cast<const uint32_t*>(M);
    for (int i = 0; i < 16; ++i) o32[0x816 + i] = mu[i];    // obj+0x2058 = view matrix
    float inv[16];
    for (int i = 0; i < 16; ++i) reinterpret_cast<uint32_t*>(inv)[i] = mu[i];
    gp4::stdcall_<0x0055c8fa, int>(inv, (float*)nullptr, inv);   // in-place inverse
    for (int i = 0; i < 16; ++i) o32[0x908 + i] = reinterpret_cast<uint32_t*>(inv)[i];  // obj+0x2420
    inv[12] = 0;
    inv[13] = 0;
    inv[14] = 0;    // inverse translation cleared before the roll multiply (0x4943aa..c2)

    uint32_t buf[26] = {};
    if (obj[0x20d8])
        for (int i = 0; i < 26; ++i) buf[i] = o32[0x838 + i];     // obj+0x20e0
    float roll = narrow_f32(fpatan(fchs(ext_f32(reinterpret_cast<float*>(buf)[16])),
                                   fchs(ext_f32(reinterpret_cast<float*>(buf)[18]))));
    float rot3[16] = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
    gp4::stdcall_<0x0055ce65, int>(rot3, roll);
    gp4::stdcall_<0x0055c3ee, int>(inv, inv, rot3);

    float m5c[16] = {0.5f, 0, 0, 0, 0, 0, 0, 0, 0, 0.5f, 1.0f, 0, 0.5f, 0, 0, 1.0f};
    float mat4[16] = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
    gp4::stdcall_<0x0055ccbb, int>(mat4, 0.85f, 0.85f, 0.85f);    // 0x3f59999a
    gp4::stdcall_<0x0055c3ee, int>(m5c, inv, m5c);
    gp4::stdcall_<0x0055c3ee, int>(m5c, mat4, m5c);
    for (int i = 0; i < 16; ++i) o32[0x918 + i] = reinterpret_cast<uint32_t*>(m5c)[i];  // obj+0x2460

    IDirect3DDevice8* dev = *reinterpret_cast<IDirect3DDevice8**>(obj + 8);
    dev->SetTransform(2, reinterpret_cast<const D3DMATRIX*>(M));

    DAT_0064596c = DAT_00a50ab8;
    DAT_00645974 = DAT_00a50ac0;
    DAT_00645978 = DAT_00a532a8;
    DAT_00645980 = DAT_00a532b0;
    DAT_00645984 = DAT_00a533fc;
    uint32_t* saved = GP4_ARRAY(uint32_t, 0x00a51348);
    for (int i = 0; i < 16; ++i) saved[i] = mu[i];
    DAT_00645970 = DAT_00a50abc;
    DAT_0064597c = DAT_00a532ac;
    DAT_00645988 = DAT_00a53400;
    DAT_0064598c = DAT_00a53404;

    uint8_t al = g_bView_ModeForRenderer;
    float fovv = DAT_00a4fbc0;
    if (al == 0) fovv = DAT_00645958;
    else if (al == 0xc0) fovv = DAT_005f09fc;
    Ext fov = ext_f32(fovv);
    Ext farZ = ext_f32(DAT_00a533f8);

    DAT_00a4fd50 = DAT_00a532a0;
    DAT_00a4fccc = DAT_00a53290;
    float* pm = GP4_ARRAY(float, 0x00a50ac8);
    for (int i = 0; i < 16; ++i) pm[i] = 0.0f;
    DAT_00a51fc0 = fovv;
    DAT_00a4f5a4 = DAT_00a533f8;
    GP4_GLOBAL(uint32_t, 0x00a50af4) = 0x3f800000;
    Ext q = farZ / (farZ - fov);
    float q32 = narrow_f32(q);
    GP4_GLOBAL(uint32_t, 0x00a50af0) = fbits(q32);
    Ext scale = ext(DAT_005f07c8);
    Ext num = ext(DAT_005f07c0);
    pm[0] = narrow_f32(num / fptan(ext_f32(DAT_00a532a0) * scale));
    pm[5] = narrow_f32(num / fptan(ext_f32(DAT_00a53290) * scale));
    GP4_GLOBAL(float, 0x00a50b00) = narrow_f32(fchs(ext_f32(q32) * fov));
    for (int i = 0; i < 16; ++i) o32[0x826 + i] = reinterpret_cast<uint32_t*>(pm)[i];   // obj+0x2098
    dev->SetTransform(3, reinterpret_cast<const D3DMATRIX*>(pm));
}
GP4_IMPL(0x00493fe0, FUN_00493fe0, "cdecl() -> void; gfields={0x00645950:i32{0,1,2,-1}, 0x00a69890:u32{0xfffffc18,0xfffffffe,3,0x28,0x50,0x2dc6c0,0x1e8480}, 0x00a69878:u32{=0x32}, 0x0064596c:u32{=0x32}, 0x00a6987c:u32{=0xfffffd12}, 0x00645970:u32{=0xfffffd12}, 0x00a69880:u32{=0x28}, 0x00645974:u32{=0x28}, 0x00a69894:u32{=0x14}, 0x00645984:u32{=0x14}, 0x00a69898:u32{=0x14}, 0x00645988:u32{=0x14}, 0x00a6989c:u32{=0x14,0x77}, 0x0064598c:u32{=0x14,0x77}, 0x00a69884:u32{=0x4000,0x9000}, 0x00645978:u32{=0x4000,0x9000}, 0x00a69888:u32{=0x4000,0x9000}, 0x0064597c:u32{=0x4000,0x9000}, 0x00a6988c:u32{=0x4000,0x9000}, 0x00645980:u32{=0x4000,0x9000}, 0x00a6e21c:u8{0x00,0x80,0xc0,0x55}, 0x00a4f5b8:u32{=0,1}, 0x00a4dc28:ptr[0x24a8]:{8:ptr[16]:com=IDirect3DDevice8, 0x20d8:u8{=1}}, 0x00a533f8:f32{=10.0,4000.0}, 0x00a532a0:f32{=0.3,1.2}, 0x00a53290:f32{=0.3,1.2}, 0x00a4fbc0:f32{=0.2,2.0}, 0x00645958:f32{=0.2,2.0}, 0x00a51348*16/4:f32}")
