#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

typedef void (__stdcall* OutputDebugStringA_4f6090)(const char*);

#pragma pack(push, 1)
struct Matrix_4f6090 { uint32_t m[16]; };
struct Node_4f6090 { int32_t a[20]; };
struct Vertex_4f6090 { float x, y, z; uint32_t rest[5]; };
struct Mesh_4f6090 {
    int32_t VertexCount00;
    int32_t GroupCount04;
    int32_t PrimitiveCount08;
    uint8_t Unknown0c[0x18];
    Vertex_4f6090* Source24;
    uint8_t Unknown28[0x18];
    int32_t RigidCount40;
    int32_t* RigidBones44;
    float* RigidPositions48;
    uint8_t Unknown4c[4];
    float** Positions50;
    uint8_t Unknown54[4];
    float** Weights58;
    int32_t** Targets5c;
    int32_t* Counts60;
    IDirect3DVertexBuffer8* Buffer64;
    uint8_t Unknown68[0xc];
};
struct Renderer_4f6090 {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device08;
    uint8_t Unknown0c[0x200c];
    Matrix_4f6090 World2018;
};
struct Lod_4f6090 {
    uint8_t Unknown00[4];
    uint8_t* Nodes04;
};
struct Entry_4f6090 {
    uint8_t Unknown00[0xd];
    uint8_t Flag0d;
    uint8_t Unknown0e[0xe];
    Lod_4f6090* Lod1c;
};
struct Car_4f6090 {
    uint8_t Unknown00[0x24];
    int32_t State24;
    uint8_t Unknown28[0x10];
    int32_t Key38;
    uint8_t Unknown3c[0x64];
};
struct Self_4f6090 {
    uint8_t Unknown00[0xe8];
    Renderer_4f6090* RendererE8;
    uint8_t Unknownec[0x9c];
    Mesh_4f6090* Meshes188;
    uint8_t Unknown18c[0xc];
    void* Crew198;
    uint8_t Unknown19c[0x50];
    float* Bones1ec;
    uint8_t Unknown1f0[0x24];
    uint8_t* Flags214;
    Car_4f6090* Cars218;
    uint8_t Unknown21c[0x434];
    Entry_4f6090* Entries650;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004f6090
int __fastcall FUN_004f6090(Self_4f6090* self, void* /*edx*/, Matrix_4f6090 world, int part, int car)
{
    namespace x = gp4::x87;
    Mesh_4f6090* mesh = &self->Meshes188[part];
    uint8_t* locked;
    if (mesh->Buffer64->Lock(0, mesh->VertexCount00 << 5, &locked, 0) != 0)
        return (int)0x80004005;

    int i;
    for (i = 0; i < mesh->RigidCount40; i++) {
        const float* m = self->Bones1ec + mesh->RigidBones44[i] * 16;
        const float* v = mesh->RigidPositions48 + i * 3;
        Vertex_4f6090* out = (Vertex_4f6090*)locked + i;
        out->x = m[8] * v[2] + m[4] * v[1] + v[0] * m[0] + m[12];
        out->y = m[9] * v[2] + m[5] * v[1] + m[1] * v[0] + m[13];
        out->z = m[10] * v[2] + m[6] * v[1] + m[2] * v[0] + m[14];
        ((Vertex_4f6090*)locked)[i].rest[0] = mesh->Source24[i].rest[0];
        ((Vertex_4f6090*)locked)[i].rest[1] = mesh->Source24[i].rest[1];
        ((Vertex_4f6090*)locked)[i].rest[2] = mesh->Source24[i].rest[2];
        ((Vertex_4f6090*)locked)[i].rest[3] = mesh->Source24[i].rest[3];
        ((Vertex_4f6090*)locked)[i].rest[4] = mesh->Source24[i].rest[4];
    }

    for (i = mesh->RigidCount40; i < mesh->VertexCount00; i++) {
        *(uint32_t*)&((Vertex_4f6090*)locked)[i].x = 0;
        *(uint32_t*)&((Vertex_4f6090*)locked)[i].y = 0;
        *(uint32_t*)&((Vertex_4f6090*)locked)[i].z = 0;
        ((Vertex_4f6090*)locked)[i].rest[0] = mesh->Source24[i].rest[0];
        ((Vertex_4f6090*)locked)[i].rest[1] = mesh->Source24[i].rest[1];
        ((Vertex_4f6090*)locked)[i].rest[2] = mesh->Source24[i].rest[2];
        ((Vertex_4f6090*)locked)[i].rest[3] = mesh->Source24[i].rest[3];
        ((Vertex_4f6090*)locked)[i].rest[4] = mesh->Source24[i].rest[4];
    }

    for (int g = 0; g < mesh->GroupCount04; g++) {
        for (int n = 0; n < mesh->Counts60[g]; n++) {
            const float* m = self->Bones1ec + g * 16;
            const float* v = mesh->Positions50[g] + n * 3;
            x::Ext px = x::ext_f32(m[8]) * x::ext_f32(v[2]) + x::ext_f32(m[4]) * x::ext_f32(v[1])
                      + x::ext_f32(v[0]) * x::ext_f32(m[0]) + x::ext_f32(m[12]);
            x::Ext py = x::ext_f32(m[9]) * x::ext_f32(v[2]) + x::ext_f32(m[5]) * x::ext_f32(v[1])
                      + x::ext_f32(m[1]) * x::ext_f32(v[0]) + x::ext_f32(m[13]);
            x::Ext pz = x::ext_f32(m[10]) * x::ext_f32(v[2]) + x::ext_f32(m[6]) * x::ext_f32(v[1])
                      + x::ext_f32(m[2]) * x::ext_f32(v[0]) + x::ext_f32(m[14]);
            const float* w = mesh->Weights58[g] + n;
            float z = x::narrow_f32(pz);
            float wx = x::narrow_f32(px * x::ext_f32(*w));
            x::Ext wy = py * x::ext_f32(*w);
            x::Ext wz = x::ext_f32(z) * x::ext_f32(*w);
            float* ox = &((Vertex_4f6090*)locked)[mesh->Targets5c[g][n]].x;
            *ox = x::narrow_f32(x::ext_f32(wx) + x::ext_f32(*ox));
            float* oy = &((Vertex_4f6090*)locked)[mesh->Targets5c[g][n]].y;
            *oy = x::narrow_f32(wy + x::ext_f32(*oy));
            float* oz = &((Vertex_4f6090*)locked)[mesh->Targets5c[g][n]].z;
            *oz = x::narrow_f32(wz + x::ext_f32(*oz));
        }
    }

    mesh->Buffer64->Unlock();

    self->RendererE8->World2018 = world;
    self->RendererE8->Device08->SetTransform(0x100, (const D3DMATRIX*)&world);

    Renderer_4f6090* renderer = self->RendererE8;
    int primitives = mesh->PrimitiveCount08;
    int vertices = mesh->VertexCount00;
    gp4::thiscall_<0x0044d440, int>(renderer);
    if (renderer->Device08->DrawIndexedPrimitive(4, 0, vertices, 0, primitives) != 0)
        return (int)0x80004005;

    uint8_t* nodes = self->Entries650[car].Lod1c->Nodes04;
    int lod = 0;
    int key = self->Cars218[car].Key38;
    if (*(int32_t*)(nodes + 8) < key) {
        int32_t* p = (int32_t*)(nodes + 8);
        do {
            p += 0x14;
            lod++;
        } while (*p < key);
    }

    GP4_IAT(OutputDebugStringA_4f6090, 0x005f0290)(GP4_ARRAY(const char, 0x00666608));

    Entry_4f6090* entries = self->Entries650;
    if (entries[car].Flag0d == 0 && self->Cars218[car].State24 == 2) {
        int value = (int)(((uint32_t)entries & 0xffffff00) | self->Flags214[car]);
        gp4::thiscall_<0x004eb8a0, int>(self->Crew198, *(Node_4f6090*)(nodes + lod * 0x50),
                                        car, 0, 1, value);
    }
    return 0;
}
GP4_IMPL(0x004f6090, FUN_004f6090,
    "thiscall(ptr[0x660]:{"
    "0xe8:ptr[0x2060]:{8:ptr[16]:com=IDirect3DDevice8},"
    "0x188:ptr[0xf0]:{0*2/0x74:u32[0..2],4*2/0x74:u32[0..2],8*2/0x74:u32[0..4],"
    "0x24*2/0x74:ptr[0x80]:bytes,0x40*2/0x74:u32[0..2],0x44*2/0x74:ptr[0x10]:u32[0..3],"
    "0x48*2/0x74:ptr[0x30]:f32{=0.0,1.0,-1.0,0.3,3.7},"
    "0x50*2/0x74:ptr[0x10]:{0*4/4:ptr[0x30]:f32{=0.0,1.0,-1.0,0.3,3.7}},"
    "0x58*2/0x74:ptr[0x10]:{0*4/4:ptr[0x10]:f32{=0.0,1.0,0.3,0.7}},"
    "0x5c*2/0x74:ptr[0x10]:{0*4/4:ptr[0x10]:u32[0..1]},"
    "0x60*2/0x74:ptr[0x10]:u32[0..3],0x64*2/0x74:ptr[16]:com=IDirect3DVertexBuffer8},"
    "0x198:ptr[0x60]:{0x18:ptr[0x20]:{0*4/4:u32{=0xffffffff}},0x44:ptr[0x200]:bytes},"
    "0x1ec:ptr[0x100]:f32{=0.0,1.0,-1.0,0.3,0.7},"
    "0x214:ptr[0x10]:bytes,"
    "0x218:ptr[0x140]:{0x24*2/0xa0:u32{=0,2},0x38*2/0xa0:u32[0..3]},"
    "0x650:ptr[0x40]:{0xd*2/0x20:u8{=0,0,1},0x1c*2/0x20:ptr[0x10]:{4:ptr[0xf0]:{"
    "8:u32[0..2],0x58:u32[1..3],0xa8:u32{=100},0x1c*3/0x50:ptr[0x10]:{0:u32{=0,1}}}}}"
    "}, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32{=0,1}, i32{=0,1}) -> i32"
    "; gfields={0x00a539bc:ptr[0x40]:{0x18:ptr[0x10]:u32{=0,1}}, 0x00aa1b54:u8{=0}}")
