#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

typedef void (__stdcall *OutputDebugStringA_4f6470)(const char*);

#pragma pack(push, 1)
struct Matrix_4f6470 { float m[16]; };
struct Vertex_4f6470 { uint32_t pos[3]; uint32_t rest[5]; };
struct SkinMesh_4f6470 {
    int vertexCount;                 // 0x00
    int groupCount;                  // 0x04
    int primitiveCount;              // 0x08
    int* blendCount;                 // 0x0c
    float** blendPos;                // 0x10
    uint8_t Unknown14[8];
    int** blendIndex;                // 0x1c
    float** blendWeight;             // 0x20
    Vertex_4f6470* source;           // 0x24
    uint8_t Unknown28[0x3c];
    IDirect3DVertexBuffer8* vertices;// 0x64
    void* indices;                   // 0x68
    uint8_t Unknown6c[8];
};
struct Entry_4f6470 {
    uint8_t Unknown00[8];
    int32_t key;
    uint8_t Unknown0c[0x44];
};
struct EntrySet_4f6470 {
    int32_t Unknown00;
    Entry_4f6470* entries;
};
struct Slot_4f6470 {
    uint8_t Unknown00[0xd];
    uint8_t flag0d;
    uint8_t Unknown0e[0xe];
    EntrySet_4f6470* set;            // 0x1c
};
struct Crew_4f6470 {
    uint8_t Unknown00[0x24];
    int32_t mode;
    uint8_t Unknown28[0x10];
    int32_t key;                     // 0x38
    uint8_t Unknown3c[0x64];
};
struct Cache_4f6470 {
    uint8_t Unknown00[8];
    IDirect3DDevice8* device;        // 0x08
    uint8_t Unknown0c[0x1f70];
    uint32_t texture;                // 0x1f7c
    uint8_t Unknown1f80[0x1c];
    int8_t textureDirty;             // 0x1f9c
    uint8_t Unknown1f9d[7];
    uint8_t dirty1fa4;               // 0x1fa4
    uint8_t Unknown1fa5[0xb];
    IDirect3DVertexBuffer8* stream;  // 0x1fb0
    uint8_t Unknown1fb4[0xc];
    uint32_t stride;                 // 0x1fc0
    uint8_t Unknown1fc4[0xc];
    void* indices;                   // 0x1fd0
    uint32_t baseVertex;             // 0x1fd4
    uint8_t Unknown1fd8[0x40];
    Matrix_4f6470 world;             // 0x2018
};
struct Self_4f6470 {
    uint8_t Unknown000[0xe8];
    Cache_4f6470* cache;             // 0xe8
    uint8_t Unknown0ec[0x9c];
    SkinMesh_4f6470* meshes;         // 0x188
    uint8_t Unknown18c[0xc];
    void* animator;                  // 0x198
    uint8_t Unknown19c[0x4c];
    uint32_t* textures;              // 0x1e8
    float* boneMatrices;             // 0x1ec
    uint8_t Unknown1f0[0x24];
    uint8_t* crewValues;             // 0x214
    Crew_4f6470* crews;              // 0x218
    uint8_t Unknown21c[0x434];
    Slot_4f6470* slots;              // 0x650
};
#pragma pack(pop)

