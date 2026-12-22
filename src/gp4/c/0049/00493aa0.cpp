#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

using namespace gp4::x87;

#define currentView GP4_GLOBAL(int32_t, 0x00645950)
#define g_dwBridgeVar_878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define g_dwBridgeVar_87C GP4_GLOBAL(uint32_t, 0x00a6987c)
#define g_dwBridgeVar_880 GP4_GLOBAL(int32_t, 0x00a69880)
#define DAT_00ae6620 GP4_GLOBAL(uint32_t, 0x00ae6620)
#define DAT_00ae6624 GP4_GLOBAL(uint32_t, 0x00ae6624)
#define g_bView_ModeForRenderer GP4_GLOBAL(uint8_t, 0x00a6e21c)
#define g_nCarCam_PositionIndex GP4_GLOBAL(int32_t, 0x00679bdc)
#define g_bTwoPlayer_SecondHumanEnabled GP4_GLOBAL(uint8_t, 0x007c2e6c)
#define DAT_00a66380 GP4_GLOBAL(int32_t, 0x00a66380)
#define g_nView_Count GP4_GLOBAL(int32_t, 0x0064594c)
#define DAT_00645968 GP4_GLOBAL(float, 0x00645968)
#define DAT_00645958 GP4_GLOBAL(float, 0x00645958)
#define g_pD3DEngine GP4_GLOBAL(uint8_t*, 0x00a4dc28)

#define DAT_005f0a30 GP4_GLOBAL(float, 0x005f0a30)
#define DAT_005f0640 GP4_GLOBAL(float, 0x005f0640)
#define DAT_005f0a20 GP4_GLOBAL(double, 0x005f0a20)
#define DAT_005f0a28 GP4_GLOBAL(double, 0x005f0a28)
#define DAT_005f0a1c GP4_GLOBAL(float, 0x005f0a1c)
#define DAT_005f0a18 GP4_GLOBAL(float, 0x005f0a18)
#define DAT_005f051c GP4_GLOBAL(float, 0x005f051c)
#define DAT_005f04e4 GP4_GLOBAL(float, 0x005f04e4)
#define DAT_005f0974 GP4_GLOBAL(float, 0x005f0974)
#define DAT_005f0780 GP4_GLOBAL(float, 0x005f0780)
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f0a14 GP4_GLOBAL(float, 0x005f0a14)
#define DAT_005f0518 GP4_GLOBAL(float, 0x005f0518)
#define DAT_005f0a10 GP4_GLOBAL(float, 0x005f0a10)
#define DAT_005f0a0c GP4_GLOBAL(float, 0x005f0a0c)
#define DAT_005f0828 GP4_GLOBAL(float, 0x005f0828)
#define DAT_005f09fc GP4_GLOBAL(float, 0x005f09fc)
#define DAT_005f0a08 GP4_GLOBAL(float, 0x005f0a08)
#define DAT_005f06dc GP4_GLOBAL(float, 0x005f06dc)
#define DAT_005f084c GP4_GLOBAL(float, 0x005f084c)
#define DAT_005f0a04 GP4_GLOBAL(float, 0x005f0a04)
#define DAT_005f0a00 GP4_GLOBAL(float, 0x005f0a00)
#define DAT_005f07c8 GP4_GLOBAL(double, 0x005f07c8)
#define DAT_005f07c0 GP4_GLOBAL(double, 0x005f07c0)

