#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_00453ab0_Cell {
    uint16_t* Tris00;    // triangle indices of this grid cell
    uint16_t Count04;    // number of entries in Tris00
};
struct Unknown_00453ab0_Tri {
    uint16_t Vert00[3];  // vertex indices into [0x9fb0c0]
    uint16_t Code06;
    float A08;
    float B0C;
    float C10;
    float D14;
};
struct Unknown_00453ab0_Vert {
    float X00;
    float Y04;
    float Z08;
};
#pragma pack(pop)

#define DAT_005f0420 GP4_GLOBAL(float,    0x005f0420)
#define DAT_009fb038 GP4_GLOBAL(uint32_t, 0x009fb038)
#define DAT_009fb040 GP4_GLOBAL(uint32_t, 0x009fb040)
#define DAT_009fb044 GP4_GLOBAL(uint32_t, 0x009fb044)
#define DAT_009fb04c GP4_GLOBAL(uint32_t, 0x009fb04c)
#define DAT_009fb050 GP4_GLOBAL(float,    0x009fb050)
#define DAT_009fb054 GP4_GLOBAL(uint32_t, 0x009fb054)
#define DAT_009fb058 GP4_GLOBAL(uint8_t,  0x009fb058)
#define DAT_009fb05c GP4_GLOBAL(uint32_t, 0x009fb05c)
#define DAT_009fb060 GP4_GLOBAL(float,    0x009fb060)
#define DAT_009fb068 GP4_GLOBAL(float,    0x009fb068)
#define DAT_009fb070 GP4_GLOBAL(float,    0x009fb070)
#define DAT_009fb074 GP4_GLOBAL(float,    0x009fb074)
#define DAT_009fb078 GP4_GLOBAL(float,    0x009fb078)
#define DAT_009fb07c GP4_GLOBAL(uint32_t, 0x009fb07c)
#define DAT_009fb080 GP4_GLOBAL(uint32_t, 0x009fb080)
#define DAT_009fb094 GP4_GLOBAL(uint32_t, 0x009fb094)
#define DAT_009fb09c GP4_GLOBAL(float,    0x009fb09c)
#define DAT_009fb0a0 GP4_GLOBAL(uint32_t, 0x009fb0a0)
#define DAT_009fb0a4 GP4_GLOBAL(uint32_t, 0x009fb0a4)
#define DAT_009fb0a8 GP4_GLOBAL(uint32_t, 0x009fb0a8)
#define DAT_009fb0ac GP4_GLOBAL(uint32_t, 0x009fb0ac)
#define DAT_009fb0bc GP4_GLOBAL(uint32_t, 0x009fb0bc)
#define DAT_009fb0c0 GP4_GLOBAL(uint32_t, 0x009fb0c0)

static uint32_t sign_of_00453ab0(float v) {
    union { float f; uint32_t u; } cvt;
    cvt.f = v;
    return cvt.u & 0x80000000u;
}

