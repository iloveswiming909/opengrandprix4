#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>
#include <string.h>

#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)      // 0.5
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)      // 1.0
#define DAT_005f04d8 GP4_GLOBAL(float, 0x005f04d8)
#define DAT_005f06b0 GP4_GLOBAL(float, 0x005f06b0)
#define DAT_005f0880 GP4_GLOBAL(float, 0x005f0880)
#define DAT_005f09e4 GP4_GLOBAL(float, 0x005f09e4)
#define DAT_00a4d734 GP4_ARRAY(int32_t, 0x00a4d734)     // hit stack, entry 1 is the first
#define DAT_00a4dbe4 GP4_GLOBAL(uint32_t, 0x00a4dbe4)   // number of entries on the hit stack

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::narrow_f32;

#pragma pack(push, 1)
struct RollSource_00490fe0 {        // 0x68 bytes, copied whole from the device object
    float Values[0x1a];
};

struct DevObj_00490fe0 {
    uint8_t  Pad00[0x08];
    IDirect3DDevice8* Device;       // +0x08
    uint8_t  Pad0c[0x204c];
    float    View[16];              // +0x2058
    uint8_t  Pad2098[0x40];
    uint8_t  HasRollSource;         // +0x20d8
    uint8_t  Pad20d9[7];
    RollSource_00490fe0 RollSource; // +0x20e0
    uint8_t  Pad2148[0x2d8];
    float    InverseView[16];       // +0x2420
    float    TexGen[16];            // +0x2460
};

struct Surface_00490fe0 {           // stride 0x14
    uint32_t Flags;                 // 0x40 = translucent
    float    Pad04[3];
    float    Alpha;                 // +0x10
};

struct Mesh_00490fe0 {
    Surface_00490fe0* Surfaces;     // +0x00
};

struct Item_00490fe0 {              // stride 0x34
    uint8_t  Pad00[8];
    Mesh_00490fe0* Mesh;            // +0x08
    int32_t  SurfaceIndex;          // +0x0c
    uint8_t  Pad10[0x24];
};

struct ItemTable_00490fe0 {
    void**   Vtbl;                  // +0x00 slot 4 draws one item
    uint8_t  Pad04[0x1ac];
    uint32_t Count;                 // +0x1b0
    Item_00490fe0* Items;           // +0x1b4
};

struct Camera_00490fe0 {
    float    Range;                 // +0x00
    float    Pad04;
    float    Height;                // +0x08
    float    Pad0c[3];
    float    DirX;                  // +0x18
    float    Pad1c;
    float    DirZ;                  // +0x20
};

struct Self_00490fe0 {
    uint8_t  Pad00[0x0c];
    DevObj_00490fe0* Dev;           // +0x0c
    uint8_t  Pad10[0x15e0];
    ItemTable_00490fe0* Items;      // +0x15f0
    ItemTable_00490fe0** ItemsSrc;  // +0x15f4
    uint8_t  Pad15f8[0xc20];
    float    LightX;                // +0x2218
    float    Pad221c;
    float    LightZ;                // +0x2220
    uint8_t  Pad2224[0x7798];
    Camera_00490fe0* Camera;        // +0x99bc
};
#pragma pack(pop)

// Ordered a < b or, as the original's parity test has it, exactly one of C0 and C2 set.
static bool IsLess(const Ext& a, const Ext& b) {
    const uint32_t sw = gp4::x87::fcom(a, b) & 0x500;
    return sw == 0x100 || sw == 0x400;
}

static Item_00490fe0* ItemAt(ItemTable_00490fe0* table, int32_t index) {
    return (static_cast<uint32_t>(index) < table->Count) ? table->Items + index : 0;
}

static Surface_00490fe0* SurfaceOf(Item_00490fe0* item) {
    return item->Mesh->Surfaces + item->SurfaceIndex;
}

static void SetSurfaceAlpha(Item_00490fe0* item, float alpha) {
    SurfaceOf(item)->Alpha = alpha;
    Surface_00490fe0* surface = SurfaceOf(item);
    if (IsLess(ext_f32(surface->Alpha), ext_f32(DAT_005f0428)))
        surface->Flags |= 0x40u;
    else
        surface->Flags &= ~0x40u;
}

static void Normalize2(float& x, float& z) {
    const Ext squared = ext_f32(z) * ext_f32(z) + ext_f32(x) * ext_f32(x);
    if ((gp4::x87::fcom(squared, ext_f32(DAT_005f0880)) & 0x100) == 0) {
        const Ext inverse = ext_f32(DAT_005f0428) / gp4::x87::fsqrt(squared);
        x = narrow_f32(ext_f32(x) * inverse);
        z = narrow_f32(inverse * ext_f32(z));
    }
}

