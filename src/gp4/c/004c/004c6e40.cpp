#include <gp4/gp4.h>
#include <gp4/x87.h>

#define g_bView_ModeForRenderer GP4_GLOBAL(uint8_t, 0x00a6e21c)
#define DAT_00a519e0 GP4_GLOBAL(float, 0x00a519e0)
#define arrCars GP4_ARRAY(uint32_t, 0x00a51fd8)
#define DAT_00a53a94 GP4_GLOBAL(uint32_t, 0x00a53a94)
#define DAT_00a663c0 GP4_GLOBAL(uint32_t, 0x00a663c0)
#define DAT_00a70b04 GP4_ARRAY(uint8_t, 0x00a70b04)
#define DAT_00a717ac GP4_GLOBAL(uint8_t, 0x00a717ac)
#define DAT_00a717ad GP4_GLOBAL(uint8_t, 0x00a717ad)
#define DAT_00a717b8 GP4_GLOBAL(uint32_t, 0x00a717b8)
#define DAT_00a717bc GP4_GLOBAL(uint32_t, 0x00a717bc)
#define DAT_00a717d0 GP4_GLOBAL(uint32_t, 0x00a717d0)
#define DAT_00a717d4 GP4_GLOBAL(uint32_t, 0x00a717d4)
#define DAT_00a717d8 GP4_GLOBAL(uint32_t, 0x00a717d8)
#define DAT_00a717e0 GP4_GLOBAL(uint32_t, 0x00a717e0)
#define DAT_00a717e4 GP4_GLOBAL(uint32_t, 0x00a717e4)
#define DAT_00a717e8 GP4_GLOBAL(uint8_t, 0x00a717e8)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f0578 GP4_GLOBAL(float, 0x005f0578)
#define DAT_005f08f0 GP4_GLOBAL(float, 0x005f08f0)
#define DAT_005f0ca8 GP4_GLOBAL(float, 0x005f0ca8)
#define DAT_0065f07c GP4_GLOBAL(float, 0x0065f07c)

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::narrow_f32;

// The original never writes its two incoming argument slots; the compiled body may reuse
// them as scratch, so the raw incoming bits are captured first and written back at exit
// through these noinline helpers (the &param addresses are the caller-owned slots).
static __declspec(noinline) void CaptureArgs_004c6e40(const uint32_t* sLo,
                                                    const uint32_t* sHi, uint32_t* inLo,
                                                    uint32_t* inHi) {
    *inLo = *sLo;
    *inHi = *sHi;
}
static __declspec(noinline) void RestoreArgs_004c6e40(uint32_t* sLo, uint32_t* sHi,
                                                    uint32_t inLo, uint32_t inHi) {
    *sLo = inLo;
    *sHi = inHi;
}

static int32_t ftol87(const Ext& v) {
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return (int32_t)c.eax;
}

// fnstsw ax; test ah,5; jp -> taken when C0 == C2 (even parity of C0|C2).
static bool jp5(uint16_t sw) { return ((sw >> 8) & 1) == ((sw >> 10) & 1); }

