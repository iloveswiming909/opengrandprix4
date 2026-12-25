#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#define DAT_005f0448 GP4_GLOBAL(float, 0x005f0448)
#define g_pD3DEngine GP4_GLOBAL(uint8_t*, 0x00a4dc28)
#define cockpitPointer GP4_GLOBAL(void*, 0x00a4fcc8)
#define viewCameraCar GP4_ARRAY(int32_t, 0x00a5110c)
#define arrCars GP4_ARRAY(uint8_t*, 0x00a51fd8)
#define g_pWeatherManager GP4_GLOBAL(uint8_t*, 0x00a53348)
#define g_pLcd GP4_GLOBAL(void*, 0x00a53358)

static void SetState(int state, int value)
{
    gp4::thiscall_<0x0044d290, int>(g_pD3DEngine, state, value);
}

// Doubled colour channel, clamped to the image constant, truncated by __ftol.
static __forceinline uint32_t DoubledChannel(uint32_t channel)
{
    double v = (double)channel;
    v += v;
    if (DAT_005f0448 < v) {
        v = DAT_005f0448;
    }
    gp4::Regs regs{};
    regs.st_in = 1;
    gp4::x87::set_in_st(regs, 0, gp4::x87::ext(v));
    gp4::call_regs(0x005daabc, regs);
    return regs.eax;
}

static __forceinline void EnableLight(int enable)
{
    uint8_t* engine = g_pD3DEngine;
    IDirect3DDevice8* device = *(IDirect3DDevice8**)(engine + 8);
    if (device->LightEnable(0, enable) >= 0) {
        *(uint32_t*)(engine + 0x534) = enable;
    }
}

// FUNCTION: GP4 0x0049ce40
void __cdecl FUN_0049ce40(int view)
{
    SetState(7, 1);
    SetState(0xe, 1);
    SetState(0x17, 4);
    SetState(0x1c, 1);
    SetState(0x89, 1);
    EnableLight(1);

    uint32_t ambient = *(uint32_t*)(g_pWeatherManager + 0x48);
    uint32_t r = DoubledChannel((ambient >> 16) & 0xff);
    uint32_t g = DoubledChannel((ambient >> 8) & 0xff);
    uint32_t b = DoubledChannel(ambient & 0xff);
    SetState(0x8b, (int)((((r << 8) | g) << 8) | b));

    gp4::thiscall_<0x0046ff30, void>(cockpitPointer, *(int32_t*)(arrCars[viewCameraCar[view]] + 0xd0));
    gp4::thiscall_<0x0047ac10, int>(g_pLcd);

    SetState(0x8b, (int)ambient);
    SetState(0x17, 4);
    SetState(0x89, 0);
    EnableLight(0);
}
GP4_IMPL(0x0049ce40, FUN_0049ce40, "cdecl(i32{=0,1,2,3}) -> void; gfields={0x00a4dc28:ptr[0xe80]:{8:ptr[0x10]:com=IDirect3DDevice8, 0x34*8/4:i32{=0,1,2}, 0x434*8/1:u8, 0x574*8/1:u8{0xff,0xff,0,1,2}, 0xe74:u8}, 0x00a4fcc8:ptr[0xd90]:{0x4c:ptr[0x24a8]:{8:ptr[0x10]:com=IDirect3DDevice8}, 0x54:u32{=0,0,0,0,0,1}, 0x98*294/4:u32{=0,1}, 0x530*294/4:i32{=-1,0,1,2,3,4}, 0x9c8*294/1:u8{=0,1}, 0xd88:ptr[0x210]:{0:ptr[0x20]:{0x10:u32{=0x004d4c70}}, 0x1b0:i32[0..4], 0x1b4:ptr[0xd8]:{8*4/0x34:ptr[0x20]:{0:ptr[0x100]:bytes}, 0xc*4/0x34:i32[0..5]}}, 0xd8c:ptr[0x210]:{0:ptr[0x20]:{0x10:u32{=0x004d4c90}}, 0x1b0:i32[0..4], 0x1b4:ptr[0xd8]:{8*4/0x34:ptr[0x20]:{0:ptr[0x100]:bytes}, 0xc*4/0x34:i32[0..5]}}}, 0x009fb444:ptr[0x70]:bytes, 0x00641790*294/1:u8{=0,0,1}, 0x00a5110c*4/4:i32{=0,1,2,3}, 0x00a51fd8*4/4:ptr[0xd8]:{0xd0:i32{=0xffffffff,0,1}}, 0x00a53348:ptr[0x50]:{0x48:u32}, 0x00a53358:ptr[0x240]:{0:ptr[0x2a0]:{0x1b0:u32{=0,1}, 0x1b4:u32{=0}, 0x1c0:ptr[0x200]+0x100:{0*128/4:f32{=0.0,1.0,2.5,-3.0}}, 0x1c4:ptr[0x40]:{0*4/12:i32{=-1}}, 0x1d0:ptr[0x440]:u8{0x4c,0x43,0x44,0}}, 8:ptr[0x10]:{0:ptr[0xb30]:{0x468:i32{=-1}, 0x470:ptr[16]:com=IDirect3DVertexBuffer8, 0x474:ptr[0x2060]:{8:ptr[16]:com=IDirect3DDevice8}}, 4:ptr[0xb30]:{0x468:i32{=-1}, 0x470:ptr[16]:com=IDirect3DVertexBuffer8, 0x474:ptr[0x2060]:{8:ptr[16]:com=IDirect3DDevice8}}, 8:ptr[0xb30]:{0x468:i32{=-1}, 0x470:ptr[16]:com=IDirect3DVertexBuffer8, 0x474:ptr[0x2060]:{8:ptr[16]:com=IDirect3DDevice8}}}}, 0x009fa9e0:u32{=0,1}}; comfail=off:IDirect3DDevice8::SetRenderState; maxinsn=40000000")
