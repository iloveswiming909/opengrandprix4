#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
// The fields of the Direct3D engine (its state cache) that this routine touches.
struct Unknown_004a4de0_Engine {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device;               // +0x08
    uint8_t Unknown0C[0x1f7c - 0x0c];
    uint32_t Texture[8];                    // +0x1f7c
    int8_t TextureFlags[8];                 // +0x1f9c
    uint8_t TextureAny;                     // +0x1fa4
    uint8_t Unknown1fa5[3];
    const D3DMATERIAL8* Material;           // +0x1fa8
    int8_t MaterialFlags;                   // +0x1fac
    uint8_t Unknown1fad[3];
    IDirect3DVertexBuffer8* StreamSource;   // +0x1fb0
    uint8_t Unknown1fb4[0x0c];
    uint32_t StreamStride;                  // +0x1fc0
    uint8_t Unknown1fc4[0x0c];
    IDirect3DIndexBuffer8* Indices;         // +0x1fd0
    uint32_t BaseVertexIndex;               // +0x1fd4
    uint8_t Unknown1fd8[0x2018 - 0x1fd8];
    D3DMATRIX World;                        // +0x2018
    uint8_t Unknown2058[0x24a0 - 0x2058];
    uint32_t Unknown24a0;
};

struct Unknown_004a4de0_Owner {
    uint8_t Unknown00[4];
    Unknown_004a4de0_Engine* Engine;        // +0x04
};

struct Unknown_004a4de0_Params {
    Unknown_004a4de0_Owner* Owner;          // +0x00
    uint8_t Unknown04[4];
    int32_t Mesh;                           // +0x08
    uint8_t Unknown0C[0x30];
    D3DMATRIX TextureTransform;             // +0x3c
    uint8_t Unknown7C[0x40];
    D3DMATRIX World;                        // +0xbc
};

struct Unknown_004a4de0_Mesh {              // 36 bytes
    IDirect3DVertexBuffer8* Vertices;
    IDirect3DIndexBuffer8* Indices;
    uint32_t VertexCount;
    uint32_t PrimitiveCount;
    uint8_t Unknown10[0x14];
};
#pragma pack(pop)

#define DAT_00a58b38 GP4_GLOBAL(uint32_t, 0x00a58b38)
#define DAT_00a58b40 GP4_GLOBAL(D3DMATERIAL8, 0x00a58b40)
#define DAT_00a58b84 GP4_ARRAY(Unknown_004a4de0_Mesh, 0x00a58b84)

static void QueueState(Unknown_004a4de0_Engine* engine, int32_t state, int32_t value) {
    gp4::thiscall_<0x0044d290, int>(engine, state, value);
}

static void QueueStage(Unknown_004a4de0_Engine* engine, int32_t stage, int32_t type, int32_t value) {
    gp4::thiscall_<0x0044d310, int>(engine, stage, type, value);
}

static void SetColour(D3DCOLORVALUE& colour, float value) {
    colour.a = value;
    colour.b = value;
    colour.g = value;
    colour.r = value;
}

// The original re-reads the mesh index from the parameters at each use (after the device calls).
static __declspec(noinline) const Unknown_004a4de0_Mesh* MeshOf(const Unknown_004a4de0_Params* params) {
    return &DAT_00a58b84[params->Mesh];
}

