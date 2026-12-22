#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/types/CGP4Shader.h>

#pragma pack(push, 1)
// Shader with one optional second texture (index into the texture table, -1 for none).
struct TexturedShader : CGP4Shader {
    int32_t secondTexture;      // 0x60
};

struct DrawBatch {
    int32_t materialKey;        // 0x00
    uint8_t Unknown04[0x1c];
    int32_t vertexBufferKey;    // 0x20
    uint8_t Unknown24[8];
    int32_t startTriangle;      // 0x2c
    int32_t triangleCount;      // 0x30
    uint32_t minVertex;         // 0x34
    uint32_t vertexCount;       // 0x38
    uint8_t Unknown3c[4];
};

struct TextureEntry {
    uint8_t Unknown00[0x20];
    uint8_t opaque;             // 0x20
    uint8_t alphaEnable;        // 0x21
    uint8_t Unknown22[0x16];
    void* texture;              // 0x38
    uint8_t Unknown3c[0x10];
};

struct VertexBufferEntry {
    uint8_t Unknown00[4];
    uint8_t buffer[0x50];       // 0x04
};

struct TextureTable {
    uint8_t Unknown00[0x24];
    TextureEntry* textures;             // 0x24
    VertexBufferEntry* vertexBuffers;   // 0x28
};

struct KeyTables {
    uint8_t Unknown00[0x204];
    int32_t* vertexBufferIndex;         // 0x204
    uint8_t Unknown208[4];
    int32_t* textureIndex;              // 0x20c
};

struct D3DEngineState {
    uint8_t Unknown00[8];
    IDirect3DDevice8* device;           // 0x08
    uint8_t Unknown0c[0x1f70];
    void* texture0;                     // 0x1f7c
    void* texture1;                     // 0x1f80
    void* texture2;                     // 0x1f84
    uint8_t Unknown1f88[0x14];
    uint8_t texture0Dirty;              // 0x1f9c
    uint8_t texture1Dirty;              // 0x1f9d
    uint8_t texture2Dirty;              // 0x1f9e
    uint8_t Unknown1f9f[5];
    uint8_t texturesDirty;              // 0x1fa4
    uint8_t Unknown1fa5[3];
    void* vertexBuffer;                 // 0x1fa8
    uint8_t vertexBufferDirty;          // 0x1fac
    uint8_t Unknown1fad[0x4f3];
    void* currentShader;                // 0x24a0
};
#pragma pack(pop)

#define g_textureTable GP4_GLOBAL(TextureTable*, 0x009fb348)
#define g_engine GP4_GLOBAL(D3DEngineState*, 0x009fb3e4)
#define g_batch GP4_GLOBAL(DrawBatch*, 0x009fb3ec)
#define g_keyTables GP4_GLOBAL(KeyTables*, 0x009fb448)

static __forceinline void SetStageState(int stage, int type, int value) {
    gp4::thiscall_<0x0044d310, void>(g_engine, stage, type, value);
}

static __forceinline void SetRenderState(int state, int value) {
    gp4::thiscall_<0x0044d290, void>(g_engine, state, value);
}

static __forceinline bool MakeCurrent(void* shader) {
    void* previous = g_engine->currentShader;
    g_engine->currentShader = shader;
    return previous != shader;
}

static __forceinline void SetTexture0(void* texture) {
    D3DEngineState* engine = g_engine;
    if ((engine->texture0Dirty & 0x80) || engine->texture0 != texture) {
        engine->texture0 = texture;
        engine->texture0Dirty = 1;
        engine->texturesDirty = 1;
    }
}

static __forceinline void SetTexture1(void* texture) {
    D3DEngineState* engine = g_engine;
    if ((engine->texture1Dirty & 0x80) || engine->texture1 != texture) {
        engine->texture1 = texture;
        engine->texture1Dirty = 1;
        engine->texturesDirty = 1;
    }
}

