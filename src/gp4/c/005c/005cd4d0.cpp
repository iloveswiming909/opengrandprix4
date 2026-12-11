#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005cd4d0 {
    IDirect3DVertexBuffer8* Vertices00;
    IDirect3DBaseTexture8* Texture04;
    uint8_t Unknown08[0xc];
    int32_t Enabled14;
    uint8_t Unknown18[8];
    float Width20;
    float Height24;
    int32_t Count28;
    uint8_t Flag2c;
    uint8_t Unknown2d[3];
    int32_t Hidden30;
    int32_t PosX34;
    int32_t PosY38;
    uint8_t Unknown3c[0xc4];
};
#pragma pack(pop)

typedef void(__stdcall* OutputDebugStringA_fn)(const char*);

// FUNCTION: GP4 0x005cd4d0
int32_t __fastcall FUN_005cd4d0(Unknown_005cd4d0* self, void* /*edx*/) {
    if (self->Hidden30 != 0) {
        return self->Hidden30;
    }
    float m[16];
    gp4::stdcall_<0x0055cd4b, void>(m, self->PosX34, self->PosY38, 0);
    gp4::stdcall_<0x0055c3ee, void>(m, m, 0x00b2e7c8);
    GP4_D3D_DEVICE->SetTransform(0x100, (const D3DMATRIX*)m);
    int32_t mode;
    float lim = GP4_GLOBAL(float, 0x005fa0d0);
    if (self->Enabled14 == 0) {
        mode = 2;
    } else if (self->Flag2c == 0) {
        mode = (lim < self->Width20 || lim < self->Height24) ? 1 : 5;
    } else {
        mode = (lim < self->Width20 || lim < self->Height24) ? 4 : 6;
    }
    gp4::thiscall_<0x005b8490, int32_t>((void*)0x00b2dd20, mode);
    gp4::thiscall_<0x005b8290, void>((void*)0x00b2dd20, 1);
    if (self->Enabled14 != 0) {
        GP4_D3D_DEVICE->SetTexture(0, self->Texture04);
    }
    if (self->Vertices00 == 0) {
        GP4_IAT(OutputDebugStringA_fn, 0x5f0290)(GP4_ARRAY(const char, 0x009eda68));
    } else {
        GP4_D3D_DEVICE->SetStreamSource(0, self->Vertices00, 0x18);
        GP4_D3D_DEVICE->SetVertexShader(0x142);
        if (self->Count28 == 0) {
            GP4_D3D_DEVICE->DrawPrimitive(5, 0, 2);
        } else {
            GP4_D3D_DEVICE->DrawPrimitive(5, 0, 6);
            GP4_D3D_DEVICE->DrawPrimitive(5, 8, 6);
            GP4_D3D_DEVICE->DrawPrimitive(5, 0x10, 6);
        }
    }
    return (int32_t)GP4_D3D_DEVICE->SetTexture(0, 0);
}
GP4_IMPL(0x005cd4d0, FUN_005cd4d0, "thiscall(ptr[0x100]:{0:nptr[16]:com=IDirect3DVertexBuffer8, 0x14:i32{=0,1}, 0x20:f32{=0.5,2.0}, 0x24:f32{=0.5,2.0}, 0x28:i32{=0,1}, 0x2c:u8{=0,1}, 0x30:i32{=0,0,1}, 0x34:f32[-10..10], 0x38:f32[-10..10]}) -> i32; globals=layout=d3ddev_00b2e808; comfail=off")