// Makes `view` the device object's view matrix and rebuilds what depends on it: the inverse view and the
// texture matrix (inverse view without translation, rolled, scaled by 0.85, mapped from -1..1 to 0..1).
// `roll` belongs to the caller. Without a roll source the original reads it uninitialised (stack residue), so
// the spec pins HasRollSource to 1: the path with 0 is not tested.
static void ApplyView(DevObj_00490fe0* dev, const float* view, RollSource_00490fe0& roll) {
    float inverse[16], rotation[16], scale[16], texgen[16];
    memcpy(dev->View, view, sizeof dev->View);
    memcpy(inverse, view, sizeof inverse);
    gp4::stdcall_<0x0055c8fa, void*>(inverse, 0, inverse);              // D3DXMatrixInverse
    memcpy(dev->InverseView, inverse, sizeof inverse);
    inverse[12] = 0.0f;
    inverse[13] = 0.0f;
    inverse[14] = 0.0f;
    if (dev->HasRollSource)
        roll = dev->RollSource;
    const Ext angle = gp4::x87::fpatan(ext_f32(-roll.Values[16]), ext_f32(-roll.Values[18]));
    gp4::stdcall_<0x0055ce65, void*>(rotation, narrow_f32(angle));      // D3DXMatrixRotationZ
    gp4::stdcall_<0x0055c3ee, void*>(inverse, inverse, rotation);       // D3DXMatrixMultiply
    memset(texgen, 0, sizeof texgen);
    texgen[0] = 0.5f;
    texgen[9] = 0.5f;
    texgen[10] = 1.0f;
    texgen[12] = 0.5f;
    texgen[15] = 1.0f;
    gp4::stdcall_<0x0055ccbb, void*>(scale, 0.85f, 0.85f, 0.85f);       // D3DXMatrixScaling
    gp4::stdcall_<0x0055c3ee, void*>(texgen, inverse, texgen);
    gp4::stdcall_<0x0055c3ee, void*>(texgen, scale, texgen);
    memcpy(dev->TexGen, texgen, sizeof texgen);
    dev->Device->SetTransform(2, reinterpret_cast<const D3DMATRIX*>(view));
}

