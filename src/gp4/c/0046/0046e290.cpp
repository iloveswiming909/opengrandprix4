#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_0046e290 {
    uint8_t Unknown00[0x8];
    float   Field08;    // scales the interior-vertex height bump
    uint8_t Unknown0c[0x8];
    float   ScaleX14;   // multiplies the x component into out[0]
    float   ScaleY18;   // multiplies the y component into out[1]
    float   ScaleZ1c;   // multiplies the z component into out[2]
};
#pragma pack(pop)

using namespace gp4::x87;

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)   // 0.0 sentinel for the u/v defaults
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)   // 1.0
#define DAT_005f06b4 GP4_GLOBAL(float, 0x005f06b4)
#define DAT_005f078c GP4_GLOBAL(float, 0x005f078c)   // default v when v == 1.0
#define DAT_005f0790 GP4_GLOBAL(float, 0x005f0790)   // default v when v == 0.0
#define DAT_005f0794 GP4_GLOBAL(float, 0x005f0794)
#define DAT_00a49a78 GP4_GLOBAL(float, 0x00a49a78)   // byte-colour blend factor
#define DAT_00a49ac8 GP4_GLOBAL(float, 0x00a49ac8)   // x offset before the radius test
#define DAT_00a49ad0 GP4_GLOBAL(float, 0x00a49ad0)   // z offset before the radius test
#define DAT_00a49adc GP4_GLOBAL(float, 0x00a49adc)   // pow exponent for the colour mix

// The CRT float-to-int routine (0x005daabc): fistp qword under a truncating control word.
static int32_t FToI(const Ext& v) {
    gp4::Regs c = {};
    c.st_in = 1;
    set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

// Channel value = (1 - g) * b3 + g * (b1 * (1 - t) + b2 * t), through __ftol.
static int32_t BlendChannel(const Ext& g, const Ext& oneMinusT, const Ext& oneMinusG,
                            const Ext& b1, const Ext& b2, const Ext& b3) {
    Ext sum = b1 * oneMinusT + b2 * ext_f32(DAT_00a49a78);
    Ext v = sum * g + b3 * oneMinusG;
    return FToI(v);
}

// Sky-dome vertex writer for CSkyDome_SetupVertices: for grid position (p2, p3) it writes
// position out[0..2], a packed 0x00RRGGBB colour out[3] (the edge factor passes through
// pow(edge, DAT_00a49adc)) and texture coordinates out[4..5]. Interior grid vertices get a
// height bump and a radial falloff; edge vertices use the flat colour weight 1.0.
// FUNCTION: GP4 0x0046e290
int32_t __fastcall SkyDome_WriteVertex(Unknown_0046e290* self, void* /*edx*/, int32_t p2, int32_t p3,
                                float p4, float p5, float p6, float* out, float p8, float p9) {
    Ext g  = ext_f32(p4) * ext_f32(DAT_005f0794);
    Ext f2x = ext_i32(p3) * ext_f32(p5) + g;
    float f2 = narrow_f32(f2x);
    Ext f3 = g + ext_i32(p2) * ext_f32(p5);
    Ext q = (f3 * f3 + ext_f32(f2) * ext_f32(f2)) / (ext_f32(p4) * ext_f32(p4) * ext_f32(DAT_005f06b4));
    float local8;
    if ((fcom(ext_f32(DAT_005f0428), q) & 0x0500) == 0x0100)   // DAT_005f0428 < q
        local8 = 1.0f;
    else
        local8 = narrow_f32(q);

    float m = 0.0f;
    Ext p6e;
    if (p2 != 0 && p3 != 0 && p2 != 8 && p3 != 8) {
        p6e = (ext_f32(DAT_005f0428) - ext_f32(local8)) * ext_f32(self->Field08) + ext_f32(p6);
    } else {
        p6e = ext_f32(p6);
        m = 1.0f;
    }

    out[0] = narrow_f32(ext_f32(f2) * ext_f32(self->ScaleX14));
    out[2] = narrow_f32(f3 * ext_f32(self->ScaleZ1c));
    out[1] = narrow_f32(p6e * ext_f32(self->ScaleY18));

    if (m == DAT_005f0420) {                                  // interior vertex: radial falloff
        Ext x = ext_f32(out[0]) + ext_f32(DAT_00a49ac8);
        Ext z = ext_f32(out[2]) + ext_f32(DAT_00a49ad0);
        Ext r = fsqrt(z * z + x * x);
        Ext t = r / (ext_f32(p4) * ext_f32(DAT_005f0424));
        if ((fcom(ext_f32(DAT_005f0428), t) & 0x0500) == 0x0100)
            m = 1.0f;
        else
            m = narrow_f32(t);
    }

    // CRT pow wrapper 0x005dbcd0: st0 = exponent, st1 = base -> st0 = base ^ exponent.
    gp4::Regs c = {};
    c.st_in = 2;
    c.st_out = 1;
    set_in_st(c, 0, ext_f32(DAT_00a49adc));
    set_in_st(c, 1, ext_f32(m));
    gp4::call_regs(0x005dbcd0, c);
    Ext p = out_st(c, 0);

    Ext one = ext_f32(DAT_005f0428);
    Ext A = one - p;                       // 1 - pow(m, DAT_00a49adc)
    Ext B = one - ext_f32(DAT_00a49a78);   // 1 - blend factor
    Ext G = one - A;

    uint32_t d770 = GP4_GLOBAL(uint32_t, 0x00a49770);
    int32_t ch1 = BlendChannel(G, B, A,
        ext_i32(GP4_GLOBAL(uint8_t, 0x00a49772)),
        ext_i32(GP4_GLOBAL(uint8_t, 0x00a49ae2)),
        ext_i32(GP4_GLOBAL(uint8_t, 0x00a49ac6)));
    int32_t ch2 = BlendChannel(G, B, A,
        ext_i32((d770 >> 8) & 0xff),
        ext_i32(GP4_GLOBAL(uint8_t, 0x00a49ae1)),
        ext_i32(GP4_GLOBAL(uint8_t, 0x00a49ac5)));
    int32_t ch3 = BlendChannel(G, B, A,
        ext_i64((int64_t)(uint32_t)(d770 & 0xff)),
        ext_i64((int64_t)(uint32_t)GP4_GLOBAL(uint8_t, 0x00a49ae0)),
        ext_i64((int64_t)(uint32_t)GP4_GLOBAL(uint8_t, 0x00a49ac4)));
    reinterpret_cast<uint32_t*>(out)[3] = (((uint32_t)ch1 << 8) | (uint32_t)ch2) << 8 | (uint32_t)ch3;

    if (p8 == DAT_005f0420) p8 = 0.0078125f;    // 0x3c000000
    if (p9 == DAT_005f0420) p9 = DAT_005f0790;
    if (p8 == DAT_005f0428) p8 = 0.9921875f;    // 0x3f7e0000
    if (p9 == DAT_005f0428) p9 = DAT_005f078c;
    out[5] = p9;
    out[4] = p8;
    return *reinterpret_cast<int32_t*>(&p8);    // eax = bits of the final p8
}
GP4_IMPL(0x0046e290, SkyDome_WriteVertex,
    "thiscall(ptr[0x24]:{0x8:f32[-4..4],0x14:f32[-8..8],0x18:f32[-8..8],0x1c:f32[-8..8]}, i32[0..8], i32[0..8], f32[0.25..64], f32[-8..8], f32[-4..4], ptr[0x1c]:bytes, f32{=0,1,0.5,0.25}, f32{=0,1,0.5,0.25}) -> i32; globals=layout=skydome_0046e290")
