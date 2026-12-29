#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
// The engine's cached Direct3D state, as far as this routine writes it.
struct Engine_004a58f0 {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device;
    uint8_t Unknown0C[0x1f80 - 0x0c];
    uint32_t Texture1;            // +0x1f80
    uint8_t Unknown1F84[0x19];
    int8_t Texture1Flags;         // +0x1f9d
    uint8_t Unknown1F9E[6];
    uint8_t TextureDirty;         // +0x1fa4
    uint8_t Unknown1FA5[3];
    const D3DMATERIAL8* Material; // +0x1fa8
    int8_t MaterialFlags;         // +0x1fac
    uint8_t Unknown1FAD[3];
    uint32_t StreamBuffer;        // +0x1fb0
    uint8_t Unknown1FB4[0x0c];
    uint32_t StreamStride;        // +0x1fc0
    uint8_t Unknown1FC4[0x0c];
    uint32_t IndexBuffer;         // +0x1fd0
    uint32_t IndexBase;           // +0x1fd4
    uint8_t Unknown1FD8[0x40];
    D3DMATRIX World;              // +0x2018
    uint8_t Unknown2058[0x448];
    uint32_t Unknown24a0;
};
struct Owner_004a58f0 {
    uint8_t Unknown00[4];
    Engine_004a58f0* Engine;
};
struct Object_004a58f0 {
    Owner_004a58f0* Owner;
    uint8_t Unknown04[4];
    int32_t MeshIndex;            // +8
    uint8_t Unknown0C[0x30];
    D3DMATRIX TextureTransform;   // +0x3c
    D3DMATRIX World;              // +0x7c
};
struct Frame_004a58f0 {       // the two stack locals, in the original's order
    D3DMATERIAL8 Material;     // Diffuse is never written
    D3DMATRIX SavedWorld;
};
struct Mesh_004a58f0 {            // 0x24 bytes, table at 0x00a58b84
    uint32_t VertexBuffer;
    uint32_t IndexBuffer;
    uint32_t VertexCount;
    uint32_t PrimitiveCount;
    uint8_t Unknown10[0x14];
};
#pragma pack(pop)

#define g_Meshes GP4_ARRAY(Mesh_004a58f0, 0x00a58b84)
#define g_Texture_00a58b38 GP4_GLOBAL(IDirect3DBaseTexture8*, 0x00a58b38)
#define g_Device_00a6c0fc GP4_GLOBAL(IDirect3DDevice8*, 0x00a6c0fc)
#define g_Engine_009fb3e4 GP4_GLOBAL(void*, 0x009fb3e4)

// Kept out of line so that the routine's own frame holds only its two locals, as in the original:
// the material's Diffuse is whatever that stack slot already held.
static __declspec(noinline) void QueueRenderState(Engine_004a58f0* engine, int state, int value) {
    gp4::thiscall_<0x0044d290, int>(engine, state, value);
}

static __declspec(noinline) int SetStageState(void* engine, int stage, int state, int value) {
    return gp4::thiscall_<0x0044d310, int>(engine, stage, state, value);
}

