#include <gp4/gp4.h>
#include <gp4/x87.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::narrow_f32;
using gp4::x87::fcom;
using gp4::x87::fchs;
using gp4::x87::fsqrt;

#define DAT_00a6e21c GP4_GLOBAL(uint8_t, 0x00a6e21c)
#define DAT_00679bdc GP4_GLOBAL(int32_t, 0x00679bdc)
#define DAT_00a4df50 GP4_GLOBAL(int32_t, 0x00a4df50)
#define DAT_00a51f58 GP4_GLOBAL(uint8_t, 0x00a51f58)
#define DAT_00a53378 GP4_GLOBAL(uint8_t, 0x00a53378)
#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f0880 GP4_GLOBAL(float, 0x005f0880)
#define DAT_005f0928 GP4_GLOBAL(float, 0x005f0928)
#define DAT_005f0988 GP4_GLOBAL(float, 0x005f0988)
#define viewCameraCar GP4_ARRAY(int32_t, 0x00a5110c)
#define arrCars GP4_ARRAY(uint8_t *, 0x00a51fd8)

// Float bit pattern for the u32 args FUN_00494ab0 takes.
static uint32_t fbits(float f) { union { float f; uint32_t u; } c; c.f = f; return c.u; }

// FUNCTION: GP4 0x00494690
uint8_t __cdecl FUN_00494690()
{
    uint8_t mode = DAT_00a6e21c;
    if (mode == 0x80) return 0;

    // Locals mirror the original's 0x50-byte frame: F[k] == dword at esp+4k.
    // Pointer args to the callees must alias exactly like the original stack.
    float F[0x14];
    float* const V = F + 2;   // esp+0x08: camera-space point (also FUN_00494ad0 'this')
    float* const B = F + 5;   // esp+0x14: camera-space direction
    void* const cam = &DAT_00a53378;

    V[0] = V[1] = V[2] = 0.0f;
    B[0] = B[1] = 0.0f; B[2] = 1.0f;
    gp4::thiscall_<0x0055bdef, void>(V, V, V, cam);
    gp4::stdcall_<0x0055be02, void>(B, B, cam);

    float AyOff = V[1] + DAT_005f0928;            // f32 store at esp+0x48
    int r = gp4::cdecl_<0x00453330, int>(V[0], AyOff, V[2], &F[1]);
    if (r == -1 || r == 1) return 0;
    float t = F[1];

    bool bVar2 = (mode == 0) || (mode == 0xc0 && DAT_00679bdc == 0xb);

    // tp = f32(t + C424); continue only while the 80-bit sum is above V.y.
    Ext s = ext_f32(t) + ext_f32(DAT_005f0424);
    float tp = narrow_f32(s);
    F[0] = tp;
    if (fcom(s, ext_f32(V[1])) & 0x4100) return 0;

    if (bVar2) {
        // ---- path at 0x49478c ----
        float* const D = F + 8;                 // esp+0x20
        float* const E = F + 17;                // esp+0x44
        D[0] = 0.0f; D[1] = 1.0f; D[2] = 0.0f;
        gp4::stdcall_<0x0055be02, void>(D, D, cam);

        Ext sA = ext_f32(t) + ext_f32(DAT_005f0424);
        tp = narrow_f32(sA);
        F[0] = tp;
        Ext f1 = sA - ext_f32(V[1]);            // kept 80-bit on the x87 stack
        if (fcom(f1, ext_f32(DAT_005f0420)) & 0x4100) return 0;

        // -D * C424: -D2 is narrowed to f32 and reloaded, -D0*C424 likewise;
        // -D1*C424 and -D2*C424 stay extended for the *f1 products.
        F[16] = narrow_f32(fchs(ext_f32(D[2])));                          // esp+0x40
        F[11] = narrow_f32(fchs(ext_f32(D[0])) * ext_f32(DAT_005f0424));  // esp+0x2c
        Ext nD1 = fchs(ext_f32(D[1])) * ext_f32(DAT_005f0424);
        Ext nD2 = ext_f32(F[16]) * ext_f32(DAT_005f0424);
        F[14] = narrow_f32(ext_f32(F[11]) * f1);     // rx -> esp+0x38
        F[15] = narrow_f32(nD1 * f1);                // ry -> esp+0x3c
        Ext rz = nD2 * f1;                           // stays extended

        Ext s1 = ext_f32(F[14]) + ext_f32(V[0]);     // rx + V.x held on the stack
        V[1] = narrow_f32(ext_f32(F[15]) + ext_f32(V[1]));
        V[2] = narrow_f32(ext_f32(V[2]) + rz);

        Ext w0 = ext_f32(B[0]) * ext_f32(DAT_005f0988);
        Ext w1 = ext_f32(B[1]) * ext_f32(DAT_005f0988);
        F[16] = narrow_f32(ext_f32(B[2]) * ext_f32(DAT_005f0988));  // w2 -> esp+0x40
        F[11] = narrow_f32(w0 * f1);                 // qx -> esp+0x2c
        F[12] = narrow_f32(w1 * f1);                 // qy -> esp+0x30
        F[13] = narrow_f32(ext_f32(F[16]) * f1);     // qz -> esp+0x34

        V[0] = narrow_f32(ext_f32(F[11]) + s1);
        V[1] = narrow_f32(ext_f32(F[12]) + ext_f32(V[1]));
        V[2] = narrow_f32(ext_f32(V[2]) + ext_f32(F[13]));

        B[1] = narrow_f32(ext_f32(B[1]) - (ext_f32(D[1]) * f1) * ext_f32(DAT_005f0880));
        gp4::thiscall_<0x0055bad9, void>(B, B, B);   // ecx = &B, stack [&B, &B]

        F[11] = B[0] + V[0];                         // E.x -> esp+0x2c
        F[12] = B[1] + V[1];                         // E.y -> esp+0x30
        F[13] = V[2] + B[2];                         // E.z -> esp+0x34
        E[0] = F[11]; E[1] = F[12]; E[2] = F[13];    // E copied to esp+0x44

        // clamp: if V.y <= tp it becomes tp (a raw f32 copy)
        if (fcom(ext_f32(V[1]), ext_f32(F[0])) & 0x4100) V[1] = F[0];

        gp4::stdcall_<0x0055d435, int>(&DAT_00a51f58, V, E, D);
        return 1;
    }

    // ---- path at 0x494935 ----
    float g = narrow_f32(ext_f32(F[0]) - ext_f32(V[1]));   // tp - V.y -> esp+0
    F[0] = g;
    float* const D2 = F + 14;   // esp+0x38
    float* const P1 = F + 8;    // esp+0x20: car position copy 1 (this of first FUN_00494ab0)
    float* const P2 = F + 11;   // esp+0x2c: car position copy 2, then W (res vector)
    float* const V4 = F + 17;   // esp+0x44: this of second FUN_00494ab0

    D2[0] = 0.0f; D2[1] = 1.0f; D2[2] = 0.0f;
    gp4::stdcall_<0x0055be02, void>(D2, D2, cam);

    uint8_t* car = arrCars[viewCameraCar[DAT_00a4df50]];
    float cx = GP4_FIELD(float, car, 0x364);
    float cy = GP4_FIELD(float, car, 0x368);
    float cz = GP4_FIELD(float, car, 0x36c);
    P1[0] = cx; P1[1] = cy; P1[2] = cz;
    P2[0] = cx; P2[1] = cy; P2[2] = cz;
    gp4::thiscall_<0x00494ab0, uint32_t>(P1,
        fbits(cx - V[0]), fbits(cy - V[1]), fbits(cz - V[2]));

    // len = fsqrt(P1.x^2 + P1.y^2 + P1.z^2) of the callee-updated copy, 80-bit
    Ext len = fsqrt(ext_f32(P1[0]) * ext_f32(P1[0]) +
                    ext_f32(P1[1]) * ext_f32(P1[1]) +
                    ext_f32(P1[2]) * ext_f32(P1[2]));
    P2[0] = P1[0]; P2[1] = P1[1]; P2[2] = P1[2];   // copy updated P1 -> esp+0x2c
    gp4::thiscall_<0x00494ab0, uint32_t>(V4,
        fbits(narrow_f32(ext_f32(B[0]) * len)),
        fbits(narrow_f32(ext_f32(B[1]) * len)),
        fbits(narrow_f32(ext_f32(B[2]) * len)));

    // FUN_00494ad0(this = &V (esp+8), arg1 = &P1 (esp+0x20), arg2 = &V4 (esp+0x44));
    // the original also leaves edx = &P1 at the call.
    gp4::Regs rr = {};
    rr.ecx = reinterpret_cast<uint32_t>(V);
    rr.edx = reinterpret_cast<uint32_t>(P1);
    const uint32_t ad0args[2] = {reinterpret_cast<uint32_t>(P1),
                                 reinterpret_cast<uint32_t>(V4)};
    gp4::call_regs_stdcall(0x00494ad0, rr, ad0args);
    const float* res = reinterpret_cast<const float*>(rr.eax);
    P2[0] = res[0]; P2[1] = res[1]; P2[2] = res[2];  // W -> esp+0x2c..0x34

    // V.y = (t + C424) * g + (C428 - g) * V.y  -- written into V[1] (esp+0xc)
    Ext p1 = (ext_f32(t) + ext_f32(DAT_005f0424)) * ext_f32(g);
    Ext p2 = (ext_f32(DAT_005f0428) - ext_f32(g)) * ext_f32(V[1]);
    V[1] = narrow_f32(p1 + p2);

    gp4::stdcall_<0x0055d435, int>(&DAT_00a51f58, V, P2, D2);
    return 1;
}
GP4_IMPL(0x00494690, FUN_00494690, "cdecl() -> u8; globals=layout=mesh_00453330; gfields={0x009fb0bc:ptr[48]:{0*2/24:u16[0..2], 2*2/24:u16[0..2], 4*2/24:u16[0..2], 6*2/24:u16{1,2,4,8,0x10,0x20,7,0xffff}, 8*2/24:f32{=0.0}, 0xc*2/24:u32{0x3f000000,0x3f400000,0x3f800000}, 0x10*2/24:f32{=0.0}, 0x14*2/24:f32[-30..30]}, 0x009fb0c0:ptr[36]:{0:f32[-1100000..-900000], 4*3/12:f32{=0.0}, 8:f32[-1100000..-900000], 0xc:f32[900000..1100000], 0x14:f32[-1100000..-900000], 0x18:f32[-1100000..-900000], 0x20:f32[900000..1100000]}, 0x009fb2d0:u32{=0x3f800000}, 0x00a53378:f32{=1.0}, 0x00a5338c:f32{=1.0}, 0x00a533a0:f32{=1.0}, 0x00a533b4:f32{=1.0}, 0x00a533a8:f32[-41000..41000], 0x00a533ac:f32{=-0.4,-0.2,0.0,0.2,0.4,0.49,0.6,1.0,10.0,-10.0}, 0x00a533b0:f32[-41000..41000], 0x00a6e21c:u8{0x80,0,0xc0,0x40}, 0x00679bdc:i32{0xb,0}, 0x00a4df50:i32[0..3], 0x00a5110c*4/4:i32[0..3], 0x00a51fd8*4/4:ptr[0x380]:{0x364*3/4:f32[-100000..100000]}}")