static __forceinline void SetTexture2(void* texture) {
    D3DEngineState* engine = g_engine;
    if ((engine->texture2Dirty & 0x80) || engine->texture2 != texture) {
        engine->texture2 = texture;
        engine->texture2Dirty = 1;
        engine->texturesDirty = 1;
    }
}

static __forceinline void SetVertexBuffer(void* buffer) {
    D3DEngineState* engine = g_engine;
    if ((engine->vertexBufferDirty & 0x80) || engine->vertexBuffer != buffer) {
        engine->vertexBuffer = buffer;
        engine->vertexBufferDirty = 1;
    }
}

// FUNCTION: GP4 0x004608f0
int __fastcall FUN_004608f0(TexturedShader* self, void* /*edx*/, DrawBatch* batches, int batchCount,
                            int pass) {
    if ((uint32_t)(pass & 0xff) >= self->unk_5c) {
        return 0;
    }

    g_batch = batches;
    int32_t* vertexBufferIndex = g_keyTables->vertexBufferIndex;
    int32_t* textureIndex = g_keyTables->textureIndex;

    if (MakeCurrent(self)) {
        SetStageState(1, 0x18, 0);
        SetStageState(0, 0x18, 0);
        SetRenderState(0x8d, 0);
        SetRenderState(0x91, 0);
        SetRenderState(0x93, 0);
        SetRenderState(0x92, 0);
        SetRenderState(0x94, 0);
        SetTexture1(0);
        SetStageState(0, 0xb, 0);
        SetStageState(0, 2, 2);
        SetStageState(0, 1, 4);
        SetStageState(0, 3, 0);
        SetStageState(0, 5, 2);
        SetStageState(0, 4, 2);
        SetStageState(0, 6, 0);
        SetRenderState(0x18, 1);
        SetRenderState(0x19, 7);
        SetRenderState(0x13, 5);
        SetRenderState(0x14, 6);
        SetRenderState(0x2f, 0);
        SetStageState(0, 0xd, 3);
        SetStageState(0, 0xe, 3);
        SetRenderState(0x80, 0);
        gp4::thiscall_<0x0044cb50, int>(g_engine);
        SetRenderState(0x1d, 0);

        if (self->secondTexture != -1) {
            SetTexture1(g_textureTable->textures[self->secondTexture].texture);
            SetTexture2(0);
            SetStageState(1, 2, 2);
            SetStageState(1, 1, 4);
            SetStageState(1, 3, 1);
            SetStageState(1, 5, 2);
            SetStageState(1, 4, 3);
            SetStageState(1, 6, 1);
            SetStageState(2, 1, 1);
            SetStageState(2, 4, 1);

            const float matrix[16] = {
                0.25f, 0.0f,   0.0f, 0.0f,
                0.0f,  -0.25f, 0.0f, 0.0f,
                0.0f,  0.0f,   1.0f, 0.0f,
                0.5f,  0.35f,  0.0f, 1.0f,
            };
            D3DMATRIX transform = *(const D3DMATRIX*)matrix;
            g_engine->device->SetTransform(0x11, &transform);

            SetStageState(1, 0xd, 3);
            SetStageState(1, 0xe, 3);
            SetStageState(1, 0x18, 2);
            SetStageState(1, 0xb, 0x20000);
        } else {
            SetStageState(1, 1, 1);
            SetStageState(1, 4, 1);
        }
    }

    int32_t bufferSlot = vertexBufferIndex[batches->vertexBufferKey];
    int32_t textureSlot = textureIndex[batches->materialKey];
    SetVertexBuffer(bufferSlot == -1 ? 0 : g_textureTable->vertexBuffers[bufferSlot].buffer);
    SetTexture0(textureSlot == -1 ? 0 : g_textureTable->textures[textureSlot].texture);

    TextureEntry* entry = 0;
    uint8_t alphaEnable;
    if (textureSlot != -1) {
        entry = &g_textureTable->textures[textureSlot];
    }
    if (entry && entry->opaque) {
        SetRenderState(0xf, 1);
        SetRenderState(0x1b, 1);
        SetRenderState(0x18, 1);
    } else {
        alphaEnable = entry ? entry->alphaEnable : 0;
        SetRenderState(0xf, alphaEnable);
        SetRenderState(0x1b, 0);
        SetRenderState(0x18, 0x80);
    }

    if (batchCount != 0) {
        int32_t startTriangle = g_batch->startTriangle;
        int32_t triangles = 0;
        uint32_t first = 0xffffffff;
        uint32_t end = 0;
        int remaining = batchCount;
        do {
            DrawBatch* batch = g_batch;
            triangles += batch->triangleCount;
            if (batch->minVertex < first) {
                first = batch->minVertex;
            }
            if (batch->minVertex + batch->vertexCount > end) {
                end = batch->minVertex + batch->vertexCount;
            }
            g_batch = batch + 1;
        } while (--remaining);

        D3DEngineState* engine = g_engine;
        gp4::thiscall_<0x0044d440, void>(engine);
        engine->device->DrawIndexedPrimitive(4, first, end - first,
                                             startTriangle * 3, triangles);
    }
    return 0;
}
GP4_IMPL(0x004608f0, FUN_004608f0,
         "thiscall(u32{=0x009fc000}, ptr[0x100]:{*bytes, 0*4/0x40:i32[0..2], 0x20*4/0x40:i32[0..2], 0x2c*4/0x40:u32[0..4], 0x30*4/0x40:u32[0..8], 0x34*4/0x40:u32[0..16], 0x38*4/0x40:u32[0..8]}, i32{=0,1,2,3}, i32[0..511]) -> void; comfail=off; gfields={0x009fc05c:u32{=0,1,2,64,255,256}, 0x009fc060:i32{=-1,0,1,2}, 0x009fb448:ptr[0x220]:{0x1b0:u32{=4}, 0x1b4:ptr[0xd0]:{0x8*4/0x34:ptr[4]:{0:ptr[0x60]:f32}, 0xc*4/0x34:u32[0..3]}, 0x204:ptr[0x40]:{0*8/4:i32{=0xffffffff,0,1}}, 0x20c:ptr[0x40]:{0*8/4:i32{=0xffffffff,0,1}}}, 0x009fb348:ptr[0x160]:{0x24:ptr[0x100]:{0x20*3/0x4c:u8{=0,1}, 0x21*3/0x4c:u8{=0,1}, 0x38*3/0x4c:nptr[16]:com=IDirect3DTexture8}, 0x28:ptr[0x120]:bytes}, 0x009fb3e4:ptr[0x2500]:{8:ptr[16]:com=IDirect3DDevice8, 0x34*8/4:i32{=0,1,2}, 0x8c:i32{=0,1,2,3}, 0x434*8/1:u8, 0x44a:u8{=0,0x80}, 0x554:u32{=0,1,2,3}, 0x56c:u8{=0,1}, 0x56d:u8{=0,1}, 0x574*8/1:u8{0xff,0xff,0,1,2}, 0x58a:u8{=0xff,0xff,3}, 0x674*8/8:i32{=0,1,2}, 0x678*8/8:u8[0..7], 0xe74:u8[0..64], 0xe78*0x40/4:u32{=0,1,2}, 0x1278*0x40/1:u8{=0,0x80}, 0x1378*0x40/4:i32{=0xffffffff,0,1,2}, 0x1778*4/8:i32{=0,1,2}, 0x177c*4/8:u8{=0,1}, 0x177d*4/8:u8[0..31], 0x1f78:u8{=0,1,2,3}, 0x1f7c*8/4:nptr[16]:com=IDirect3DTexture8, 0x1f80:i32{=0,1}, 0x1f9c:u8{=0,1,0x80}, 0x1f9d:u8{=0,1,0x80}, 0x1f9e:u8{=0,1,0x80}, 0x1fa4:u8{=0,1}, 0x1fa8:nptr[0x44]:bytes, 0x1fac:u8{=0,1,0x80}, 0x24a0:u32{=0,0x009fc000}}}")