// Skins one mesh with blend weights into its vertex buffer, draws it with the given world
// matrix, then advances the crew member's animation.
// FUNCTION: GP4 0x004f6470
int __fastcall FUN_004f6470(Self_4f6470* self, void* /*edx*/, Matrix_4f6470 world,
                            int meshIndex, int crewIndex)
{
    using namespace gp4::x87;
    SkinMesh_4f6470* mesh = &self->meshes[meshIndex];
    Vertex_4f6470* out;
    int i, g, v;

    if (mesh->vertices->Lock(0, mesh->vertexCount * 32, (uint8_t**)&out, 0) != 0)
        return 0x80004005;

    for (i = 0; i < mesh->vertexCount; i++) {
        out[i].pos[0] = 0;
        out[i].pos[1] = 0;
        out[i].pos[2] = 0;
        out[i].rest[0] = mesh->source[i].rest[0];
        out[i].rest[1] = mesh->source[i].rest[1];
        out[i].rest[2] = mesh->source[i].rest[2];
        out[i].rest[3] = mesh->source[i].rest[3];
        out[i].rest[4] = mesh->source[i].rest[4];
    }

    for (g = 0; g < mesh->groupCount; g++) {
        for (v = 0; v < mesh->blendCount[g]; v++) {
            const float* m = self->boneMatrices + g * 16;
            const float* p = mesh->blendPos[g] + v * 3;
            Ext x = ((ext_f32(m[8]) * ext_f32(p[2]) + ext_f32(m[4]) * ext_f32(p[1]))
                     + ext_f32(p[0]) * ext_f32(m[0])) + ext_f32(m[12]);
            Ext y = ((ext_f32(m[1]) * ext_f32(p[0]) + ext_f32(m[9]) * ext_f32(p[2]))
                     + ext_f32(m[5]) * ext_f32(p[1])) + ext_f32(m[13]);
            float z = narrow_f32(((ext_f32(m[2]) * ext_f32(p[0]) + ext_f32(m[10]) * ext_f32(p[2]))
                     + ext_f32(m[6]) * ext_f32(p[1])) + ext_f32(m[14]));
            const float* w = mesh->blendWeight[g] + v;
            float wx = narrow_f32(x * ext_f32(*w));
            Ext wy = y * ext_f32(*w);
            Ext wz = ext_f32(z) * ext_f32(*w);
            float* d = (float*)&out[mesh->blendIndex[g][v]];
            d[0] = narrow_f32(ext_f32(wx) + ext_f32(d[0]));
            d = (float*)&out[mesh->blendIndex[g][v]];
            d[1] = narrow_f32(wy + ext_f32(d[1]));
            d = (float*)&out[mesh->blendIndex[g][v]];
            d[2] = narrow_f32(wz + ext_f32(d[2]));
        }
    }
    mesh->vertices->Unlock();

    self->cache->world = world;
    self->cache->device->SetTransform(0x100,(const D3DMATRIX*)&world);

    Cache_4f6470* cache = self->cache;
    IDirect3DVertexBuffer8* vb = mesh->vertices;
    if (vb != cache->stream || cache->stride != 0x20) {
        cache->stream = vb;
        cache->stride = 0x20;
        cache->device->SetStreamSource(0, vb, 0x20);
    }
    cache = self->cache;
    void* ib = mesh->indices;
    if (cache->indices != ib || cache->baseVertex != 0) {
        cache->indices = ib;
        cache->baseVertex = 0;
        cache->device->SetIndices((IDirect3DIndexBuffer8*)ib, 0);
    }
    uint32_t texture = self->textures[meshIndex];
    cache = self->cache;
    if (cache->textureDirty < 0 || cache->texture != texture) {
        cache->texture = texture;
        cache->textureDirty = 1;
        cache->dirty1fa4 = 1;
    }

    cache = self->cache;
    int primitives = mesh->primitiveCount;
    int vertexCount = mesh->vertexCount;
    gp4::thiscall_<0x0044d440, int>(cache);
    if (cache->device->DrawIndexedPrimitive(4,0, vertexCount, 0, primitives) != 0)
        return 0x80004005;

    int entry = 0;
    Entry_4f6470* entries = self->slots[crewIndex].set->entries;
    int key = self->crews[crewIndex].key;
    if (entries[0].key < key) {
        Entry_4f6470* e = entries;
        do {
            e++;
            entry++;
        } while (e->key < key);
    }
    GP4_IAT(OutputDebugStringA_4f6470, 0x005f0290)(GP4_ARRAY(const char, 0x00666608));
    if (self->slots[crewIndex].flag0d == 0 && self->crews[crewIndex].mode == 2)
        gp4::thiscall_<0x004eb8a0, void>(self->animator, entries[entry], crewIndex, 0, 1,
                                         self->crewValues[crewIndex]);
    return 0;
}
GP4_IMPL(0x004f6470, FUN_004f6470, "thiscall(ptr[0x660]:{0xe8:ptr[0x2060]:{*bytes, 8:ptr[16]:com=IDirect3DDevice8, 0x34*256/4:u32{=0,1}, 0x674*256/8:u32{=0,1}, 0xe78*256/4:u32{=0,1}, 0x1778*256/8:u32{=0,1}, 0x1fa8:ptr[0x50]:bytes, 0x434*256/1:i8[-1..1], 0x1278*256/1:i8[-1..1], 0x1f9c*8/1:u8[0..3], 0x1fa4:u8[0..1], 0x1fac:u8[0..1], 0xe74:u8[0..6], 0x1f78:u8[0..6], 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x1f7c:u32{=0,0x1234}, 0x1f9c:u8{=0,1,0x80}, 0x1fc0:u32{=0,0x20}, 0x1fd0:u32{=0,0x1000}, 0x1fd4:u32{=0,1}}, 0x188:ptr[0x74]:{0:i32[0..2], 4:i32[0..2], 8:i32[0..3], 0xc:ptr[0x10]:i32[0..2], 0x10:ptr[0x10]:{0*2/4:ptr[0x20]:f32{=0.0,1.0,-1.0,0.1,3.3,0.7}}, 0x1c:ptr[0x10]:{0*2/4:ptr[0x10]:i32{=0,1}}, 0x20:ptr[0x10]:{0*2/4:ptr[0x10]:f32{=0.3,1.0,0.7,0.1}}, 0x24:ptr[0x48]:bytes, 0x64:ptr[16]:com=IDirect3DVertexBuffer8, 0x68:u32{=0,0x1000}}, 0x198:ptr[0x89fc]:{0xc:u32{=0}, 0x18:ptr[0x40]:{0*16/4:u32{=0xffffffff}}, 0x44:ptr[0x280]:bytes}, 0x1e8:ptr[8]:u32{=0,0x1234}, 0x1ec:ptr[0x80]:f32{=0.0,1.0,-1.0,0.1,3.3,0.7}, 0x214:ptr[8]:bytes, 0x218:ptr[0x280]:{0x24*4/0xa0:u32{=1,2}, 0x38*4/0xa0:i32[0..10]}, 0x650:ptr[0x80]:{0xd*4/0x20:u8{=0,1}, 0x1c*4/0x20:ptr[8]:{4:ptr[0x140]:{8*3/0x50:i32[0..10], 0xf8:i32{=100}, 0x1c*4/0x50:ptr[8]:{0:u32{=0,1}}}}}}, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, i32{=0}, i32[0..3]) -> i32; gfields={0x00a539bc:ptr[0x40]:{0x18:ptr[0x10]:u32{=0,1}}, 0x00aa1b54:u8{=0}}")
