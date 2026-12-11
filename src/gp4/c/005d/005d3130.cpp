#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa7d4.h>

// Refreshes the widget: runs virtual slot 25 unless the global flag is set, reads two floats from the global
// object at 0x00b475c8 into +0x7c8/+0x7cc, updates the two embedded members at +0x124 and +0xe4 (0x005cd4d0)
// and calls slot 2 of the +0x1a8 member.
static float ReadGlobalFloat(uint32_t fn) {
    gp4::Regs r = {};
    r.ecx = 0x00b475c8;
    r.st_out = 1;
    gp4::call_regs(fn, r);
    return gp4::x87::narrow_f32(gp4::x87::out_st(r, 0));
}

// FUNCTION: GP4 0x005d3130
int32_t __fastcall FUN_005d3130(Class_005fa7d4* self, void* /*edx*/) {
    if (GP4_GLOBAL(uint8_t, 0x00b4764a) == 0) {
        typedef void(__fastcall * Slot)(Class_005fa7d4*, void*);
        reinterpret_cast<const Slot*>(self->vtable)[25](self, nullptr);
    }
    GP4_FIELD(float, self, 0x7c8) = ReadGlobalFloat(0x005ba0a0);
    GP4_FIELD(float, self, 0x7cc) = ReadGlobalFloat(0x005ba0b0);
    gp4::thiscall_<0x005cd4d0, int32_t>(&self->member_124);
    gp4::thiscall_<0x005cd4d0, int32_t>(&self->member_0e4);
    typedef int32_t(__fastcall * Slot)(void*, void*);
    return reinterpret_cast<const Slot*>(*reinterpret_cast<void* const* const*>(&self->member_1a8))[2](&self->member_1a8, nullptr);
}
GP4_IMPL(0x005d3130, FUN_005d3130, "thiscall(ptr[0x820]:{*bytes, 0*4/4:ptr[0x80]:{0x64:u32{=0x005cb680}}, 0xe4:nptr[16]:com=IDirect3DVertexBuffer8, 0xf8:i32{=0,1}, 0x104:f32{=0.5,2.0}, 0x108:f32{=0.5,2.0}, 0x10c:i32{=0,1}, 0x110:u8{=0,1}, 0x114:i32{=0,0,1}, 0x118:f32[-10..10], 0x11c:f32[-10..10], 0x124:nptr[16]:com=IDirect3DVertexBuffer8, 0x138:i32{=0,1}, 0x144:f32{=0.5,2.0}, 0x148:f32{=0.5,2.0}, 0x14c:i32{=0,1}, 0x150:u8{=0,1}, 0x154:i32{=0,0,1}, 0x158:f32[-10..10], 0x15c:f32[-10..10], 0x1a8:ptr[0x40]:{0x8:u32{=0x005cb680}}, 0x2a4:u32{=0}, 0x318:u32{=0}, 0x7c4:u32{=0,1}, 0x4c:u32{=0}, 0x9c:u32{=0}}) -> i32; globals=layout=d3ddev_00b2e808+viewstack_00b475c8+rscache_00b2dd20; comfail=off; gfields={0x00b4764a:u8{=0,1}}")