// FUNCTION: GP4 0x004c6e40
int __cdecl FUN_004c6e40(uint32_t arg_lo, uint32_t arg_hi) {
    uint32_t in_lo, in_hi;
    CaptureArgs_004c6e40(&arg_lo, &arg_hi, &in_lo, &in_hi);
    const uint8_t ac = DAT_00a717ac;
    int32_t ret;
    const int64_t arg64 = (int64_t)(((uint64_t)in_hi << 32) | in_lo);

    if (!ac || !DAT_00a717ad) {
        // 0x4c7318: feature disabled - accumulate into the e0:e4 counter.
        const int64_t e64 =
            (int64_t)(((uint64_t)DAT_00a717e4 << 32) | DAT_00a717e0);
        if (arg64 <= e64) {
            const uint64_t r = (uint64_t)e64 - (uint64_t)arg64;
            DAT_00a717e0 = (uint32_t)r;
            DAT_00a717e4 = (uint32_t)(r >> 32);
            DAT_00a717bc = 0xffffffff;
            ret = (int32_t)(uint32_t)(r >> 32);
            goto out;
        }
        DAT_00a717d8 = DAT_00a717d8 + 1;
        const int64_t v =
            (int64_t)((uint64_t)e64 - (uint64_t)arg64) + 0x7a120;
        const uint64_t clamped = v < 0x3e8 ? 0x3e8 : (v > 0x7a120 ? 0x7a120 : (uint64_t)v);
        DAT_00a717e0 = (uint32_t)clamped;
        DAT_00a717e4 = (uint32_t)(clamped >> 32);
        if (ac && (g_bView_ModeForRenderer == 0x80 || DAT_00a663c0 == 0 ||
                   (uint32_t)ftol87(ext_f32(DAT_00a519e0)) <= DAT_00a663c0)) {
            DAT_00a717ad = 1;
        }
        ret = gp4::cdecl_<0x004c6550, int>();
        DAT_00a717bc = 0xffffffff;
        goto out;
    }

    DAT_00a717e8 = 0;
    {
        const int64_t d64 =
            (int64_t)(((uint64_t)DAT_00a717d4 << 32) | DAT_00a717d0);
        if (arg64 <= d64) {
            // 0x4c72f2: still counting down.
            const uint64_t r = (uint64_t)d64 - (uint64_t)arg64;
            DAT_00a717d0 = (uint32_t)r;
            DAT_00a717d4 = (uint32_t)(r >> 32);
            ret = (int32_t)in_hi;
            goto out;
        }
    }

    if (g_bView_ModeForRenderer != 0x80 && DAT_00a663c0 != 0 &&
        (ret = ftol87(ext_f32(DAT_00a519e0)), (uint32_t)ret > DAT_00a663c0)) {
        DAT_00a717ad = 0;
        DAT_00a717e0 = 0;
        DAT_00a717e4 = 0;
        goto reset;
    }

    {
        const uint32_t b8 = DAT_00a717b8;
        if (b8 == 0 || (gp4::cdecl_<0x005db0e7, int>() & 7) == 0) {
            // 0x4c7280: pick a random car, scanning forward for one with the flag.
            const uint32_t r = (uint32_t)gp4::cdecl_<0x005db0e7, int>();
            uint32_t edx = r % DAT_00a53a94;
            DAT_00a717bc = edx;
            uint32_t cp = arrCars[edx];
            const uint8_t f = GP4_FIELD(uint8_t, cp, 0x4a54);
            if (f != 0) {
                ret = (int32_t)(((r / DAT_00a53a94) & 0xffffff00u) | f);
            } else {
                uint32_t c2 = 0;
                for (;;) {
                    edx = (edx + 1) % 22;
                    DAT_00a717bc = edx;
                    cp = arrCars[edx];
                    ret = (int32_t)cp;
                    if (GP4_FIELD(uint8_t, cp, 0x4a54) != 0) break;
                    if (++c2 >= 22) break;
                }
            }
            DAT_00a717bc = 0xffffffffu - edx;
            goto reset;
        }

        const uint32_t saved_bc = DAT_00a717bc;
        DAT_00a717bc = 0;
        if (b8 <= 1) {
            ret = (int32_t)saved_bc;
            goto reset;
        }

        float box[2] = {2.0f, 0.0f};
        uint32_t arr[10];
        for (int i = 0; i < 10; ++i) arr[i] = 0;

        uint8_t* cam = DAT_00a70b04;
        for (uint32_t esi = 0; esi < b8; ++esi) {
            int32_t acc = 0;
            const uint32_t numCars = DAT_00a53a94;
            for (uint32_t ci = 0; ci < numCars; ++ci) {
                const uint32_t car = arrCars[ci];
                if (GP4_FIELD(uint8_t, car, 0x4a54) == 0) continue;
                float pos[3];
                pos[0] = GP4_FIELD(float, car, 0x364);
                pos[1] = GP4_FIELD(float, car, 0x368);
                pos[2] = GP4_FIELD(float, car, 0x36c);
                if (gp4::cdecl_<0x00446620, int>(cam - 0xc4, box, pos, 0, 0, 0) == 0)
                    continue;
                gp4::stdcall_<0x0055bdef, void>(pos, pos, cam);
                const Ext p = ext_f32(*(float*)(cam - 0x34)) * ext_f32(DAT_005f0578) *
                              ext_f32(pos[2]);
                const float P = narrow_f32(p);
                if (jp5(gp4::x87::fcom(p, ext_f32(DAT_0065f07c)))) continue;

                gp4::stdcall_<0x0055bdef, void>(pos, pos, cam + 0x40);
                const Ext yy = ext_f32(pos[1]) * ext_f32(pos[1]);
                const Ext xx = ext_f32(pos[0]) * ext_f32(pos[0]);
                const Ext r = gp4::x87::fsqrt(yy + xx);
                const Ext T = ext_f32(DAT_005f0428);
                const Ext m = jp5(gp4::x87::fcom(T, r)) ? r : T;

                float mat[16];
                const float* src = (const float*)(car + 0x334);
                for (int k = 0; k < 16; ++k) mat[k] = src[k];
                mat[12] = 0.0f;  // rotation only: the car's own position is added below
                mat[13] = 0.0f;
                mat[14] = 0.0f;
                const Ext A = (T - m) / ext_f32(DAT_0065f07c);
                const float B = narrow_f32(A * (ext_f32(DAT_0065f07c) - ext_f32(P)));

                float vec[3] = {0.0f, 0.0f, 1.0f};
                gp4::stdcall_<0x0055bdef, void>(vec, vec, mat);
                vec[0] = narrow_f32(ext_f32(GP4_FIELD(float, car, 0x364)) + ext_f32(vec[0]));
                vec[1] = narrow_f32(ext_f32(GP4_FIELD(float, car, 0x368)) + ext_f32(vec[1]));
                vec[2] = narrow_f32(ext_f32(vec[2]) + ext_f32(GP4_FIELD(float, car, 0x36c)));
                gp4::stdcall_<0x0055bdef, void>(vec, vec, cam);
                gp4::stdcall_<0x0055bdef, void>(vec, vec, cam + 0x40);

                uint16_t sw = gp4::x87::fcom(gp4::x87::fabs(ext_f32(vec[0])),
                                             gp4::x87::fabs(ext_f32(pos[0])));
                Ext b = ext_f32(B);
                if (!jp5(sw)) b = b + b;
                sw = gp4::x87::fcom(gp4::x87::fabs(ext_f32(vec[1])),
                                    gp4::x87::fabs(ext_f32(pos[1])));
                if (!jp5(sw)) b = b * ext_f32(DAT_005f08f0);
                b = b * ext_f32(DAT_005f0ca8);
                acc += ftol87(b);
            }
            if (esi == saved_bc) acc += acc;
            if (acc < 0) acc = 0;
            if (acc > 0xffff) acc = 0xffff;
            arr[esi] = (esi << 16) | (uint32_t)acc;
            cam += 0x144;
        }

        gp4::cdecl_<0x005daeba, void>(arr, b8, 4, reinterpret_cast<void*>(0x004c6e10));

        if ((arr[0] & 0xffff) != 0) {
            // 0x4c7229: entries tied with the previous pick keep it in play.
            const uint32_t want = saved_bc & 0xffff;
            uint32_t esi2 = 1;
            while (esi2 < b8 && (arr[esi2] & 0xffff) == want) ++esi2;
            if (esi2 > 1) {
                const uint32_t d = (uint32_t)gp4::cdecl_<0x005db0e7, int>() % esi2;
                ret = (int32_t)(arr[d] >> 16);
            } else {
                ret = (int32_t)(arr[0] >> 16);
            }
            DAT_00a717bc = (uint32_t)ret;
            goto reset;
        }

        // 0x4c71cf: no camera scored anything - random car, scanning forward.
        {
            const uint32_t r = (uint32_t)gp4::cdecl_<0x005db0e7, int>();
            uint32_t edx = r % DAT_00a53a94;
            DAT_00a717bc = edx;
            uint32_t cp = arrCars[edx];
            ret = (int32_t)cp;
            if (GP4_FIELD(uint8_t, cp, 0x4a54) == 0) {
                uint32_t c2 = 0;
                for (;;) {
                    edx = (edx + 1) % 22;
                    DAT_00a717bc = edx;
                    cp = arrCars[edx];
                    ret = (int32_t)cp;
                    if (GP4_FIELD(uint8_t, cp, 0x4a54) != 0) break;
                    if (++c2 >= 22) break;
                }
            }
            DAT_00a717bc = 0xffffffffu - edx;
        }
    }

reset:
    DAT_00a717d4 = 0;
    DAT_00a717d0 = 0x1e8480;
out:
    RestoreArgs_004c6e40(&arg_lo, &arg_hi, in_lo, in_hi);
    return ret;
}
// The ten cameras (stride 0x144 from 0xa70a40): six clip planes, 0x90 the depth scale, 0xc4 the view
// matrix, 0x104 the projection. Most plane distances are negative enough for the cars to be inside.
GP4_IMPL(0x004c6e40, FUN_004c6e40,
         "cdecl(u32{0,1,1000,0x7a000,0x7a500}, u32{=0,1,0xffffffff,0x7fffffff}) -> i32; "
         "gfields={0x00a717e8:u8, 0x00a717ac:u8{0,1,1,1}, 0x00a717ad:u8{0,1,1,1}, 0x00a717b8:u32[0..10], "
         "0x00a717bc:u32{0,1,2,3,0xffff,0x10000,0xffffffff}, 0x00a717d0:u32{0,1,1000,0x1e8480}, "
         "0x00a717d4:u32{0,1,0xffffffff}, 0x00a717e0:u32{0,1,1000,0x7a120}, "
         "0x00a717e4:u32{0,1,0xffffffff,0x80000000}, 0x00a6e21c:u8{0x80,1,2}, "
         "0x00a663c0:u32{0,10,0x80000000}, 0x00a519e0:f32{=0.0,5.0,-5.0,1e9}, "
         "0x00a53a94:u32[1..22], "
         "0x00a51fd8*22/4:ptr[0x4a58]:{0x334*16/4:f32[-1..1], 0x370:f32{=1.0}, 0x4a54:u8{=0,0,0,0,0,0,1}}, "
         "0x00a70a40*810/4:f32[-1..1], "
         "0x00a70b44*10/0x144:f32[-0.3..0.3], 0x00a70b48*10/0x144:f32[-0.3..0.3], "
         "0x00a70b54*10/0x144:f32[-0.3..0.3], 0x00a70b58*10/0x144:f32[-0.3..0.3], "
         "0x00a70b64*10/0x144:f32[-0.3..0.3], 0x00a70b68*10/0x144:f32[-0.3..0.3], "
         "0x00a70b74*10/0x144:f32[-0.3..0.3], 0x00a70b78*10/0x144:f32[-0.3..0.3], "
         "0x00a70a4c*10/0x144:f32{=-4.0,-4.0,-4.0,-4.0,-1.0,1.0,6.0}, "
         "0x00a70a5c*10/0x144:f32{=-4.0,-4.0,-4.0,-4.0,-1.0,1.0,6.0}, "
         "0x00a70a6c*10/0x144:f32{=-4.0,-4.0,-4.0,-4.0,-1.0,1.0,6.0}, "
         "0x00a70a7c*10/0x144:f32{=-4.0,-4.0,-4.0,-4.0,-1.0,1.0,6.0}, "
         "0x00a70a8c*10/0x144:f32{=-4.0,-4.0,-4.0,-4.0,-1.0,1.0,6.0}, "
         "0x00a70ad0*10/0x144:f32{=0.0,1.0,100.0,1e6,1e8}, "
         "0x00a70b10*10/0x144:f32{=0.0}, 0x00a70b20*10/0x144:f32{=0.0}, "
         "0x00a70b30*10/0x144:f32{=0.0}, 0x00a70b40*10/0x144:f32{=1.0}, "
         "0x00a70b50*10/0x144:f32{=0.0}, 0x00a70b60*10/0x144:f32{=0.0}, "
         "0x00a70b70*10/0x144:f32{=0.0,1.0}, 0x00a70b80*10/0x144:f32{=1.0,2.0,4.0}, "
         "0x00a717d8:u32, 0x00a717b4:u32{=0,1,2,3}, 0x00a716e8*4/4:u32[0..3], 0x0065f074:i32[0..3], 0x0065f078:i32, "
         "0x00a717a8:ptr[0x210]:{0x1b0:u32{=4}, 0x1b4:ptr[0xd0]:{8*4/0x34:ptr[0x18]:{0x14:ptr[0xa0]:bytes}, "
         "0xc*4/0x34:u32[0..3]}, 0x20c:ptr[0x20]:bytes}}")
