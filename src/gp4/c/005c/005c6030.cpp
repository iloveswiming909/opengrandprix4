#include <gp4/gp4.h>
#include <gp4/x87.h>

// For each of the two gadget indices (+0x3b4, +0x3b8) that is non-zero, passes (1 / value - 1) * scale to
// 0x005d6b40 on that gadget. edx comes back as the last call left it.
// FUNCTION: GP4 0x005c6030
void __cdecl FUN_005c6030(gp4::Regs* r) {
    using namespace gp4::x87;
    uint8_t* self = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->ecx));
    gp4::Regs c = *r;
    int32_t index = GP4_FIELD(int32_t, self, 0x3b4);
    if (index != 0) {
        const float value = narrow_f32((ext_f32(GP4_GLOBAL(float, 0x005fa0d0)) / ext_f32(GP4_FIELD(float, self, 0x2b4))
            - ext_f32(GP4_GLOBAL(float, 0x005fa0d0))) * ext_f32(GP4_GLOBAL(float, 0x005fa2b0)));
        c.eax = static_cast<uint32_t>(index);
        c.ecx = GP4_ARRAY(uint32_t, 0x00b3d52c)[index];
        const uint32_t args[1] = {*reinterpret_cast<const uint32_t*>(&value)};
        gp4::call_regs_stdcall(0x005d6b40, c, args);
    }
    index = GP4_FIELD(int32_t, self, 0x3b8);
    if (index != 0) {
        const float value = narrow_f32((ext_f32(GP4_GLOBAL(float, 0x005fa0d0)) / ext_f32(GP4_FIELD(float, self, 0x2c0))
            - ext_f32(GP4_GLOBAL(float, 0x005fa0d0))) * ext_f32(GP4_GLOBAL(float, 0x005fa2ac)));
        c.eax = static_cast<uint32_t>(index);
        c.ecx = GP4_ARRAY(uint32_t, 0x00b3d52c)[index];
        const uint32_t args[1] = {*reinterpret_cast<const uint32_t*>(&value)};
        gp4::call_regs_stdcall(0x005d6b40, c, args);
    }
    r->edx = c.edx;
}
GP4_IMPL(0x005c6030, FUN_005c6030, "regs(ecx:ptr[0x400]:{0x2b4:f32{=0.5,1.0,2.0,3.0}, 0x2c0:f32{=0.25,1.0,4.0,7.0}, 0x3b4:u32{=0,1,2}, 0x3b8:u32{=0,1,2}}, edx:u32) -> (edx); globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b3d52c*4/4:ptr[0x1f60]:{0x84:f32[-100..100], 0x88:f32[-100..100], 0x8c:f32[-100..100], 0x90:f32[-100..100], 0x120*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x128:f32[-100..100], 0x12c:f32[-100..100], 0x130:i32{=0,1,2}, 0x134:i32{=0,1,2}, 0x148:u32{=0,1}, 0x1ed4:i32{=0,1}, 0x1f34:f32[-10..10], 0x1f38:f32[-10..10], 0x1f44:i32[-5..100], 0x1f4c:i32[1..100]}, 0x00b2e7c0:ptr[0x300]+0x80:{0x5c:i32[2..9], 0x60:i32[2..9], 0x88:i32[2..9], 0x8c:i32[2..9], 0xb4:i32[2..9], 0xb8:i32[2..9], 0x94:ptr[0x60]:bytes, 0xc0:ptr[0x60]:bytes}, 0x009ed5b8:i32{=0,1,2,4}, 0x009ed5bc:i32{=0,1,2,4}}")
