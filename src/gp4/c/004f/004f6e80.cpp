#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>
#include <gp4/types/Class_005f04b8.h>

#pragma pack(push, 1)
struct SkinMesh_004f6e80 {
    uint32_t vertexCount;              // 0x00
    int boneCount;                     // 0x04
    uint32_t primCount;                // 0x08
    uint8_t Unknown0c[0x2c];
    float* boneOffsets;                // 0x38, 16 floats each
    uint8_t Unknown3c[0x28];
    IDirect3DVertexBuffer8* vertices;  // 0x64
    IDirect3DIndexBuffer8* indices;    // 0x68
    uint8_t Unknown6c[8];
};

struct SkinModel_004f6e80 {
    uint8_t Unknown000[0xc4];
    uint32_t vertexShader;             // 0xc4
    uint8_t Unknown0c8[0x20];
    Class_005f04b8* renderer;          // 0xe8
    float world[4][4];                 // 0xec
    float viewProjection[4][4];        // 0x12c
    uint8_t Unknown16c[0x1c];
    SkinMesh_004f6e80* meshes;         // 0x188
    uint8_t Unknown18c[0x5c];
    IDirect3DBaseTexture8** texture;   // 0x1e8
    float* boneMatrices;               // 0x1ec, 16 floats each
};
#pragma pack(pop)