#define DAT_00a53288 GP4_GLOBAL(float, 0x00a53288)
#define DAT_00a533f8 GP4_GLOBAL(uint32_t, 0x00a533f8)
#define DAT_00a4fbc0 GP4_GLOBAL(float, 0x00a4fbc0)
#define DAT_00a532a0 GP4_GLOBAL(float, 0x00a532a0)
#define DAT_00a532d0 GP4_GLOBAL(float, 0x00a532d0)
#define DAT_00a53290 GP4_GLOBAL(float, 0x00a53290)
#define DAT_00a4fd50 GP4_GLOBAL(float, 0x00a4fd50)
#define DAT_00a4fccc GP4_GLOBAL(float, 0x00a4fccc)
#define DAT_00a4f5a4 GP4_GLOBAL(uint32_t, 0x00a4f5a4)
#define DAT_00a51fc0 GP4_GLOBAL(float, 0x00a51fc0)
#define DAT_00645964 GP4_GLOBAL(int32_t, 0x00645964)
#define DAT_0064595c GP4_GLOBAL(uint32_t, 0x0064595c)
#define DAT_00645960 GP4_GLOBAL(uint32_t, 0x00645960)

typedef int16_t (__stdcall* GetAsyncKeyState_t)(int32_t vkey);

// CRT __ftol (0x005daabc): fistp qword under a truncating control word; st0 in, eax out.
static int32_t ftol_005daabc(const Ext& v) {
    gp4::Regs c = {};
    c.st_in = 1;
    set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

// CRT pow wrapper (0x005dbcd0): st0 = base, st1 = exponent -> st0 = base ^ exponent. The
// leftover ratio on the FPU stack is the exponent operand here.
static Ext pow_005dbcd0(const Ext& base, const Ext& exp) {
    gp4::Regs c = {};
    c.st_in = 2;
    c.st_out = 1;
    set_in_st(c, 0, base);
    set_in_st(c, 1, exp);
    gp4::call_regs(0x005dbcd0, c);
    return out_st(c, 0);
}

// Perspective/FOV setup: picks the field-of-view angle from the resolution table (or the
// pow-based fallback), integrates the keyboard nudge counter, computes the a532xx camera
// globals, builds the projection matrix at 0x00a50ac8, mirrors it into the renderer object
// and calls SetTransform(3, ...). Returns the stored height dword.
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_bTwoPlayer_SecondHumanEnabled, g_bView_ModeForRenderer, g_dwBridgeVar_878, g_dwBridgeVar_87C, g_dwBridgeVar_880, g_nCarCam_PositionIndex, g_nView_Count, g_pD3DEngine.
// FUNCTION: GP4 0x00493aa0
int32_t __cdecl FUN_00493aa0() {
    const int32_t view = currentView;
    if (view == -1) return view;
    const uint32_t w = g_dwBridgeVar_878;
    const uint32_t h = g_dwBridgeVar_87C;
    int32_t acc = g_dwBridgeVar_880;
    float fov = 80.0f;
    float aspect = 1.6f;
    const uint32_t esi0 = DAT_00ae6620;
    float angle;

    const uint32_t w2 = w + w;
    if (w2 <= 0x320) {
        if (w2 == 0x320) angle = 0.8f;
        else if (w2 == 0x190) angle = 1.55f;
        else if (w2 == 0x200) angle = 1.381f;
        else if (w2 == 0x280) angle = 1.05f;
        else goto compute;
    } else {
        if (w2 == 0x400) angle = 0.6023f;
        else if (w2 == 0x500) angle = 0.47f;
        else if (w2 == 0x640) angle = 0.368f;
        else goto compute;
    }
    goto have_angle;

compute:
    {
        // st0 = DAT_005f0a30 / (double)esi0; the narrowed copy is what the branches load back.
        const Ext ratio = ext_f32(DAT_005f0a30) / ext_i64((int64_t)esi0);
        const float rf = narrow_f32(ratio);
        if ((fcom(ratio, ext_f32(DAT_005f0640)) & 0x4100) != 0) {
            // ratio <= DAT_005f0640: r = 0640 - rf stays under the pow args.
            const Ext r = ext_f32(DAT_005f0640) - ext_f32(rf);
            const Ext p = pow_005dbcd0(ext(DAT_005f0a20), r);
            angle = narrow_f32(ext_f32(DAT_005f0640) - p);
        } else {
            const Ext r = ext_f32(rf) - ext_f32(DAT_005f0640);
            const Ext p = pow_005dbcd0(ext(DAT_005f0a28), r);
            angle = narrow_f32(p + ext_f32(DAT_005f0640));
        }
    }
have_angle:
    {
        uint8_t bl = g_bView_ModeForRenderer;
        bool flag = false;
        if (bl == 0xc0) {
            if (g_nCarCam_PositionIndex == 0xb) {
                flag = true;
                acc = ftol_005daabc(ext_f32(DAT_005f0a1c) / ext_f32(angle));
                if (g_bTwoPlayer_SecondHumanEnabled != 0) fov = 115.0f;
            } else {
                if (g_nCarCam_PositionIndex == 9) {
                    acc = ftol_005daabc(ext_f32(DAT_005f0a1c) / ext_f32(angle));
                    if (g_bTwoPlayer_SecondHumanEnabled != 0) fov = 115.0f;
                }
                aspect = 1.2f;
            }
        } else if (bl == 0) {
            acc += ftol_005daabc(ext_f32(DAT_005f0a18) / ext_f32(angle));
            const GetAsyncKeyState_t gaks = GP4_IAT(GetAsyncKeyState_t, 0x5f02c8);
            if ((gaks(0x6b) < 0 || gaks(0xbb) < 0) && (uint32_t)DAT_00a66380 < 100u)
                ++DAT_00a66380;
            if ((gaks(0x6d) < 0 || gaks(0xbd) < 0) && DAT_00a66380 != 0)
                --DAT_00a66380;
            acc += ftol_005daabc(((ext_i64((int64_t)(uint64_t)(uint32_t)DAT_00a66380) -
                                   ext_f32(DAT_005f051c)) *
                                  ext_f32(DAT_005f04e4) * ext_f32(DAT_00645968)) /
                                 ext_f32(angle));
            bl = g_bView_ModeForRenderer;
        }

        const uint32_t ecx = DAT_00ae6624;
        const uint32_t q = esi0 / ecx;
        Ext accf = ext_i32(acc);
        if (q >= 3) {
            if (flag) accf = accf * ext_f32(DAT_005f0974);
            else if (bl == 0) accf = accf * ext_f32(DAT_005f0780);
            else accf = accf * ext_f32(DAT_005f0424);
            fov = 140.0f;
        } else {
            const Ext qf = ext_i64((int64_t)(uint64_t)q);
            if ((fcom(qf, ext_f32(DAT_005f0a14)) & 0x100) == 0) {
                if (flag) accf = accf * ext_f32(DAT_005f0518);
                else if (bl == 0) accf = accf * ext_f32(DAT_005f0a10);
                else accf = accf * ext_f32(DAT_005f0a0c);
                fov = 120.0f;
            }
        }

        const Ext x = accf * ext_f32(angle);
        DAT_00a53288 = narrow_f32(x);                       // fst dword keeps st0
        const Ext x2 = x * ext_f32(DAT_005f0828);
        const Ext m1 = ((fcom(ext_f32(DAT_005f09fc), x2) & 0x4100) != 0)
                           ? x2 : ext_f32(DAT_005f09fc);
        const int32_t edx = g_nView_Count;
        DAT_00a533f8 = 0x460ca000u;
        DAT_00a4fbc0 = narrow_f32(m1);                      // fst dword keeps st0
        if (edx == 2)
            DAT_00a53288 = narrow_f32(ext_f32(DAT_00a53288) / ext_f32(aspect));
        const Ext v = ext_f32(DAT_005f0a08) /
                      (ext_f32(DAT_00a53288) * ext_f32(DAT_005f0828));
        const Ext m2 = ((fcom(ext_f32(DAT_005f06dc), v) & 0x4100) != 0)
                           ? v : ext_f32(DAT_005f06dc);
        Ext chosen;
        const int sw = fcom(ext_f32(fov), m2) & 0x500;      // test ah,5; jp
        if (sw == 0 || sw == 0x500) {
            chosen = ((fcom(ext_f32(DAT_005f06dc), v) & 0x4100) != 0)
                         ? v : ext_f32(DAT_005f06dc);
        } else {
            chosen = ext_f32(fov);
        }
        DAT_00a532a0 = narrow_f32(chosen * ext_f32(DAT_005f084c) * ext_f32(DAT_005f0a04));
        if (edx == 2)
            DAT_00a532d0 = narrow_f32(ext_i64((int64_t)esi0) / ext_i32((int32_t)(ecx >> 1)));
        else
            DAT_00a532d0 = narrow_f32(ext_i64((int64_t)esi0) / ext_i32((int32_t)ecx));
        const Ext qv = ext_f32(DAT_005f0424) / ext_f32(DAT_00a532d0);
        const Ext tanv = fptan(ext_f32(DAT_00a532a0) * ext_f32(DAT_005f0424));
        const Ext t = qv / (ext_f32(DAT_005f0424) / tanv);
        const Ext a90 = fpatan(t, ext_one());
        DAT_00a53290 = narrow_f32(a90 + a90);               // fadd st(0), st(0)

        Ext s;
        if (bl == 0) s = ext_f32(DAT_00645958);
        else if (bl == 0xc0) s = ext_f32(DAT_005f09fc);
        else s = m1;
        DAT_00a4fd50 = DAT_00a532a0;                        // fst dword keeps st0
        DAT_00a4f5a4 = 0x460ca000u;
        DAT_00a4fccc = DAT_00a53290;
        float* const m = GP4_ARRAY(float, 0x00a50ac8);
        for (int i = 0; i < 16; ++i) m[i] = 0.0f;
        DAT_00a51fc0 = narrow_f32(s);
        const Ext nearfar = ext_f32(DAT_005f0a00) / (ext_f32(DAT_005f0a00) - s);
        const float nf = narrow_f32(nearfar);
        GP4_GLOBAL(uint32_t, 0x00a50af4) = 0x3f800000u;     // m[11] = 1.0f
        GP4_GLOBAL(float, 0x00a50af0) = nf;                 // m[10] = q
        uint8_t* const obj = g_pD3DEngine;
        GP4_GLOBAL(float, 0x00a50ac8) = narrow_f32(
            ext(DAT_005f07c0) / fptan(ext_f32(DAT_00a532a0) * ext(DAT_005f07c8)));
        GP4_GLOBAL(float, 0x00a50adc) = narrow_f32(
            ext(DAT_005f07c0) / fptan(ext_f32(DAT_00a53290) * ext(DAT_005f07c8)));
        GP4_GLOBAL(float, 0x00a50b00) = narrow_f32(fchs(ext_f32(nf) * s));
        float* const dst = reinterpret_cast<float*>(obj + 0x2098);
        for (int i = 0; i < 16; ++i) dst[i] = m[i];
        IDirect3DDevice8* const dev = *reinterpret_cast<IDirect3DDevice8**>(obj + 8);
        dev->SetTransform(3, reinterpret_cast<const D3DMATRIX*>(m));
        DAT_00645964 = acc;
        DAT_0064595c = w;
        DAT_00645960 = h;
        return (int32_t)h;
    }
}
GP4_IMPL(0x00493aa0, FUN_00493aa0,
    "cdecl() -> i32; gfields={0x00645950:u32{=0,1,2,0xffffffff}, 0x00a69878:u32{200,256,320,400,512,640,800,720,360}, 0x00a6987c:u32[100..1200], 0x00a69880:i32[-4096..4096], 0x00ae6620:u32[1..4000], 0x00ae6624:u32[1..4000], 0x00a6e21c:u8{0,0xc0,1,5}, 0x00679bdc:i32{=11,9,5}, 0x007c2e6c:u8{=0,1}, 0x00a66380:i32[-5..120], 0x0064594c:i32{=2,0,1}, 0x00645968:f32{=0.5,1.0,2.0}, 0x00645958:f32{=0.5,1.0,4.0}, 0x00a4dc28:ptr[0x20e0]:{8:ptr[16]:com=IDirect3DDevice8}}")