// FUNCTION: GP4 0x00453ab0
int __cdecl FUN_00453ab0(float* param_1)
{
    using namespace gp4::x87;

    const Unknown_00453ab0_Vert* verts =
        reinterpret_cast<const Unknown_00453ab0_Vert*>(DAT_009fb0c0);
    uint32_t cell_index = DAT_009fb07c;
    uint32_t ti = DAT_009fb054;
    Unknown_00453ab0_Cell* cell;

scan_cell:
    cell = reinterpret_cast<Unknown_00453ab0_Cell*>(DAT_009fb0a0) + cell_index;
    if (ti < (uint32_t)cell->Count04) {
        for (;;) {
            Unknown_00453ab0_Tri* tri;
            if (DAT_009fb058 == 0) {
                // Edge-function sign test for point (b070, b078) in the X/Z plane.
                tri = reinterpret_cast<Unknown_00453ab0_Tri*>(DAT_009fb0bc)
                      + cell->Tris00[ti];
                const Unknown_00453ab0_Vert& v0 = verts[tri->Vert00[0]];
                const Unknown_00453ab0_Vert& v1 = verts[tri->Vert00[1]];
                const Unknown_00453ab0_Vert& v2 = verts[tri->Vert00[2]];
                float e0 = narrow_f32(
                    (ext_f32(v0.X00) - ext_f32(DAT_009fb070))
                        * fchs(ext_f32(v1.Z08) - ext_f32(v0.Z08))
                    + (ext_f32(v0.Z08) - ext_f32(DAT_009fb078))
                        * (ext_f32(v1.X00) - ext_f32(v0.X00)));
                float e1 = narrow_f32(
                    (ext_f32(v1.X00) - ext_f32(DAT_009fb070))
                        * fchs(ext_f32(v2.Z08) - ext_f32(v1.Z08))
                    + (ext_f32(v1.Z08) - ext_f32(DAT_009fb078))
                        * (ext_f32(v2.X00) - ext_f32(v1.X00)));
                float e2 = narrow_f32(
                    (ext_f32(v2.X00) - ext_f32(DAT_009fb070))
                        * fchs(ext_f32(v0.Z08) - ext_f32(v2.Z08))
                    + (ext_f32(v2.Z08) - ext_f32(DAT_009fb078))
                        * (ext_f32(v0.X00) - ext_f32(v2.X00)));
                uint32_t s2 = sign_of_00453ab0(e2);
                if (((sign_of_00453ab0(e1) ^ s2) | (sign_of_00453ab0(e0) ^ s2)) != 0)
                    goto next_tri;
                if (param_1 == 0 && DAT_009fb038 != 1)
                    goto hit;
                Ext h;
                if (tri->B0C == DAT_005f0420) {
                    h = ext_f32(v0.Y04);
                } else {
                    h = (fchs(ext_f32(tri->D14))
                         - ext_f32(tri->C10) * ext_f32(DAT_009fb078)
                         - ext_f32(tri->A08) * ext_f32(DAT_009fb070))
                        / ext_f32(tri->B0C);
                }
                if (param_1 != 0) {
                    *param_1 = narrow_f32(h);
                    ti = DAT_009fb054;
                    cell_index = DAT_009fb07c;
                    verts = reinterpret_cast<const Unknown_00453ab0_Vert*>(DAT_009fb0c0);
                }
                if (DAT_009fb038 != 1)
                    goto hit;
                // fcomp b074; test ah,0x41; jnp = hit when h <= b074 (ordered)
                {
                    uint16_t m = fcom(h, ext_f32(DAT_009fb074)) & 0x4100;
                    if (m == 0x0100 || m == 0x4000)
                        goto hit;
                }
                goto next_tri;
            }

            {
                const uint16_t* tris_idx = cell->Tris00;
                uint32_t u11 =
                    ((reinterpret_cast<uint32_t>(tris_idx) - DAT_009fb0a4) >> 1) + ti;
                const uint8_t* mask = reinterpret_cast<const uint8_t*>(DAT_009fb0a8);
                if (DAT_009fb05c > DAT_009fb040
                    && (mask[u11 >> 2] & (uint8_t)(1u << ((u11 & 3u) * 2u))) != 0)
                    goto next_tri;
                if (DAT_009fb044 > DAT_009fb080
                    && (mask[u11 >> 2] & (uint8_t)(2u << ((u11 & 3u) * 2u))) != 0)
                    goto next_tri;
                tri = reinterpret_cast<Unknown_00453ab0_Tri*>(DAT_009fb0bc)
                      + tris_idx[ti];
                const Unknown_00453ab0_Vert& v0 = verts[tri->Vert00[0]];
                const Unknown_00453ab0_Vert& v1 = verts[tri->Vert00[1]];
                const Unknown_00453ab0_Vert& v2 = verts[tri->Vert00[2]];
                if (((fcom(ext_f32(v0.X00), ext_f32(DAT_009fb060)) & 0x4100) == 0
                     || (fcom(ext_f32(v1.X00), ext_f32(DAT_009fb060)) & 0x4100) == 0
                     || (fcom(ext_f32(v2.X00), ext_f32(DAT_009fb060)) & 0x4100) == 0)
                    && ((fcom(ext_f32(v0.Z08), ext_f32(DAT_009fb09c)) & 0x4100) == 0
                     || (fcom(ext_f32(v1.Z08), ext_f32(DAT_009fb09c)) & 0x4100) == 0
                     || (fcom(ext_f32(v2.Z08), ext_f32(DAT_009fb09c)) & 0x4100) == 0)
                    && ((fcom(ext_f32(v0.X00), ext_f32(DAT_009fb068)) & 0x0500) == 0x0100
                     || (fcom(ext_f32(v1.X00), ext_f32(DAT_009fb068)) & 0x0500) == 0x0100
                     || (fcom(ext_f32(v2.X00), ext_f32(DAT_009fb068)) & 0x0500) == 0x0100)
                    && ((fcom(ext_f32(v0.Z08), ext_f32(DAT_009fb050)) & 0x0500) == 0x0100
                     || (fcom(ext_f32(v1.Z08), ext_f32(DAT_009fb050)) & 0x0500) == 0x0100
                     || (fcom(ext_f32(v2.Z08), ext_f32(DAT_009fb050)) & 0x0500) == 0x0100)) {
                    goto hit;
                }
            }
        next_tri:
            ti = ti + 1;
            DAT_009fb054 = ti;
            if (ti >= (uint32_t)cell->Count04)
                break;
        }
    }

    if (DAT_009fb058 == 0)
        return 0;

advance_cell:
    DAT_009fb044 = DAT_009fb044 + 1;
    if (DAT_009fb044 > DAT_009fb094) {
        DAT_009fb044 = DAT_009fb080;
        DAT_009fb05c = DAT_009fb05c + 1;
    }
    ti = 0;
    DAT_009fb054 = 0;
    if (DAT_009fb05c > DAT_009fb04c)
        return 0;
    cell_index = DAT_009fb0ac * DAT_009fb05c + DAT_009fb044;
    DAT_009fb07c = cell_index;
    if (DAT_009fb038 != 1)
        goto scan_cell;
    cell = reinterpret_cast<Unknown_00453ab0_Cell*>(DAT_009fb0a0) + cell_index;
    if (cell->Count04 == 0)
        goto advance_cell;
    // DAT_009fb038 == 1 prefilter: scan only if some tri has a vertex below b074.
    for (;;) {
        const Unknown_00453ab0_Tri* tri =
            reinterpret_cast<const Unknown_00453ab0_Tri*>(DAT_009fb0bc)
            + cell->Tris00[ti];
        if ((fcom(ext_f32(verts[tri->Vert00[0]].Y04), ext_f32(DAT_009fb074)) & 0x0500) == 0x0100
            || (fcom(ext_f32(verts[tri->Vert00[1]].Y04), ext_f32(DAT_009fb074)) & 0x0500) == 0x0100
            || (fcom(ext_f32(verts[tri->Vert00[2]].Y04), ext_f32(DAT_009fb074)) & 0x0500) == 0x0100) {
            goto scan_cell;
        }
        ti = ti + 1;
        DAT_009fb054 = ti;
        if (ti >= (uint32_t)cell->Count04)
            goto advance_cell;
    }

hit:
    ti = ti + 1;
    DAT_009fb054 = ti;
    cell = reinterpret_cast<Unknown_00453ab0_Cell*>(DAT_009fb0a0) + cell_index;
    return reinterpret_cast<int>(
        reinterpret_cast<Unknown_00453ab0_Tri*>(DAT_009fb0bc) + cell->Tris00[ti - 1]);
}
GP4_IMPL(0x00453ab0, FUN_00453ab0, "cdecl(nptr[4]:f32) -> i32; gfields={0x009fb038:u32{=0,1},0x009fb040:u32{=0xffffffff},0x009fb058:u32{=0,1},0x009fb044:u32{=0},0x009fb04c:u32{=2},0x009fb05c:u32{=0},0x009fb080:u32{=0},0x009fb094:u32{=0},0x009fb0ac:u32{=1},0x009fb054:u32{=0},0x009fb07c:u32{=0},0x009fb050:f32{=50.0,10.0,-5.0},0x009fb060:f32{=-50.0,-10.0,5.0},0x009fb068:f32{=50.0,10.0,-5.0},0x009fb09c:f32{=-50.0,-10.0,5.0},0x009fb070:f32{=0.0,25.0,-25.0},0x009fb074:f32{=0.0,50.0,-50.0},0x009fb078:f32{=0.0,25.0,-25.0},0x009fb0a0:ptr[18]:{0*3/6:ptr[8]:u16[0..3],4*3/6:u16[0..4]},0x009fb0bc:ptr[96]:{0*4/24:u16[0..11],2*4/24:u16[0..11],4*4/24:u16[0..11],8*4/24:f32,12*4/24:f32{=0.0,9.5,-3.25},16*4/24:f32,20*4/24:f32},0x009fb0c0:ptr[144]:f32{=-100.0,100.0,-3.0,3.0,0.0}}")