// Draws the items on the hit stack (0x00a4d734, emptied on the way) with depth test and depth writes off and
// shader 8, at an alpha that falls with the camera's height. With turnView set (the known caller passes 0)
// the view is first turned about the vertical axis by the angle between the camera direction and the
// half vector to the light, the alpha is 1, and the old view is put back afterwards.
// FUNCTION: GP4 0x00490fe0
void __fastcall FUN_00490fe0(Self_00490fe0* self, void* /*edx*/, int /*unused*/, uint8_t turnView)
{
    if (DAT_00a4dbe4 == 0)
        return;

    const Camera_00490fe0* camera = self->Camera;
    self->Items = *self->ItemsSrc;
    bool visible = true;
    float alpha = narrow_f32((ext_f32(DAT_005f0428) - ext_f32(camera->Height)) * ext_f32(camera->Range));
    if (IsLess(ext_f32(alpha), ext_f32(DAT_005f04d8))) {
        visible = false;
    } else {
        const Ext scaled = (ext_f32(alpha) - ext_f32(DAT_005f04d8)) * ext_f32(DAT_005f09e4);
        alpha = IsLess(ext_f32(DAT_005f0428), scaled) ? 1.0f : narrow_f32(scaled);
    }

    float savedView[16];
    RollSource_00490fe0 roll;
    if (turnView) {
        memcpy(savedView, self->Dev->View, sizeof savedView);
        float dirX = -camera->DirX;
        float dirZ = -camera->DirZ;
        alpha = 1.0f;
        float halfX = narrow_f32((ext_f32(dirX) + ext_f32(-self->LightX)) * ext_f32(DAT_005f0424));
        float halfZ = narrow_f32((ext_f32(dirZ) + ext_f32(-self->LightZ)) * ext_f32(DAT_005f0424));
        Normalize2(halfX, halfZ);
        Normalize2(dirX, dirZ);

        float inverse[16], look[16];
        float eye[3] = { 0.0f, 0.0f, 0.0f };
        float at[3]  = { 0.0f, 0.0f, 1.0f };
        float up[3]  = { 0.0f, 1.0f, 0.0f };
        gp4::stdcall_<0x0055c8fa, void*>(inverse, 0, savedView);        // D3DXMatrixInverse
        gp4::stdcall_<0x0055bdef, void*>(eye, eye, inverse);            // D3DXVec3TransformCoord
        gp4::stdcall_<0x0055bdef, void*>(at, at, inverse);
        gp4::stdcall_<0x0055bdef, void*>(up, up, inverse);
        up[0] = narrow_f32(ext_f32(up[0]) - ext_f32(eye[0]));
        up[1] = 0.0f;
        up[2] = narrow_f32(ext_f32(up[2]) - ext_f32(eye[2]));
        const Ext halfAngle = gp4::x87::fpatan(ext_f32(halfX), ext_f32(halfZ));
        const Ext dirAngle = gp4::x87::fpatan(ext_f32(dirX), ext_f32(dirZ));
        const Ext turn = (halfAngle - dirAngle) * ext_f32(DAT_005f06b0);
        const Ext heading = turn + gp4::x87::fpatan(ext_f32(up[0]), ext_f32(up[2]));
        up[0] = narrow_f32(gp4::x87::fsin(heading));
        up[2] = narrow_f32(gp4::x87::fcos(heading));
        gp4::stdcall_<0x0055d435, void*>(look, eye, at, up);            // D3DXMatrixLookAtLH
        ApplyView(self->Dev, look, roll);
    }

    if (visible) {
        gp4::thiscall_<0x0044d290, int>(self->Dev, 7, 0);               // DeviceQueueRenderState
        gp4::thiscall_<0x0044d290, int>(self->Dev, 0xe, 0);
        while (DAT_00a4dbe4 != 0) {
            const uint32_t top = DAT_00a4dbe4;
            const int32_t index = DAT_00a4d734[top];
            DAT_00a4dbe4 = top - 1;

            gp4::thiscall_<0x00457300, void>(self->Items, index);       // saves the item's shader and flag
            const float oldAlpha = SurfaceOf(ItemAt(self->Items, index))->Alpha;
            SetSurfaceAlpha(ItemAt(self->Items, index), alpha);
            const uint32_t shader = gp4::cdecl_<0x0045ee70, uint32_t>(8);   // GetShader
            gp4::thiscall_<0x00457260, void>(self->Items, shader, index, 0);    // ApplyShaderToObject
            SurfaceOf(ItemAt(self->Items, index))->Flags &= ~4u;

            typedef void (__fastcall* DrawItem_t)(void*, void*, int32_t, int, int);
            ItemTable_00490fe0* table = self->Items;
            reinterpret_cast<DrawItem_t>(table->Vtbl[4])(table, 0, index, 0, 0);

            gp4::thiscall_<0x00457410, void>(self->Items, index);       // ItemTable_CopyRecord
            SetSurfaceAlpha(ItemAt(self->Items, index), oldAlpha);
        }
    }

    if (turnView)
        ApplyView(self->Dev, savedView, roll);
}
GP4_IMPL(0x00490fe0, FUN_00490fe0,
    "thiscall(ptr[0x99e0]:{"
    "0x0c:ptr[0x24a0]:{0x08:ptr[0x10]:com=IDirect3DDevice8,0x34*0xf/4:i32{=0,1,2},0x434*0xf/1:u8,0x574*0xf/1:u8{0xff,0xff,0,1,2},0xe74:u8,0x2058*16/4:f32,0x20d8:u8{=1},0x20e0*0x1a/4:f32},"
    "0x15f4:ptr[4]:{0x00:ptr[0x240]:{0x00:ptr[0x40]:{0x10:u32{=0x005a8350,0x00457260}},0x1b0:u32{=2,3},"
    "0x1b4:ptr[0x100]:{0x08*3/0x34:ptr[0x20]:{0x00:ptr[0x50]:{0x00*2/0x14:u32,0x10*2/0x14:f32{=0.0,0.5,1.0,2.0}},0x14:ptr[0x100]:bytes,0x18:ptr[0x130]:bytes},0x0c*3/0x34:i32{=0,1}},"
    "0x1b8:ptr[0x100]:bytes,0x1ec:u32{=0}}},"
    "0x99bc:ptr[0x28]:{0x00:f32{=0.25,0.5,1.0,2.0,100.0},0x08:f32{=0.0,0.25,0.5,0.9,1.0,1.5},0x18:f32{=0.0,0.5,-0.7,3.0},0x20:f32{=0.0,0.6,-0.2,5.0}},"
    "0x2218:f32{=0.0,-0.5,0.8,-0.1},0x2220:f32{=0.0,-0.6,0.3,0.9}}, i32, u32{=0,1,0x100,0x101}) -> void; "
    "gfields={0x00a4dbe4:u32{=0,1,2},0x00a4d734*4/4:i32{=0,1}}")
