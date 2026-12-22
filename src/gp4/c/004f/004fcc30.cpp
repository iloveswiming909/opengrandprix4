#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Plane_004fcc30 {
    float A;
    float B;
    float C;
    float D;
};
struct Unknown_004fcc30 {
    uint8_t Unknown00[0x41c];
    Plane_004fcc30 Planes41c[8];
};
#pragma pack(pop)

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)

// Builds plane `index` of the table at +0x41c from three points (p3,p4,p5),
// (p6,p7,p8), (p9,p10,p11): the normal is their cross product, D its offset,
// then all four are scaled by DAT_005f0428 / |normal| and the scale is negated
// when the normal's B component compares below DAT_005f0420.
// FUNCTION: GP4 0x004fcc30
void __fastcall Plane_BuildFromPoints(Unknown_004fcc30* self, void* /*edx*/,
                             int index,
                             float p3, float p4, float p5,
                             float p6, float p7, float p8,
                             float p9, float p10, float p11) {
    using namespace gp4::x87;

    Ext a1 = ext_f32(p6) - ext_f32(p3);
    Ext a2 = ext_f32(p7) - ext_f32(p4);
    Ext a3 = ext_f32(p8) - ext_f32(p5);
    Ext a4 = ext_f32(p9) - ext_f32(p3);
    Ext a5 = ext_f32(p10) - ext_f32(p4);
    Ext a6 = ext_f32(p11) - ext_f32(p5);

    // a4 and a5 pass through the original's f32 stack slots before reuse.
    Ext a4x = ext_f32(narrow_f32(a4));
    Ext a5x = ext_f32(narrow_f32(a5));

    Ext nA = a6 * a2 - a5x * a3;    // stored to [esp+0x20] as f32
    Ext nB = a3 * a4x - a6 * a1;    // stored to [esp+0x10] as f32
    Ext nC = a1 * a5x - a4x * a2;   // kept at full precision

    Ext nAf = ext_f32(narrow_f32(nA));
    Ext nBf = ext_f32(narrow_f32(nB));

    Ext d = ext_f32(p5) * nC;
    d = d + nBf * ext_f32(p4);
    d = d + nAf * ext_f32(p3);
    Ext nD = fchs(d);               // kept at full precision

    Ext len = fsqrt((nBf * nBf + nAf * nAf) + nC * nC);
    Ext scale = ext_f32(DAT_005f0428) / len;

    const uint16_t sw = fcom(nBf, ext_f32(DAT_005f0420));
    if (((sw & 0x0100u) != 0u) != ((sw & 0x0400u) != 0u))
        scale = fchs(scale);

    Plane_004fcc30* plane = &self->Planes41c[index];
    plane->A = narrow_f32(nAf * scale);
    plane->B = narrow_f32(nBf * scale);
    plane->C = narrow_f32(nC * scale);
    plane->D = narrow_f32(nD * scale);
}
GP4_IMPL(0x004fcc30, Plane_BuildFromPoints,
    "thiscall(ptr[0x4a0]:f32, i32[0..7], f32, f32, f32, f32, f32, f32, f32, f32, f32) -> void")
