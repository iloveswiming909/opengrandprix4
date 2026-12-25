#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Matrix_004f3780 { float m[16]; };
struct Device_004f3780 {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device;
    uint8_t Unknown0c[0x1f7c - 0xc];
    uint32_t Texture1f7c;
    uint8_t Unknown1f80[0x1f9c - 0x1f80];
    uint8_t Flags1f9c;
    uint8_t Unknown1f9d[0x1fa4 - 0x1f9d];
    uint8_t Flag1fa4;
    uint8_t Unknown1fa5[3];
    void* Ptr1fa8;
    uint8_t Flags1fac;
    uint8_t Unknown1fad[3];
    IDirect3DVertexBuffer8* Stream1fb0;
    uint8_t Unknown1fb4[0x1fc0 - 0x1fb4];
    uint32_t Stride1fc0;
    uint8_t Unknown1fc4[0x1fd0 - 0x1fc4];
    IDirect3DIndexBuffer8* Indices1fd0;
    uint32_t Base1fd4;
};
struct Group_004f3780 {
    uint8_t Unknown00[4];
    int32_t Count04;
    uint8_t Unknown08[0x64 - 8];
    IDirect3DVertexBuffer8* Vertices64;
    IDirect3DIndexBuffer8* Indices68;
    uint8_t Unknown6c[0x74 - 0x6c];
};
struct Node_004f3780 {
    uint8_t Unknown00[0x90];
    uint8_t* Poses90;
    uint8_t Unknown94[0xa0 - 0x94];
};
struct Unknown_004f3780 {
    uint8_t Unknown00[0x14];
    int32_t* Counts14;
    uint8_t Unknown18[0x30 - 0x18];
    int32_t Count30;
    uint8_t Unknown34[0xe8 - 0x34];
    Device_004f3780* DeviceE8;
    uint8_t Unknownec[0x182 - 0xec];
    uint8_t Flag182;
    uint8_t Unknown183;
    uint8_t Flag184;
    uint8_t Unknown185[3];
    Group_004f3780* Groups188;
    uint8_t Unknown18c[0x19c - 0x18c];
    uint8_t Block19c[0x1e8 - 0x19c];
    uint32_t* Texture1e8;
    Matrix_004f3780* Bones1ec;
    uint8_t Unknown1f0[0x1fc - 0x1f0];
    uint8_t* Visible1fc;
    uint8_t* Enabled200;
    uint8_t* Detail204;
    uint8_t Unknown208[4];
    uint8_t* NodeVisible20c;
    Matrix_004f3780* NodeMatrices210;
    uint8_t* NodeEnabled214;
    Node_004f3780* Nodes218;
};
#pragma pack(pop)

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_00aa0820 GP4_GLOBAL(uint8_t*, 0x00aa0820)
#define DAT_00aa1ae8 GP4_GLOBAL(uint8_t*, 0x00aa1ae8)

// (a*s + b*s) + c
static __forceinline gp4::x87::Ext Blend_004f3780(float a, float b, float c) {
    using namespace gp4::x87;
    return ext_f32(a) * ext_f32(DAT_005f0420) + ext_f32(b) * ext_f32(DAT_005f0420) + ext_f32(c);
}

