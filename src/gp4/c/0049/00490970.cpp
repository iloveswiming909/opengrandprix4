#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>
#include <string.h>

#define DAT_00a4dbe4 GP4_GLOBAL(uint32_t, 0x00a4dbe4)   // number of entries on the hit stack

using gp4::x87::ext_f32;
using gp4::x87::fchs;
using gp4::x87::narrow_f32;

#pragma pack(push, 1)
struct Vec3_00490970 { float X, Y, Z; };
struct Matrix_00490970 { float M[4][4]; };

struct RollSource_00490970 {        // 0x68 bytes, copied whole from the device object
    float Values[0x1a];
};

struct DevObj_00490970 {
    uint8_t  Pad00[0x08];
    IDirect3DDevice8* Device;       // +0x08
    uint8_t  Pad0c[0x204c];
    Matrix_00490970 View;           // +0x2058
    Matrix_00490970 Projection;     // +0x2098
    uint8_t  HasRollSource;         // +0x20d8
    uint8_t  Pad20d9[7];
    RollSource_00490970 RollSource; // +0x20e0
    uint8_t  Pad2148[0x2d8];
    Matrix_00490970 InverseView;    // +0x2420
    Matrix_00490970 TexGen;         // +0x2460
};

struct ViewRecord_00490970 {        // stride 0x78
    int32_t  TargetIndex;           // +0x00 index into Self::Targets
    uint8_t  Pad04[8];
    Vec3_00490970 Position;         // +0x0c
    Matrix_00490970 Rotation;       // +0x18
    uint8_t  Pad58[4];
    int32_t  TextureSlot;           // +0x5c index into Self::TextureIds
    uint8_t  Pad60[0x18];
};

struct ViewTable_00490970 {
    uint8_t  Pad00[0x3c4c];
    ViewRecord_00490970 Records[1]; // +0x3c4c
};

struct Self_00490970 {
    uint8_t  Pad00[0x0c];
    DevObj_00490970* Dev;           // +0x0c
    uint8_t  Pad10[4];
    ViewTable_00490970* Views;      // +0x14
    void*    Textures;              // +0x18
    uint8_t  Pad1c[0x1544];
    int32_t  TextureIds[0x25];      // +0x1560
    uint8_t  Pad15f4[4];
    void**   Targets;               // +0x15f8
};
#pragma pack(pop)

// Makes `view` the device object's view matrix and rebuilds what depends on it: the inverse view and the
// texture matrix (inverse view without translation, rolled, scaled by 0.85, mapped from -1..1 to 0..1).
// `roll` belongs to the caller. Without a roll source the original reads it uninitialised (stack residue), so
// the spec pins HasRollSource to 1: the path with 0 is not tested.
static void ApplyView(DevObj_00490970* dev, const Matrix_00490970& view, RollSource_00490970& roll) {
    Matrix_00490970 inverse, rotation, scale, texgen;
    dev->View = view;
    inverse = view;
    gp4::stdcall_<0x0055c8fa, void*>(&inverse, 0, &inverse);            // D3DXMatrixInverse
    dev->InverseView = inverse;
    inverse.M[3][0] = 0.0f;
    inverse.M[3][1] = 0.0f;
    inverse.M[3][2] = 0.0f;
    if (dev->HasRollSource)
        roll = dev->RollSource;
    const gp4::x87::Ext angle = gp4::x87::fpatan(fchs(ext_f32(roll.Values[16])), fchs(ext_f32(roll.Values[18])));
    gp4::stdcall_<0x0055ce65, void*>(&rotation, narrow_f32(angle));     // D3DXMatrixRotationZ
    gp4::stdcall_<0x0055c3ee, void*>(&inverse, &inverse, &rotation);    // D3DXMatrixMultiply
    memset(&texgen, 0, sizeof texgen);
    texgen.M[0][0] = 0.5f;
    texgen.M[2][1] = 0.5f;
    texgen.M[2][2] = 1.0f;
    texgen.M[3][0] = 0.5f;
    texgen.M[3][3] = 1.0f;
    gp4::stdcall_<0x0055ccbb, void*>(&scale, 0.85f, 0.85f, 0.85f);      // D3DXMatrixScaling
    gp4::stdcall_<0x0055c3ee, void*>(&texgen, &inverse, &texgen);
    gp4::stdcall_<0x0055c3ee, void*>(&texgen, &scale, &texgen);
    dev->TexGen = texgen;
    dev->Device->SetTransform(2, reinterpret_cast<const D3DMATRIX*>(&view));
}

