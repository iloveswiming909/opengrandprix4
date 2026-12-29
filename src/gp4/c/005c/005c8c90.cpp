#include <gp4/gp4.h>

static uint32_t f32bits(float f) { return *reinterpret_cast<uint32_t*>(&f); }

// FUNCTION: GP4 0x005c8c90
int32_t __fastcall FUN_005c8c90(void* self, void* /*edx*/, int32_t a0, int32_t a1, float a2, float a3,
                                float a4, float a5, int32_t a6, int32_t a7, int32_t a8, float a9)
{
    (void)a0;
    const int32_t branch = (static_cast<uint8_t>(a8) == 0) ? 1 : 4;
    return gp4::thiscall_<0x005bd760, int32_t>(self, 0, 0, static_cast<int32_t>(f32bits(a2)),
        static_cast<int32_t>(f32bits(a3)), static_cast<int32_t>(f32bits(a4)),
        static_cast<int32_t>(f32bits(a5)), a7, static_cast<int32_t>(f32bits(a9)), a1, a6, a6, a6,
        branch, 0, 0, 2, 0);
}
GP4_IMPL(0x005c8c90, FUN_005c8c90, "thiscall(ptr[0x5e0]:{*bytes, 0:u32{=0x005fa138}, 0x9a:u8{=0,1}, 0x48:u32{=0,2,10}, 0x4c:u32{=0,2,10}, 0xa0:u32{=0}, 0xa4:u32{=0}, 0xc8:u32{=0}, 0x84:f32{=0,10.5,-3.0,100.0}, 0x88:f32{=0,7.25,50.0}, 0x8c:f32{=1.0,20.0}, 0x90:f32{=1.0,30.0}, 0xf4:nptr[16]:com=IDirect3DVertexBuffer8, 0xfc:u32{=0}, 0x138:ptr[0x21490]:{0x21480:f32{=1.0,2.0}}, 0x140:u32{=0,1,2,0x10000,0x10001}, 0x15c:u8{=0,1}, 0x164:f32, 0x184:f32{=1.0,0.5}, 0x18c:i32{=1}, 0x190:i32[0..3], 0x194:i32[0..3], 0x198:u8{=0,1}, 0x1bc:f32, 0x5c8:nptr[0x100]:bytes, 0x5cc:u32{=0,0,1}, 0x5d4:u32{=0,1}}, i32, i32[0..3], f32{=0,10.5}, f32{=0,7.25}, f32{=1.0,20.0}, f32{=1.0,30.0}, i32{=0,1}, i32{=1,2}, i32{=0,1}, f32{=0.25,1.0,4.0}) -> i32; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off; gfields={0x00b47664:u32{=0}, 0x00b47668:u32{=0,7}, 0x00b4766c:f32{=0,2.5}, 0x00b47630:i32{=1,2}, 0x00b36b0c*4/4:u32{=0}, 0x009ed5d0:ptr[16]:u8{=0}, 0x009ed5b8:i32{=480,600}}")
