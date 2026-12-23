#include <gp4/gp4.h>
#include <gp4/types/Class_005fa8cc.h>

// FUNCTION: GP4 0x005d5060
void __fastcall FUN_005d5060(Class_005fa8cc* self, void* /*edx*/, uint32_t x, uint32_t y, char store) {
    if (store != 0) {
        self->field_54[6] = x;
        self->field_54[7] = y;
    }
    *reinterpret_cast<uint32_t*>(&self->field_8c) = x;
    *reinterpret_cast<uint32_t*>(&self->field_90) = y;
    gp4::thiscall_<0x005d5140, void>(self);  // Gadget_SplitRect
    gp4::thiscall_<0x005cd420, void>(&self->member_0e0, self->field_8c, self->field_90, 1, 1);
    gp4::thiscall_<0x005cd420, void>(&self->member_120, GP4_FIELD(float, self, 0x1a0),
                                     GP4_FIELD(float, self, 0x1a4), 1, 1);
}
GP4_IMPL(0x005d5060, FUN_005d5060, "thiscall(ptr[0x200]:{0xe0:nptr[16]:com=IDirect3DVertexBuffer8, 0xf0:i32{=0,1,2}, 0x108:u32{=0,1}, 0xf4:i32{=0,1,2}, 0xe8:f32[-100..100], 0xec:f32[-100..100], 0x120:nptr[16]:com=IDirect3DVertexBuffer8, 0x130:i32{=0,1,2}, 0x148:u32{=0,1}, 0x134:i32{=0,1,2}, 0x128:f32[-100..100], 0x12c:f32[-100..100], 0x170:i32{=0,1}, 0x1a0:f32[-100..100], 0x1a4:f32[-100..100], 0x1a8:f32[-100..100], 0x1ac:f32[-100..100], 0x1b4:f32[-100..100], 0x1b8:f32[-100..100]}, f32[-100..100], f32[-100..100], i32{=0,1,0x100}) -> void; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b2e7c0:ptr[0x300]+0x80:{0x5c:i32[2..9], 0x60:i32[2..9], 0x88:i32[2..9], 0x8c:i32[2..9], 0xb4:i32[2..9], 0xb8:i32[2..9], 0x94:ptr[0x60]:bytes, 0xc0:ptr[0x60]:bytes}, 0x009ed5b8:i32{=0,1,2,4}, 0x009ed5bc:i32{=0,1,2,4}}")
