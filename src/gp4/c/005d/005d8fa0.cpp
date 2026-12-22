#include <gp4/gp4.h>
#include <gp4/types/Class_005faacc.h>

// Vtable slot 3 of Class_005faacc. Stores the (first, second) pair into the rectangle size fields
// +0x8c/+0x90 and, when the byte flag is set, also into field_54[6]/[7] (+0x6c/+0x70); then forwards
// the pair together with field_130/field_134 to the embedded member at +0xe0 (FUN_005cd420).
// FUNCTION: GP4 0x005d8fa0
int32_t __fastcall Class_005faacc_SetRectSize(Class_005faacc* self, void* /*edx*/, uint32_t first, uint32_t second, uint8_t both) {
    if (both != 0) {
        self->field_54[6] = first;
        self->field_54[7] = second;
    }
    *reinterpret_cast<uint32_t*>(&self->field_8c) = first;
    *reinterpret_cast<uint32_t*>(&self->field_90) = second;
    return gp4::thiscall_<0x005cd420, int32_t>(&self->member_0e0, first, second, self->field_130, self->field_134);
}
GP4_IMPL(0x005d8fa0, Class_005faacc_SetRectSize, "thiscall(ptr[0x13c]:{0:u32{=0x005faacc}, 0xe0:nptr[16]:com=IDirect3DVertexBuffer8, 0xe8:f32[-100..100], 0xec:f32[-100..100], 0xf0:i32{=0,1,2}, 0xf4:i32{=0,1,2}, 0x108:u32{=0,1}, 0x130:i32{=0,1,2}, 0x134:i32{=0,1,2}}, f32[-100..100], f32[-100..100], u32{0,1,0x100,2}) -> i32; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b2e7c0:ptr[0x300]+0x80:{0x5c:i32[2..9], 0x60:i32[2..9], 0x88:i32[2..9], 0x8c:i32[2..9], 0xb4:i32[2..9], 0xb8:i32[2..9], 0x94:ptr[0x60]:bytes, 0xc0:ptr[0x60]:bytes}, 0x009ed5b8:i32{=0,1,2,4}, 0x009ed5bc:i32{=0,1,2,4}}")