// FUNCTION: GP4 0x004a58f0
int __cdecl FUN_004a58f0(int /*unused*/, Object_004a58f0* object) {
    Engine_004a58f0* engine = object->Owner->Engine;
    Frame_004a58f0 frame;
    D3DMATERIAL8& material = frame.Material;
    frame.SavedWorld = engine->World;
    engine->World = object->World;
    engine->Device->SetTransform(0x100, &object->World);
    g_Device_00a6c0fc->SetTexture(0, g_Texture_00a58b38);

    material.Ambient.r = 1.0f;
    material.Ambient.g = 1.0f;
    material.Ambient.b = 1.0f;
    material.Ambient.a = 1.0f;
    material.Emissive.r = 1.0f;
    material.Emissive.g = 1.0f;
    material.Emissive.b = 1.0f;
    material.Emissive.a = 1.0f;
    material.Specular.r = 1.0f;
    material.Specular.g = 1.0f;
    material.Specular.b = 1.0f;
    material.Specular.a = 1.0f;
    material.Power = 0.0f;
    if (engine->MaterialFlags < 0 || engine->Material != &material) {
        engine->MaterialFlags = 1;
        engine->Material = &material;
    }

    QueueRenderState(engine, 0x89, 0);
    QueueRenderState(engine, 0x8d, 1);
    QueueRenderState(engine, 0x91, 1);
    QueueRenderState(engine, 0x93, 0);
    QueueRenderState(engine, 0x92, 0);
    QueueRenderState(engine, 0x94, 0);
    QueueRenderState(engine, 0x18, 1);
    QueueRenderState(engine, 0x0f, 1);
    QueueRenderState(engine, 0x19, 7);
    QueueRenderState(engine, 0x1b, 1);
    gp4::thiscall_<0x0044cbe0, int>(engine);
    QueueRenderState(engine, 0x2f, 0);
    QueueRenderState(engine, 0x1d, 0);
    engine->Device->SetTransform(0x10,&object->TextureTransform);
    SetStageState(engine, 0, 0x18, 2);
    SetStageState(engine, 0, 2, 2);
    SetStageState(engine, 0, 1, 4);
    SetStageState(engine, 0, 3, 0);
    SetStageState(engine, 0, 5, 2);
    SetStageState(engine, 0, 4, 4);
    SetStageState(engine, 0, 6, 0);
    SetStageState(engine, 0, 0x0b, 0);
    SetStageState(g_Engine_009fb3e4, 0, 0x0d, 3);
    SetStageState(g_Engine_009fb3e4, 0, 0x0e, 3);
    SetStageState(engine, 1, 1, 1);
    SetStageState(engine, 1, 4, 1);

    if (engine->Texture1Flags < 0 || engine->Texture1 != 0) {
        engine->Texture1 = 0;
        engine->Texture1Flags = 1;
        engine->TextureDirty = 1;
    }
    QueueRenderState(engine, 0x13, 2);
    QueueRenderState(engine, 0x14, 2);
    engine->Unknown24a0 = 0;

    uint32_t vertexBuffer = g_Meshes[object->MeshIndex].VertexBuffer;
    if (vertexBuffer != engine->StreamBuffer || engine->StreamStride != 0x18) {
        engine->StreamBuffer = vertexBuffer;
        engine->StreamStride = 0x18;
        engine->Device->SetStreamSource(0, reinterpret_cast<IDirect3DVertexBuffer8*>(vertexBuffer), 0x18);
    }
    uint32_t indexBuffer = g_Meshes[object->MeshIndex].IndexBuffer;
    if (engine->IndexBuffer != indexBuffer || engine->IndexBase != 0) {
        engine->IndexBuffer = indexBuffer;
        engine->IndexBase = 0;
        engine->Device->SetIndices(reinterpret_cast<IDirect3DIndexBuffer8*>(indexBuffer), 0);
    }
    engine->Device->SetVertexShader(0x142);
    engine->Device->SetPixelShader(0);
    const Mesh_004a58f0* mesh = &g_Meshes[object->MeshIndex];
    gp4::thiscall_<0x0044d440, int>(engine);
    engine->Device->DrawIndexedPrimitive(4, 0, mesh->VertexCount, 0, mesh->PrimitiveCount);

    engine->World = frame.SavedWorld;
    engine->Device->SetTransform(0x100, &frame.SavedWorld);
    return SetStageState(engine, 0, 0x18, 0);
}
GP4_IMPL(0x004a58f0, FUN_004a58f0, "cdecl(i32, ptr[0xc0]:{0:ptr[0x10]:{4:ptr[0x2600]:{*bytes, 8:ptr[16]:com=IDirect3DDevice8, 0x8c:u32[0..4], 0x34*256/4:u32{=0,1}, 0x434*256/1:i8[-1..1], 0x554:u32[1..4], 0x56c:u8{0,1}, 0x56d:u8{0,1}, 0x574*256/1:u8{0xff,0xff,0xff,0,1,2}, 0x674*256/8:u32{=0,1}, 0xe74:u8[0..6], 0xe78*256/4:u32{=0,1,2}, 0x1278*256/1:i8[-1..1], 0x1378*256/4:u32{=0xffffffff,0xffffffff,0,1,2}, 0x1778*256/8:u32{=0,1}, 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x1f78:u8[0..6], 0x1f80:u32{=0,1}, 0x1f9c*8/1:u8{0,1,2,3,0x80}, 0x1fa4:u8[0..1], 0x1fac:u8{0,1,0x80}, 0x1fb0:u32{=0,1}, 0x1fc0:u32{=0,0x18}, 0x1fd0:u32{=0,1}, 0x1fd4:u32{=0,1}}}, 8:i32[0..3], 0x3c*32/4:f32}) -> i32; gfields={0x00a58b38:u32{=0,1,2}, 0x00a58b84*36/4:u32{=0,1}, 0x00a6c0fc:ptr[16]:com=IDirect3DDevice8, 0x009fb3e4:ptr[0x2000]:{*bytes, 0xe78*256/4:u32{=0,1,2}, 0x1278*256/1:i8[-1..1], 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1f78:u8[0..6]}}")