static void ApplyProjection(DevObj_00490970* dev, const Matrix_00490970& projection) {
    dev->Projection = projection;
    dev->Device->SetTransform(3, reinterpret_cast<const D3DMATRIX*>(&projection));
}

// Draws the items on the hit stack as seen from view record `index`: view and projection are built from the
// record's position and rotation, lighting (render state 0x89) is switched off and 0x00490fe0 draws the stack
// if it is not empty. The record's target then gets the texture handle of the record's slot, and the view and
// projection found on entry are put back.
// FUNCTION: GP4 0x00490970
void __fastcall FUN_00490970(Self_00490970* self, void* /*edx*/, int32_t index)
{
    const Matrix_00490970 savedView = self->Dev->View;
    const Matrix_00490970 savedProjection = self->Dev->Projection;
    Matrix_00490970 view, projection;
    RollSource_00490970 roll;

    const ViewRecord_00490970* record = &self->Views->Records[index];
    const int32_t targetIndex = record->TargetIndex;
    gp4::thiscall_<0x00492c10, void>(self, record->Position, record->Rotation, &projection, &view);
    ApplyView(self->Dev, view, roll);
    ApplyProjection(self->Dev, projection);

    gp4::thiscall_<0x0044d290, int>(self->Dev, 0x89, 0);                // DeviceQueueRenderState
    if (DAT_00a4dbe4 != 0)
        gp4::thiscall_<0x00490fe0, void>(self, index, 0);

    const int32_t textureId = self->TextureIds[self->Views->Records[index].TextureSlot];
    const int32_t texture = gp4::thiscall_<0x0045e770, int32_t>(self->Textures, textureId);
    gp4::thiscall_<0x0048a5b0, void>(self->Targets[targetIndex], texture);

    ApplyView(self->Dev, savedView, roll);
    ApplyProjection(self->Dev, savedProjection);
}
GP4_IMPL(0x00490970, FUN_00490970,
    "thiscall(ptr[0x99e0]:{"
    "0x0c:ptr[0x24a0]:{0x08:ptr[0x10]:com=IDirect3DDevice8,0x34*0xf/4:i32{=0,1,2},0x434*0xf/1:u8,0x574*0xf/1:u8{0xff,0xff,0,1,2},0xe74:u8,0x2058*32/4:f32,0x20d8:u8{=0,1},0x20e0*0x1a/4:f32},"
    "0x14:ptr[0x3d50]:{0x3c4c*2/0x78:i32{=0,1},0x3c58*3/4:f32,0x3c64*16/4:f32,0x3ca8*2/0x78:i32{=0,1,2,3},0x3cd0*3/4:f32,0x3cdc*16/4:f32},"
    "0x18:ptr[0x10]:{0x0c:ptr[0x80]:bytes},"
    "0x1560*4/4:i32{=0,1,2,3},"
    "0x15f4:ptr[4]:{0x00:ptr[0x240]:{0x00:ptr[0x40]:{0x10:u32{=0x005a8350,0x00457260}},0x1b0:u32{=2,3},"
    "0x1b4:ptr[0x100]:{0x08*3/0x34:ptr[0x20]:{0x00:ptr[0x50]:{0x00*2/0x14:u32,0x10*2/0x14:f32{=0.0,0.5,1.0,2.0}},0x14:ptr[0x100]:bytes,0x18:ptr[0x130]:bytes},0x0c*3/0x34:i32{=0,1}},"
    "0x1b8:ptr[0x100]:bytes,0x1ec:u32{=0}}},"
    "0x15f8:ptr[8]:{0x00*2/4:ptr[0xd8]:bytes},"
    "0x99bc:ptr[0x28]:{0x00:f32{=0.25,0.5,1.0,2.0,100.0},0x08:f32{=0.0,0.25,0.5,0.9,1.0,1.5},0x18:f32{=0.0,0.5,-0.7,3.0},0x20:f32{=0.0,0.6,-0.2,5.0}},"
    "0x2218:f32{=0.0,-0.5,0.8,-0.1},0x2220:f32{=0.0,-0.6,0.3,0.9}}, i32{=0,1}) -> void; "
    "gfields={0x00a4dbe4:u32{=0,1,2},0x00a4d734*4/4:i32{=0,1}}")
