#include <gp4/gp4.h>
#include <gp4/x87.h>

static __forceinline uint32_t Bits(float f) { return *reinterpret_cast<uint32_t*>(&f); }

// Callers read edx as the callees leave it, so this is written with the registers visible.
// FUNCTION: GP4 0x005c6f50
void __cdecl FUN_005c6f50(gp4::Regs* r) {
    using namespace gp4::x87;
    uint8_t* const self = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->ecx));
    uint32_t* const controls = GP4_ARRAY(uint32_t, 0x00b3d52c);
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    if (*reinterpret_cast<int32_t*>(self + 0x3ac) != 0) {
        const Ext range = ext_f32(*reinterpret_cast<float*>(self + 0x2ac)) - ext_f32(*reinterpret_cast<float*>(self + 0x2b0));
        const float ratio = narrow_f32(ext_f32(*reinterpret_cast<float*>(self + 0x8c)) / range);
        const uint32_t args[2] = {Bits(narrow_f32(ext_f32(ratio) * range)), Bits(ratio)};
        c.ecx = controls[*reinterpret_cast<int32_t*>(self + 0x3ac)];
        gp4::call_regs_stdcall(0x005d53e0, c, args);
        c.edx = *reinterpret_cast<uint32_t*>(self + 0x2b0);
        const uint32_t arg[1] = {c.edx};
        c.ecx = controls[*reinterpret_cast<int32_t*>(self + 0x3ac)];
        gp4::call_regs_stdcall(0x005d4f50, c, arg);
    }
    if (*reinterpret_cast<int32_t*>(self + 0x3b0) != 0) {
        const Ext range = ext_f32(*reinterpret_cast<float*>(self + 0x2b8)) - ext_f32(*reinterpret_cast<float*>(self + 0x2bc));
        const float ratio = narrow_f32(ext_f32(*reinterpret_cast<float*>(self + 0x90)) / range);
        const uint32_t args[2] = {Bits(narrow_f32(ext_f32(ratio) * range)), Bits(ratio)};
        c.ecx = controls[*reinterpret_cast<int32_t*>(self + 0x3b0)];
        gp4::call_regs_stdcall(0x005d53e0, c, args);
        const uint32_t arg[1] = {
            Bits(narrow_f32(ext_f32(GP4_GLOBAL(float, 0x005fa0d0)) - ext_f32(*reinterpret_cast<float*>(self + 0x2b8))))};
        c.edx = *reinterpret_cast<uint32_t*>(self + 0x3b0);
        c.ecx = controls[c.edx];
        gp4::call_regs_stdcall(0x005d4f50, c, arg);
    }
    r->edx = c.edx;
}
GP4_IMPL(0x005c6f50, FUN_005c6f50, "regs(ecx:ptr[0x3c0]:{*bytes, 0x8c:f32[-100..100], 0x90:f32[-100..100], 0x2ac:f32[-100..100], 0x2b0:f32[-100..100], 0x2b8:f32[-100..100], 0x2bc:f32[-100..100], 0x3ac:u32{=0,1,2}, 0x3b0:u32{=0,3}}, edx:u32) -> (edx); globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b3d52c*16/4:ptr[0x1c0]:{0x120:nptr[16]:com=IDirect3DVertexBuffer8, 0x128:f32[-100..100], 0x12c:f32[-100..100], 0x130:i32{=0,1,2}, 0x134:i32{=0,1,2}, 0x148:u32{=0,1}, 0x84:f32, 0x88:f32, 0x8c:f32, 0x90:f32, 0x170:i32{=0,1}, 0x174:f32, 0x198:f32[-100..100], 0x19c:f32[-100..100], 0x1a0:f32[-100..100], 0x1a4:f32[-100..100], 0x1a8:f32, 0x1ac:f32}, 0x00b2e7c0:ptr[0x300]+0x80:{0x5c:i32[2..9], 0x60:i32[2..9], 0x88:i32[2..9], 0x8c:i32[2..9], 0xb4:i32[2..9], 0xb8:i32[2..9], 0x94:ptr[0x60]:bytes, 0xc0:ptr[0x60]:bytes}, 0x009ed5b8:i32{=0,1,2,4}, 0x009ed5bc:i32{=0,1,2,4}}")
