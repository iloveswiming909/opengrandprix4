#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#define g_pD3DEngine GP4_GLOBAL(uint8_t*, 0x00a4dc28)

#pragma pack(push, 1)
struct Matrix_004a3000 { float m[4][4]; };
#pragma pack(pop)

static inline void SetState(int state, int value) {
    gp4::thiscall_<0x0044d290, int>(g_pD3DEngine, state, value);     // DeviceQueueRenderState
}

static inline void SetStage(int stage, int type, int value) {
    gp4::thiscall_<0x0044d310, int>(g_pD3DEngine, stage, type, value);  // SetTextureStageState
}

// Sets up the render and texture-stage state (no z test, additive-style stages), places the world
// matrix at (x, y, z) and draws two triangles from the quad vertex buffer at 0x00a58b2c.
// FUNCTION: GP4 0x004a3000
void __cdecl FUN_004a3000(float x, float y, float z) {
    uint8_t* engine = g_pD3DEngine;
    int index = GP4_GLOBAL(int, 0x00a58440);
    uint32_t texture = 0;
    if (index != -1) {
        uint8_t* records = *(uint8_t**)(*(uint8_t**)(engine + 4) + 0x24);
        texture = *(uint32_t*)(records + index * 0x4c + 0x38);
    }
    if ((int8_t)engine[0x1f9c] < 0 || *(uint32_t*)(engine + 0x1f7c) != texture) {
        *(uint32_t*)(engine + 0x1f7c) = texture;
        engine[0x1f9c] = 1;
        engine[0x1fa4] = 1;
    }

    SetState(0xe, 0);
    SetState(7, 0);
    SetStage(0, 0xd, 3);
    SetStage(0, 0xe, 3);
    SetStage(0, 0x19, 3);
    SetState(0x1b, 0);
    SetState(0xf, 0);
    SetState(0x2f, 0);
    SetState(0x1d, 0);
    SetStage(0, 0xb, 0);
    SetStage(0, 0x18, 0);
    SetStage(1, 0x18, 0);
    SetState(0x8e, 0);
    SetState(0x8d, 0);
    SetStage(0, 2, 2);
    SetStage(0, 1, 2);
    SetStage(0, 3, 0);
    SetStage(0, 5, 2);
    SetStage(0, 4, 2);
    SetStage(0, 6, 0);

    engine = g_pD3DEngine;
    if ((int8_t)engine[0x1f9d] < 0 || *(uint32_t*)(engine + 0x1f80) != 0) {
        *(uint32_t*)(engine + 0x1f80) = 0;
        engine[0x1f9d] = 1;
        engine[0x1fa4] = 1;
    }

    SetStage(1, 0xb, 0);
    SetStage(1, 1, 1);
    SetStage(1, 4, 1);

    *(uint32_t*)(g_pD3DEngine + 0x24a0) = 0;

    engine = g_pD3DEngine;
    IDirect3DVertexBuffer8* vertexBuffer = GP4_GLOBAL(IDirect3DVertexBuffer8*, 0x00a58b2c);
    if (vertexBuffer != *(IDirect3DVertexBuffer8**)(engine + 0x1fb0) || *(uint32_t*)(engine + 0x1fc0) != 0x14) {
        *(IDirect3DVertexBuffer8**)(engine + 0x1fb0) = vertexBuffer;
        *(uint32_t*)(engine + 0x1fc0) = 0x14;
        (*(IDirect3DDevice8**)(engine + 8))->SetStreamSource(0, vertexBuffer, 0x14);
    }
    (*(IDirect3DDevice8**)(g_pD3DEngine + 8))->SetVertexShader(0x102);
    (*(IDirect3DDevice8**)(g_pD3DEngine + 8))->SetPixelShader(0);

    Matrix_004a3000 world = GP4_GLOBAL(Matrix_004a3000, 0x00a56e70);
    world.m[3][0] = x;
    world.m[3][1] = GP4_GLOBAL(float, 0x0064a960) + y - GP4_GLOBAL(float, 0x0064a964);
    world.m[3][2] = z;

    engine = g_pD3DEngine;
    IDirect3DDevice8* device = *(IDirect3DDevice8**)(engine + 8);
    *(Matrix_004a3000*)(engine + 0x2018) = world;
    device->SetTransform(0x100, (const D3DMATRIX*)&world);

    engine = g_pD3DEngine;
    gp4::thiscall_<0x0044d440, int>(engine);                            // D3DStateCache_Flush
    (*(IDirect3DDevice8**)(engine + 8))->DrawPrimitive(4, 0, 2);
}
GP4_IMPL(0x004a3000, FUN_004a3000, "cdecl(f32, f32, f32) -> void; gfields={0x00a4dc28:ptr[0x2500]:{*bytes, 4:ptr[0x40]:{0x24:ptr[0x400]:{0x38*8/0x4c:u32{=0,0x40,0x80}}}, 8:ptr[16]:com=IDirect3DDevice8, 0x34*256/4:u32{=0,1,2}, 0x8c:i32{=0,1,2,3}, 0x434*256/1:i8[-1..1], 0x554:u32{=0,1,2,3}, 0x56c:u8{=0,1}, 0x56d:u8{=0,1}, 0x574*256/1:u8{0xff,0xff,0xff,0,1,2}, 0x58a:u8{=0xff,0xff,3}, 0x674*256/8:u32{=0,1,2}, 0x678*256/8:u8[0..255], 0xe74:u8[0..6], 0xe78*256/4:u32{=0,1,2}, 0x1278*256/1:i8[-1..1], 0x1378*256/4:u32{=0xffffffff,0xffffffff,0,1,2}, 0x1778*256/8:u32{=0,1,2}, 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x1f78:u8[0..6], 0x1f7c*8/4:u32{=0,0x40}, 0x1f9c*8/1:u8{=0,1,0x80}, 0x1fa4:u8[0..1], 0x1fa8:u32{=0,0x00a58b40}, 0x1fac:u8{=0,1,0x80}, 0x1fb0:u32{=0,0x1000}, 0x1fc0:u32{=0,0x14}, 0x1fd0:u32{=0,0x2000}, 0x1fd4:u32{=0,1}}, 0x00a58440:i32{=0xffffffff,0,1,2,3}, 0x00a58b2c:u32{=0,0x1000}, 0x00a56e70*16/4:f32{=0.0,1.0,-2.5,100.0}, 0x0064a960:f32{=0.0,1.5,-3.0,0.1}, 0x0064a964:f32{=0.0,1.5,7.0,0.3}}")
