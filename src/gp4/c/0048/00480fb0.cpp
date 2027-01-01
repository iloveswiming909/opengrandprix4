#include <gp4/gp4.h>

#define g_pD3DEngine GP4_GLOBAL(uint32_t, 0x00a4dc28)
#define g_pSkyText GP4_GLOBAL(uint32_t, 0x00a502c8)
#define DAT_00a67860 GP4_GLOBAL(uint8_t, 0x00a67860)

// FUNCTION: GP4 0x00480fb0
void __cdecl FUN_00480fb0(gp4::Regs* r) {
    r->ecx = g_pD3DEngine;
    DAT_00a67860 = 1;
    gp4::call_regs(0x0044c970, *r);
    r->ecx = g_pD3DEngine;
    gp4::call_regs(0x0044a980, *r);
    r->ecx = g_pD3DEngine;
    gp4::call_regs(0x0044cc80, *r);
    r->ecx = g_pD3DEngine;
    const uint32_t one[1] = { 1u };
    gp4::call_regs_stdcall(0x0044ad60, *r, one);
    r->ecx = g_pSkyText;
    gp4::call_regs(0x00480ec0, *r);
    r->eax = g_pD3DEngine;
    const uint32_t engine[1] = { r->eax };
    gp4::call_regs_cdecl(0x004a7d20, *r, engine);
    r->ecx = g_pD3DEngine;
    gp4::call_regs_stdcall(0x0044c4c0, *r, one);
    r->ecx = g_pD3DEngine;
    gp4::call_regs(0x0044c980, *r);
}
GP4_IMPL(0x00480fb0, FUN_00480fb0,
    "regs() -> (eax, ecx, edx, cf, pf, af, zf, sf, of); gfields={0x00a4dc28:ptr[0x2ba0]:{*bytes,"
    " 4:ptr[0x900]:{8:u32{=0}, 0x24:ptr[0x800]:{8*2/0x4c:u8[0..3], 0x28*2/0x4c:u32{=0,0x100},"
    " 0x38*2/0x4c:ptr[16]:com=IDirect3DTexture8, 0x44*2/0x4c:ptr[16]:{0:ptr[0x40]:{0x18:u32{=0x005a8270},"
    " 0x28:u32{=0x005a82b0}}}, 0xd0*6/0x4c:u32{=0,0x40,0x80}}, 0x44:u32{=0}, 0x8f8:u32[0..2]},"
    " 8:ptr[16]:com=IDirect3DDevice8, 0x34*256/4:u32{=0,1}, 0x8c:i32{=0,1,2,3}, 0x434*256/1:u8{0,0,0x80},"
    " 0x44a:u8{=0,0x80}, 0x554:u32{=0,1,2,3}, 0x559:u8{=0,1,2}, 0x55c*4/4:u32{=0,1}, 0x56c:u8{=0,1},"
    " 0x56d:u8{=0,1}, 0x574*16/1:u8{=0xff,0xff,0,1}, 0x58a:u8{=0xff,3}, 0x674*256/8:u32{=0,1},"
    " 0x678*256/8:u8{=0,1,2}, 0xe74:u8[0..3], 0xe78*256/4:u32{=0,1,2}, 0x1278*256/1:u8{0,0,0x80},"
    " 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1778*256/8:u32{=0,1}, 0x177c*256/8:u8{=0,1},"
    " 0x177d*256/8:u8{=0,1,2}, 0x1f78:u8[0..3], 0x1f7c*8/4:u32{=0}, 0x1f9c*8/1:u8[0..1], 0x1fa4:u8[0..1],"
    " 0x1fa8:u32{=0x00a5eac8,0x00a5ead0}, 0x1fac:u8{=0,1}, 0x1fb0:u32{=0,1}, 0x1fc0:i32{=0,0x1c},"
    " 0x24a4:u8{=0,1}, 0x24b8:u8{=1,1,1,0}, 0x24b9:u8{=1,1,1,0}, 0x24ba:u8{=1,1,0}, 0x24bc:u32[0..1],"
    " 0x24c0:nptr[16]:com=IDirect3DSurface8},"
    " 0x00a502c8:ptr[0x40]:{0x34:ptr[0xc]:{0*3/4:ptr[0xb30]:{0x468:u32{=2,3,7}, 0x474:u32{=0}}},"
    " 0x38:ptr[8]:{0:ptr[0x40]:{0:u32{=0,0x41,0x00420041}}}}, 0x00ae6620:u32{=0,640,1024,1600,4000},"
    " 0x00ae6624:u32{=1,3,480,768,1200}, 0x00a5eb10*64/4:i32{=0xffffffff,0,1,2},"
    " 0x00a5ec10*3/4:i32{=0xffffffff,0,1,2,3,4,5,6,7},"
    " 0x00a5ec1c:nptr[0x28]:{0x24:ptr[0x150]:{0x18*4/0x4c:u32[1..4096], 0x1c*4/0x4c:u32[1..4096]}},"
    " 0x00a5ec20*1680/4:u32{=0,1,2,3}, 0x00a60660:ptr[16]:com=IDirect3DVertexBuffer8,"
    " 0x00a60664:i32[0..1], 0x00a60668:u32[0..8]}; comfail=off")