// Draws one skinned mesh: builds the model-to-clip matrix from the basis and origin given
// (transformed by the model's matrix), loads it and the bone matrices into vertex shader
// constants, then draws the indexed triangle list.
// FUNCTION: GP4 0x004f6e80
int __fastcall FUN_004f6e80(SkinModel_004f6e80* self, void* /*edx*/,
                            float rx, float ry, float rz, int a3,
                            float ux, float uy, float uz, int a7,
                            float fx, float fy, float fz, int a11,
                            float px, float py, float pz, int a15,
                            int meshIndex, int a17)
{
    using namespace gp4::x87;
    float world[4][4];
    float up[4];
    float params[4];
    float columns[3][4];

    up[2] = 1.0f;
    up[1] = 0.0f;
    up[0] = 0.0f;
    up[3] = 0.0f;
    params[0] = 1.0f;
    params[1] = 0.5f;
    params[2] = 2.0f;
    params[3] = 4.0f;

#define M(r, c) ext_f32(self->world[r][c])
#define E(v) ext_f32(v)
    world[0][0] = narrow_f32((E(ry) * M(1, 0) + E(rz) * M(2, 0)) + E(rx) * M(0, 0));
    world[1][0] = narrow_f32((E(uy) * M(1, 0) + E(uz) * M(2, 0)) + E(ux) * M(0, 0));
    world[2][0] = narrow_f32((E(fy) * M(1, 0) + E(fz) * M(2, 0)) + E(fx) * M(0, 0));
    world[3][0] = narrow_f32(((E(pz) * M(2, 0) + E(px) * M(0, 0)) + E(py) * M(1, 0)) + M(3, 0));
    world[0][1] = narrow_f32((E(ry) * M(1, 1) + E(rz) * M(2, 1)) + E(rx) * M(0, 1));
    world[1][1] = narrow_f32((E(uy) * M(1, 1) + E(uz) * M(2, 1)) + E(ux) * M(0, 1));
    world[2][1] = narrow_f32((E(fy) * M(1, 1) + E(fz) * M(2, 1)) + E(fx) * M(0, 1));
    world[3][1] = narrow_f32(((E(pz) * M(2, 1) + E(px) * M(0, 1)) + E(py) * M(1, 1)) + M(3, 1));
    world[0][2] = narrow_f32((E(rz) * M(2, 2) + E(rx) * M(0, 2)) + E(ry) * M(1, 2));
    world[1][2] = narrow_f32((E(uz) * M(2, 2) + E(ux) * M(0, 2)) + E(uy) * M(1, 2));
    world[2][2] = narrow_f32((E(fx) * M(0, 2) + E(fy) * M(1, 2)) + E(fz) * M(2, 2));
    world[3][2] = narrow_f32(((E(px) * M(0, 2) + E(py) * M(1, 2)) + E(pz) * M(2, 2)) + M(3, 2));
#undef M
#undef E
    world[0][3] = 0.0f;
    world[1][3] = 0.0f;
    world[2][3] = 0.0f;
    world[3][3] = 1.0f;

    gp4::stdcall_<0x0055c3ee, int>(&world[0][0], &world[0][0], &self->viewProjection[0][0]);
    gp4::stdcall_<0x0055c637, int>(&world[0][0], &world[0][0]);

    self->renderer->device_008->SetVertexShaderConstant(0, world, 4);
    self->renderer->device_008->SetVertexShaderConstant(4, up, 1);
    self->renderer->device_008->SetVertexShaderConstant(5, params, 1);

    SkinMesh_004f6e80* meshes = self->meshes;
    if (meshes->boneCount > 0) {
        int reg = 7;
        for (int i = 0; i < meshes->boneCount; i++, reg += 3) {
            float* dst = self->boneMatrices + i * 16;
            gp4::stdcall_<0x0055c3ee, int>(dst, meshes[meshIndex].boneOffsets + i * 16, dst);
            const uint32_t* src = reinterpret_cast<const uint32_t*>(self->boneMatrices + i * 16);
            uint32_t* out = reinterpret_cast<uint32_t*>(&columns[0][0]);
            for (int k = 0; k < 4; k++, src += 4) {
                out[k] = src[0];
                out[4 + k] = src[1];
                out[8 + k] = src[2];
            }
            self->renderer->device_008->SetVertexShaderConstant(reg - 1, columns[0], 1);
            self->renderer->device_008->SetVertexShaderConstant(reg, columns[1], 1);
            self->renderer->device_008->SetVertexShaderConstant(reg + 1, columns[2], 1);
            meshes = self->meshes;
        }
    }

    self->renderer->device_008->SetVertexShader(self->vertexShader);

    IDirect3DIndexBuffer8* indices = self->meshes->indices;
    Class_005f04b8* cache = self->renderer;
    if (cache->field_1fd0 != reinterpret_cast<uint32_t>(indices) || cache->field_1fd4 != 0) {
        cache->field_1fd0 = reinterpret_cast<uint32_t>(indices);
        cache->field_1fd4 = 0;
        cache->device_008->SetIndices(indices, 0);
    }

    IDirect3DVertexBuffer8* vertices = self->meshes->vertices;
    cache = self->renderer;
    if (reinterpret_cast<uint32_t>(vertices) != cache->field_1fb0[0] || cache->field_1fc0[0] != 0x40) {
        cache->field_1fb0[0] = reinterpret_cast<uint32_t>(vertices);
        cache->field_1fc0[0] = 0x40;
        cache->device_008->SetStreamSource(0, vertices, 0x40);
    }

    IDirect3DBaseTexture8* texture = *self->texture;
    cache = self->renderer;
    if (cache->textureFlags_1f9c[0] < 0 || cache->stageTexture_1f7c[0] != texture) {
        cache->stageTexture_1f7c[0] = texture;
        cache->textureFlags_1f9c[0] = 1;
        cache->texturesDirty_1fa4 = 1;
    }

    meshes = self->meshes;
    cache = self->renderer;
    uint32_t primCount = meshes->primCount;
    uint32_t vertexCount = meshes->vertexCount;
    gp4::Regs c{};
    c.eax = reinterpret_cast<uint32_t>(meshes);
    c.ecx = reinterpret_cast<uint32_t>(cache);
    gp4::call_regs(0x0044d440, c);   // D3DStateCache_Flush
    // 4 = D3DPT_TRIANGLELIST
    int32_t hr = cache->device_008->DrawIndexedPrimitive(4, 0, vertexCount, 0, primCount);
    return hr != 0 ? static_cast<int>(0x80004005) : 0;
}
GP4_IMPL(0x004f6e80, FUN_004f6e80, "thiscall(ptr[0x1f0]:{0xc4:u32, 0xe8:ptr[0x2000]:{8:ptr[16]:com=IDirect3DDevice8, 0x1f7c:u32{=0,0x1234,0x2000}, 0x1f9c:u8{=0,1,0x80}, 0x1fb0:u32{=0,0x3000}, 0x1fc0:u32{=0x40,0}, 0x1fd0:u32{=0,0x2000}, 0x1fd4:u32{=0,1}}, 0xec*32/4:f32[-4..4], 0x188:ptr[0x160]:{0:u32[0..100], 4:i32[0..3], 8:u32[0..100], 0x38:ptr[0xc0]:f32, 0x64:u32{=0,0x3000}, 0x68:u32{=0,0x2000}, 0xac:ptr[0xc0]:f32, 0x120:ptr[0xc0]:f32}, 0x1e8:ptr[8]:{0:u32{=0,0x1234,0x2000}}, 0x1ec:ptr[0xc0]:f32}, f32[-100..100], f32[-100..100], f32[-100..100], i32, f32[-100..100], f32[-100..100], f32[-100..100], i32, f32[-100..100], f32[-100..100], f32[-100..100], i32, f32[-100..100], f32[-100..100], f32[-100..100], i32, i32[0..2], i32) -> i32")
