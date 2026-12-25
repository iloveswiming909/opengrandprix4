#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#define g_pD3DEngine GP4_GLOBAL(uint8_t*, 0x00a4dc28)
#define DAT_00a58b2c GP4_GLOBAL(void*, 0x00a58b2c)

#pragma pack(push, 1)
struct Matrix_004a2c60 { uint32_t m[16]; };
#pragma pack(pop)

static __forceinline void SetRenderState_(int state, int value) {
    gp4::thiscall_<0x0044d290, int>(g_pD3DEngine, state, value);      // DeviceQueueRenderState
}

static __forceinline void SetStageState_(int stage, int type, int value) {
    gp4::thiscall_<0x0044d310, int>(g_pD3DEngine, stage, type, value);  // SetTextureStageState
}

static __declspec(noinline) uint32_t GreyLevel_(float intensity) {
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, gp4::x87::ext_f32(intensity) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0448)));
    gp4::call_regs(0x005daabc, c);  // __ftol
    return c.eax;
}

// Draws one textured quad (two triangles from the vertex buffer at 0x00a58b2c) with the world matrix
// `index` of the table at 0x00a56db0 moved to `position`; `intensity` scales the grey texture factor.
// FUNCTION: GP4 0x004a2c60
void __cdecl FUN_004a2c60(const uint32_t* position, const int32_t* textures, int index, float intensity) {
    if (textures == nullptr) {
        textures = GP4_ARRAY(int32_t, 0x00a58ad4);
    }
    if (DAT_00a58b2c == nullptr) {
        return;
    }
    int texture = textures[index + 3];
    if (texture == -1) {
        return;
    }
    uint8_t* engine = g_pD3DEngine;
    uint32_t handle = *(uint32_t*)(*(uint8_t**)(*(uint8_t**)(engine + 4) + 0x24) + texture * 0x4c + 0x38);
    if ((int8_t)engine[0x1f9c] < 0 || *(uint32_t*)(engine + 0x1f7c) != handle) {
        *(uint32_t*)(engine + 0x1f7c) = handle;
        engine[0x1f9c] = 1;
        engine[0x1fa4] = 1;
    }
    SetRenderState_(0xe, 0);
    SetRenderState_(7, 0);
    SetRenderState_(0x1c, 0);
    SetRenderState_(0x89, 0);
    SetStageState_(0, 0xd, 3);
    SetStageState_(0, 0xe, 3);
    SetStageState_(0, 0x19, 3);
    SetRenderState_(0x1b, 1);
    SetRenderState_(0x13, 2);
    SetRenderState_(0x14, 2);
    SetRenderState_(0xf, 1);
    SetRenderState_(0x18, 1);
    SetRenderState_(0x19, 7);
    SetRenderState_(0x2f, 0);
    SetRenderState_(0x1d, 0);
    SetStageState_(0, 0xb, 0);
    SetStageState_(0, 0x18, 0);
    SetStageState_(1, 0x18, 0);
    SetRenderState_(0x8e, 0);
    SetRenderState_(0x8d, 0);

    uint32_t level = GreyLevel_(intensity);
    uint32_t colour = (((((level << 8) | level) << 8) | level) << 8) | level;
    SetRenderState_(0x3c, (int)colour);

    SetStageState_(0, 2, 2);
    SetStageState_(0, 1, 4);
    SetStageState_(0, 3, 3);
    SetStageState_(0, 5, 2);
    SetStageState_(0, 4, 4);
    SetStageState_(0, 6, 3);
    engine = g_pD3DEngine;
    if ((int8_t)engine[0x1f9d] < 0 || *(uint32_t*)(engine + 0x1f80) != 0) {
        *(uint32_t*)(engine + 0x1f80) = 0;
        engine[0x1f9d] = 1;
        engine[0x1fa4] = 1;
    }
    SetStageState_(1, 0xb, 0);
    SetStageState_(1, 1, 1);
    SetStageState_(1, 4, 1);
    *(uint32_t*)(g_pD3DEngine + 0x24a0) = 0;

    engine = g_pD3DEngine;
    void* buffer = DAT_00a58b2c;
    if (buffer != *(void**)(engine + 0x1fb0) || *(uint32_t*)(engine + 0x1fc0) != 0x14) {
        *(void**)(engine + 0x1fb0) = buffer;
        *(uint32_t*)(engine + 0x1fc0) = 0x14;
        (*(IDirect3DDevice8**)(engine + 8))->SetStreamSource(0, (IDirect3DVertexBuffer8*)buffer, 0x14);
    }
    (*(IDirect3DDevice8**)(g_pD3DEngine + 8))->SetVertexShader(0x102);
    (*(IDirect3DDevice8**)(g_pD3DEngine + 8))->SetPixelShader(0);

    Matrix_004a2c60 world = GP4_ARRAY(Matrix_004a2c60, 0x00a56db0)[index];
    world.m[12] = position[0];
    world.m[13] = position[1];
    world.m[14] = position[2];
    engine = g_pD3DEngine;
    *(Matrix_004a2c60*)(engine + 0x2018) = world;
    (*(IDirect3DDevice8**)(engine + 8))->SetTransform(0x100, (const D3DMATRIX*)&world);

    engine = g_pD3DEngine;
    gp4::thiscall_<0x0044d440, int>(engine);  // D3DStateCache_Flush
    (*(IDirect3DDevice8**)(engine + 8))->DrawPrimitive(4, 0, 2);
}
GP4_IMPL(0x004a2c60, FUN_004a2c60,
         "cdecl(ptr[0xc]:bytes, nptr[0x20]:{0x0c*4/4:i32{=-1,0,1,2}}, i32[0..3], f32{=0.0,0.25,0.5,0.9,1.0,1.7}) -> void; "
         "gfields={0x00a4dc28:ptr[0x24a4]:{0x04:ptr[0x28]:{0x24:ptr[0x100]:{0x38*3/0x4c:u32{=0,0x1000,0x2000}}}, 0x08:ptr[16]:com=IDirect3DDevice8, 0x34*0x100/4:i32{=0,1,2}, 0x434*0x140/1:u8{0,0x80}, 0x574*0x100/1:u8{=0xff}, 0xe74:u8{=0}, 0xe78*0x100/4:i32{=0,1,2,3,4}, 0x1278*0x100/1:u8{0,0x80}, 0x1378*0x100/4:u32{=0xffffffff}, 0x1f78:u8{=0}, 0x1f7c*8/4:u32{=0,0x1000,0x2000}, 0x1f9c*8/1:u8{0,1,0x80,0xff}, 0x1fa4:u8{0,1}, 0x1fa8:u32{=0x00a5d9f0,0}, 0x1fac:u8{0,1,0x80,0xff}, 0x1fb0:u32{=0,0x3000}, 0x1fc0:i32{=0x14,0}, 0x1fd0:u32{=0,0x4000}, 0x1fd4:u32{=0,1}, 0x2018*16/4:f32{=0.0,1.0,-2.5}}, 0x00a58b2c:u32{=0,0x3000,0x3000,0x3000}, 0x00a58ae0*4/4:i32{=-1,0,1,2}, 0x00a56db0*64/4:f32{=0.0,1.0,-2.5,7.25}}")
