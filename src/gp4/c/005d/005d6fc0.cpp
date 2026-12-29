#include <gp4/gp4.h>
#include <gp4/types/Class_005fa958.h>

// Calls 0x005d6970 on this object with this routine's first stack argument and the
// dword at +0x28 as its two arguments, then sets eax's low byte to 1 (`mov al, 1`),
// leaving the upper bytes eax held on return from the callee.
// FUNCTION: GP4 0x005d6fc0
uint32_t __fastcall FUN_005d6fc0(Class_005fa958* self, void* /*edx*/, int32_t delta, int32_t /*ignored*/) {
    const uint32_t result = gp4::thiscall_<0x005d6970, uint32_t>(self, delta, self->field_28);
    return (result & 0xffffff00u) | 1u;
}
GP4_IMPL(0x005d6fc0, FUN_005d6fc0, "thiscall(ptr[0x1f60]:{0x28:i32[-100..100], 0x84:f32[-100..100], 0x88:f32[-100..100], 0x8c:f32[-100..100], 0x90:f32[-100..100], 0x120:nptr[16]:com=IDirect3DVertexBuffer8, 0x128:f32{=-1.0,0.5,1.0,10.0}, 0x12c:f32{=-1.0,0.5,1.0,10.0}, 0x130:i32{=0,1,2}, 0x134:i32{=0,1,2}, 0x138:u32{0,0xff000000,0xffffffff}, 0x13c:nptr[0x10]:f32, 0x148:u32{=0,1}, 0x1ed4:i32{=0,1}, 0x1f24:i32[-100..100], 0x1f28:i32[-100..100], 0x1f2c:f32[-100..100], 0x1f30:f32[-100..100], 0x1f34:f32[-10..10], 0x1f38:f32[-10..10], 0x1f44:i32[-50..50], 0x1f4c:i32[0..60], 0x1f50:i32{=1,2,3}}, i32[-60..60], i32) -> u32; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x009ed5b8:i32{=0,1,2,4}, 0x009ed5bc:i32{=0,1,2,4}, 0x00b2e7c0:ptr[0x300]+0x80:{0x5c:i32[2..9], 0x60:i32[2..9], 0x88:i32[2..9], 0x8c:i32[2..9], 0xb4:i32[2..9], 0xb8:i32[2..9], 0x94:ptr[0x60]:bytes, 0xc0:ptr[0x60]:bytes},0x00b471c4:ptr[0x100]:{0x10*8/4:ptr[0x40]:{0:ptr[0x40]:{0x18:u32{=0x005a8350}}, 4:u32{=1,4,5}, 8:i32[1..0x38], 0x18:u32, 0x1c:u32}}, 0x00b36aa4:u32{=0}}")