// FUNCTION: GP4 0x004a4de0
void __cdecl FUN_004a4de0(int32_t /*unused*/, Unknown_004a4de0_Params* params) {
    Unknown_004a4de0_Engine* engine = params->Owner->Engine;

    D3DMATRIX savedWorld = engine->World;
    engine->World = params->World;
    engine->Device->SetTransform(0x100, &params->World);

    const uint32_t texture = DAT_00a58b38;
    if (engine->TextureFlags[0] < 0 || engine->Texture[0] != texture) {
        engine->Texture[0] = texture;
        engine->TextureFlags[0] = 1;
        engine->TextureAny = 1;
    }

    SetColour(DAT_00a58b40.Ambient, 1.0f);
    SetColour(DAT_00a58b40.Emissive, 1.0f);
    SetColour(DAT_00a58b40.Specular, 1.0f);
    DAT_00a58b40.Power = 0.0f;
    if (engine->MaterialFlags < 0 || engine->Material != &DAT_00a58b40) {
        engine->Material = &DAT_00a58b40;
        engine->MaterialFlags = 1;
    }

    QueueState(engine, 0x89, 0);
    QueueState(engine, 0x8d, 1);
    QueueState(engine, 0x91, 1);
    QueueState(engine, 0x93, 0);
    QueueState(engine, 0x92, 0);
    QueueState(engine, 0x94, 0);
    QueueState(engine, 0x18, 1);
    QueueState(engine, 0x0f, 1);
    QueueState(engine, 0x19, 7);
    QueueState(engine, 0x1b, 1);
    gp4::thiscall_<0x0044cb50, int>(engine);
    QueueState(engine, 0x2f, 0);
    QueueState(engine, 0x1d, 0);

    engine->Device->SetTransform(0x10, &params->TextureTransform);

    QueueStage(engine, 0, 0x18, 2);
    QueueStage(engine, 0, 0x0d, 3);
    QueueStage(engine, 0, 0x0e, 3);
    QueueStage(engine, 0, 2, 2);
    QueueStage(engine, 0, 1, 4);
    QueueStage(engine, 0, 3, 0);
    QueueStage(engine, 0, 5, 2);
    QueueStage(engine, 0, 4, 4);
    QueueStage(engine, 0, 6, 0);
    QueueStage(engine, 0, 0x0b, 0);
    QueueStage(engine, 1, 1, 1);
    QueueStage(engine, 1, 4, 1);

    if (engine->TextureFlags[1] < 0 || engine->Texture[1] != 0) {
        engine->Texture[1] = 0;
        engine->TextureFlags[1] = 1;
        engine->TextureAny = 1;
    }

    QueueState(engine, 0x13, 2);
    QueueState(engine, 0x14, 2);
    engine->Unknown24a0 = 0;

    IDirect3DVertexBuffer8* vertices = MeshOf(params)->Vertices;
    if (vertices != engine->StreamSource || engine->StreamStride != 0x18) {
        engine->StreamSource = vertices;
        engine->StreamStride = 0x18;
        engine->Device->SetStreamSource(0, vertices, 0x18);
    }
    IDirect3DIndexBuffer8* indices = MeshOf(params)->Indices;
    if (engine->Indices != indices || engine->BaseVertexIndex != 0) {
        engine->Indices = indices;
        engine->BaseVertexIndex = 0;
        engine->Device->SetIndices(indices, 0);
    }
    engine->Device->SetVertexShader(0x142);
    engine->Device->SetPixelShader(0);

    const Unknown_004a4de0_Mesh* mesh = MeshOf(params);
    const uint32_t primitiveCount = mesh->PrimitiveCount;
    const uint32_t vertexCount = mesh->VertexCount;
    gp4::thiscall_<0x0044d440, int>(engine);
    engine->Device->DrawIndexedPrimitive(4, 0, vertexCount, 0, primitiveCount);

    engine->World = savedWorld;
    engine->Device->SetTransform(0x100, &savedWorld);
    QueueStage(engine, 0, 0x18, 0);
}
GP4_IMPL(0x004a4de0, FUN_004a4de0, "cdecl(u32, ptr[0x100]:{*bytes, 0:ptr[8]:{4:ptr[0x2500]:{*bytes, 8:ptr[16]:com=IDirect3DDevice8, 0x34*256/4:u32{=0,1,2}, 0x8c:i32{=0,1,2,3}, 0x434*256/1:i8[-1..1], 0x554:u32{=0,1,2,3}, 0x56c:u8{=0,1}, 0x56d:u8{=0,1}, 0x574*256/1:u8{0xff,0xff,0xff,0,1,2}, 0x58a:u8{=0xff,0xff,3}, 0x674*256/8:u32{=0,1,2}, 0x678*256/8:u8[0..255], 0xe74:u8[0..6], 0xe78*256/4:u32{=0,1,2}, 0x1278*256/1:i8[-1..1], 0x1378*256/4:u32{=0xffffffff,0xffffffff,0,1,2}, 0x1778*256/8:u32{=0,1,2}, 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x1f78:u8[0..6], 0x1f7c*8/4:u32{=0,1}, 0x1f9c*8/1:u8{=0,1,0x80}, 0x1fa4:u8[0..1], 0x1fa8:u32{=0,0x00a58b40}, 0x1fac:u8{=0,1,0x80}, 0x1fb0:u32{=0,0x1000}, 0x1fc0:u32{=0,0x18}, 0x1fd0:u32{=0,0x2000}, 0x1fd4:u32{=0,1}}}, 8:i32[0..3]}) -> void; gfields={0x00a58b38:u32{=0,1}, 0x00a58b84*4/36:u32{=0,0x1000}, 0x00a58b88*4/36:u32{=0,0x2000}, 0x00a58b8c*4/36:u32[0..100], 0x00a58b90*4/36:u32[0..100]}")
