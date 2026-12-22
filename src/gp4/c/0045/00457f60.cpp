#include <gp4/gp4.h>
#include <gp4/x87.h>

// Half-extent factor (0.5) read from the image, as the original does.
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)

#pragma pack(push, 1)
// 0x3c-byte cached entry of a mesh table (see 0x0045b260): extent value, source value, input
// vector, transformed vector, valid flag.
struct Entry3c_00457f60 {
    float Value00;
    float Value04;
    float Vec08[3];
    uint8_t Unknown14[0x18];
    float Vec2c[3];
    uint8_t Valid38;
    uint8_t Unknown39[3];
};
struct Table_00457f60 {
    uint8_t Unknown00[4];
    Entry3c_00457f60* Entries04;
    uint8_t* Unknown08;
};
// 0x34-byte mesh link: a table of cached entries and the index into it.
struct Link34_00457f60 {
    uint8_t Unknown00[4];
    uint8_t* Unknown04;
    Table_00457f60* Table08;
    int32_t Index0c;
    uint8_t Unknown10[0x24];
};
struct Mesh_00457f60 {
    uint8_t Unknown00[0x1b0];
    uint32_t LinkCount1b0;
    Link34_00457f60* Links1b4;
    uint8_t Unknown1b8[0xe8];
};
#pragma pack(pop)

// x87 compare status: C3 (0x4000), C2 (0x0400), C0 (0x0100); a is st0, b is st1.
// Strictly less is the ordered C0-only case.
static bool Ext_IsLess(const gp4::x87::Ext& a, const gp4::x87::Ext& b) {
    const uint16_t sw = gp4::x87::fcom(a, b);
    return (sw & 0x100u) != 0 && (sw & 0x400u) == 0;
}

// Accumulates the bounding box of every link's sphere (center written to *center, radius to
// *radius), then returns the box center and the radius of the sphere around it.
// The spec pins each table entry's valid flag (0x38 = 1) so 0x0045b260 short-circuits to copying
// the entry's cached center and extent, and pins the dirty byte at +0x294 to 0 so MeshUpdateTransforms
// returns before reaching its todo callee 0x00457be0; those branches are then not exercised here.
// FUNCTION: GP4 0x00457f60
void __fastcall FUN_00457f60(Mesh_00457f60* self, void* /*edx*/, float* center, float* radius) {
    gp4::thiscall_<0x00457e70, int32_t>(self, -1, 0);

    constexpr float kF32Max = 3.402823466e+38f;
    float min0 = kF32Max, min1 = kF32Max, min2 = kF32Max;
    float max0 = -kF32Max, max1 = -kF32Max, max2 = -kF32Max;

    const uint32_t count = self->LinkCount1b0;
    for (uint32_t i = 0; i < count; ++i) {
        float c[3];
        float r;
        if (gp4::thiscall_<0x0045b260, int32_t>(self->Links1b4 + i, c, &r)) {
            const gp4::x87::Ext rr = gp4::x87::ext_f32(r);
            const gp4::x87::Ext d0 = gp4::x87::ext_f32(c[0]) - rr;
            const gp4::x87::Ext d1 = gp4::x87::ext_f32(c[1]) - rr;
            const gp4::x87::Ext d2 = gp4::x87::ext_f32(c[2]) - rr;
            if (!Ext_IsLess(gp4::x87::ext_f32(min0), d0)) min0 = gp4::x87::narrow_f32(d0);
            if (!Ext_IsLess(gp4::x87::ext_f32(min1), d1)) min1 = gp4::x87::narrow_f32(d1);
            if (!Ext_IsLess(gp4::x87::ext_f32(min2), d2)) min2 = gp4::x87::narrow_f32(d2);

            const gp4::x87::Ext s0 = gp4::x87::ext_f32(c[0]) + rr;
            const gp4::x87::Ext s1 = gp4::x87::ext_f32(c[1]) + rr;
            const gp4::x87::Ext s2 = gp4::x87::ext_f32(c[2]) + rr;
            // The max keeps the running value only when it is strictly greater (C0 and C3 clear).
            if ((gp4::x87::fcom(gp4::x87::ext_f32(max0), s0) & 0x4100u) != 0) max0 = gp4::x87::narrow_f32(s0);
            if ((gp4::x87::fcom(gp4::x87::ext_f32(max1), s1) & 0x4100u) != 0) max1 = gp4::x87::narrow_f32(s1);
            if ((gp4::x87::fcom(gp4::x87::ext_f32(max2), s2) & 0x4100u) != 0) max2 = gp4::x87::narrow_f32(s2);
        }
    }

    const gp4::x87::Ext h0 = (gp4::x87::ext_f32(max0) - gp4::x87::ext_f32(min0)) * gp4::x87::ext_f32(DAT_005f0424);
    const gp4::x87::Ext h1 = (gp4::x87::ext_f32(max1) - gp4::x87::ext_f32(min1)) * gp4::x87::ext_f32(DAT_005f0424);
    const gp4::x87::Ext h2 = (gp4::x87::ext_f32(max2) - gp4::x87::ext_f32(min2)) * gp4::x87::ext_f32(DAT_005f0424);

    center[0] = gp4::x87::narrow_f32(h0 + gp4::x87::ext_f32(min0));
    center[1] = gp4::x87::narrow_f32(h1 + gp4::x87::ext_f32(min1));
    center[2] = gp4::x87::narrow_f32(h2 + gp4::x87::ext_f32(min2));
    *radius = gp4::x87::narrow_f32(gp4::x87::fsqrt((h2 * h2 + h1 * h1) + h0 * h0));
}

GP4_IMPL(0x00457f60, FUN_00457f60,
         "thiscall(ptr[0x2a0]:{0x1b0:u32[0..3], 0x1b4:ptr[0xa0]:{0x8*3/0x34:ptr[0x10]:{4:ptr[0x3c]:{"
         "0:f32, 0x2c*3/4:f32, 0x38:u8{=1}}}, 0xc*3/0x34:i32{=0}}, 0x294:u8{=0}}, ptr[0x10]:bytes, "
         "ptr[0x10]:bytes) -> void")