// FUNCTION: GP4 0x004f3780
int __fastcall FUN_004f3780(Unknown_004f3780* self) {
    using namespace gp4::x87;
    if (self->Flag182 != 0) {
        if (self->Flag184 != 0) {
            return gp4::thiscall_<0x004f8590, int>(self);
        }
        return gp4::thiscall_<0x004f7450, int>(self);
    }
    self->DeviceE8->Device->SetVertexShader(0x112);
    Device_004f3780* dev = self->DeviceE8;
    if ((int8_t)dev->Flags1fac < 0 || dev->Ptr1fa8 != self->Block19c) {
        dev->Ptr1fa8 = self->Block19c;
        dev->Flags1fac = 1;
    }
    int node = 0;
    for (int i = 0; i < self->Count30; i++) {
        if (self->Visible1fc[i] == 0 || self->Enabled200[i] == 0) {
            node += self->Counts14[i];
            continue;
        }
        int detail = self->Detail204[i] == 0;
        dev = self->DeviceE8;
        IDirect3DVertexBuffer8* vb = self->Groups188[detail].Vertices64;
        if (vb != dev->Stream1fb0 || dev->Stride1fc0 != 0x20) {
            dev->Stream1fb0 = vb;
            dev->Stride1fc0 = 0x20;
            dev->Device->SetStreamSource(0, vb, 0x20);
        }
        IDirect3DIndexBuffer8* ib = self->Groups188[detail].Indices68;
        dev = self->DeviceE8;
        if (dev->Indices1fd0 != ib || dev->Base1fd4 != 0) {
            dev->Indices1fd0 = ib;
            dev->Base1fd4 = 0;
            dev->Device->SetIndices(ib, 0);
        }
        uint32_t texture = *self->Texture1e8;
        dev = self->DeviceE8;
        if ((dev->Flags1f9c & 0x80) != 0 || dev->Texture1f7c != texture) {
            dev->Texture1f7c = texture;
            dev->Flags1f9c = 1;
            dev->Flag1fa4 = 1;
        }
        for (int j = 0; j < self->Counts14[i]; j++, node++) {
            if (self->NodeVisible20c[node] == 0 || self->NodeEnabled214[node] == 0) {
                continue;
            }
            for (int k = 0; k < self->Groups188[detail].Count04; k++) {
                uint8_t* pose = self->Nodes218[node].Poses90 + k * 0x1c;
                float m[16];
                float t[3];
                t[0] = *(float*)(pose + 0x10);
                t[1] = *(float*)(pose + 0x14);
                t[2] = *(float*)(pose + 0x18);
                gp4::stdcall_<0x0055d0b3, int>(m, pose);
                float* out = self->Bones1ec[k].m;
                out[0] = narrow_f32(Blend_004f3780(m[2], m[1], m[0]));
                out[4] = narrow_f32(Blend_004f3780(m[6], m[5], m[4]));
                out[8] = narrow_f32(Blend_004f3780(m[10], m[9], m[8]));
                out[12] = narrow_f32(Blend_004f3780(m[14], m[13], m[12]) + ext_f32(t[0]));
                out[1] = narrow_f32(Blend_004f3780(m[2], m[0], m[1]));
                out[5] = narrow_f32(Blend_004f3780(m[6], m[4], m[5]));
                out[9] = narrow_f32(Blend_004f3780(m[10], m[8], m[9]));
                out[13] = narrow_f32(Blend_004f3780(m[14], m[12], m[13]) + ext_f32(t[1]));
                out[2] = narrow_f32(Blend_004f3780(m[1], m[0], m[2]));
                out[6] = narrow_f32(Blend_004f3780(m[5], m[4], m[6]));
                out[10] = narrow_f32(Blend_004f3780(m[9], m[8], m[10]));
                *(uint32_t*)&out[11] = 0;
                *(uint32_t*)&out[7] = 0;
                *(uint32_t*)&out[3] = 0;
                *(uint32_t*)&out[15] = 0x3f800000;
                out[14] = narrow_f32(Blend_004f3780(m[13], m[12], m[14]) + ext_f32(t[2]));
            }
            Matrix_004f3780 world;
            gp4::thiscall_<0x004f3c60, int>(self, &world, &self->NodeMatrices210[node],
                                            DAT_00aa1ae8 + i * 0x40);
            float* offset = (float*)(DAT_00aa0820 + i * 0xc);
            world.m[12] = narrow_f32(ext_f32(world.m[12]) + ext_f32(offset[0]));
            world.m[14] = narrow_f32(ext_f32(world.m[14]) + ext_f32(offset[2]));
            gp4::thiscall_<0x004f73b0, int>(self, world, detail, node);
        }
    }
    return 0;
}
GP4_IMPL(0x004f3780, FUN_004f3780, "thiscall(ptr[0x660]:{0x650:ptr[0x100]:{0x1c*6/0x20:ptr[0x10]:{4:ptr[0x20]:{8:u32{=0}}}, 0xd*6/0x20:u8{=1}}, 0x14:ptr[0x10]:i32[0..2], 0x30:i32[0..3], 0xe8:ptr[0x2100]:{8:ptr[16]:com=IDirect3DDevice8, 0x1f7c:u32{=1,2}, 0x1f9c:u8{0,0x80}, 0x1fac:u8{0,1,0x80}, 0x1fb0:u32{=0}, 0x1fc0:u32{=0x20,0}, 0x1fd0:u32{=0}, 0x1fd4:u32{=0,1}}, 0x182:u8{=0}, 0x184:u8{=0,1}, 0x188:ptr[0xf0]:{4:i32[0..2], 0xc:ptr[0x10]:u32{=0}, 0x64:ptr[16]:com=IDirect3DVertexBuffer8, 0x68:nptr[16]:com=IDirect3DIndexBuffer8, 0x78:i32[0..2], 0x80:ptr[0x10]:u32{=0}, 0xd8:ptr[16]:com=IDirect3DVertexBuffer8, 0xdc:nptr[16]:com=IDirect3DIndexBuffer8}, 0x1e8:ptr[8]:u32{=1,2}, 0x1ec:ptr[0x100]:bytes, 0x1fc:ptr[8]:u8{0,1,1}, 0x200:ptr[8]:u8{0,1,1}, 0x204:ptr[8]:u8{0,1}, 0x20c:ptr[0x10]:u8{0,1,1}, 0x210:ptr[0x200]:f32, 0x214:ptr[0x10]:u8{0,1,1}, 0x218:ptr[0x400]:{0x90:ptr[0x40]:f32, 0x130:ptr[0x40]:f32, 0x1d0:ptr[0x40]:f32, 0x270:ptr[0x40]:f32, 0x310:ptr[0x40]:f32, 0x3b0:ptr[0x40]:f32}}) -> i32; gfields={0x00aa0820:ptr[0x40]:f32, 0x00aa1ae8:ptr[0xc0]:f32}")
