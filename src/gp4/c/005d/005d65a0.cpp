#include <gp4/gp4.h>
#include <gp4/types/Class_005fa958.h>

// Slot 2 of Class_005fa958: calls virtual slot +0x64 of itself unless the global flag is set,
// then runs 0x005cd4d0 on the members at +0xe0 / +0x120 and calls slot +8 on the five embedded
// objects (member_160[0..4]); the order of the two groups depends on the flag at +0x1ed0.
// FUNCTION: GP4 0x005d65a0
void __fastcall FUN_005d65a0(Class_005fa958* self, void* /*edx*/) {
    typedef void(__fastcall* Slot)(void*, void*);
    if (GP4_GLOBAL(uint8_t, 0x00b4764a) == 0) {
        (*reinterpret_cast<Slot**>(self))[0x64 / 4](self, 0);
    }
    gp4::thiscall_<0x005cd4d0, int>(&self->member_0e0);
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    void* m160 = base + 0x160;
    void* m740 = base + 0x740;
    void* md20 = base + 0xd20;
    void* m1300 = base + 0x1300;
    void* m18e0 = base + 0x18e0;
    if (GP4_FIELD(uint32_t, self, 0x1ed0) != 0) {
        if (GP4_FIELD(uint32_t, self, 0x1f48) != 0) {
            (*reinterpret_cast<Slot**>(md20))[2](md20, 0);
            (*reinterpret_cast<Slot**>(m740))[2](m740, 0);
            (*reinterpret_cast<Slot**>(m18e0))[2](m18e0, 0);
            (*reinterpret_cast<Slot**>(m1300))[2](m1300, 0);
            (*reinterpret_cast<Slot**>(m160))[2](m160, 0);
        }
        gp4::thiscall_<0x005cd4d0, int>(&self->member_120);
        return;
    }
    gp4::thiscall_<0x005cd4d0, int>(&self->member_120);
    if (GP4_FIELD(uint32_t, self, 0x1f48) != 0) {
        (*reinterpret_cast<Slot**>(m740))[2](m740, 0);
        (*reinterpret_cast<Slot**>(md20))[2](md20, 0);
        (*reinterpret_cast<Slot**>(m18e0))[2](m18e0, 0);
        (*reinterpret_cast<Slot**>(m1300))[2](m1300, 0);
        (*reinterpret_cast<Slot**>(m160))[2](m160, 0);
    }
}
GP4_IMPL(0x005d65a0, FUN_005d65a0, "thiscall(ptr[0x1f60]:{0*4/4:ptr[0x80]:{0x64:u32{=0x005cb680}}, 0xe0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0xf4:i32{=0,1}, 0x100:f32{=0.5,2.0}, 0x104:f32{=0.5,2.0}, 0x108:i32{=0,1}, 0x10c:u8{=0,1}, 0x110:i32{=0,0,1}, 0x114:f32[-10..10], 0x118:f32[-10..10], 0x120*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x134:i32{=0,1}, 0x140:f32{=0.5,2.0}, 0x144:f32{=0.5,2.0}, 0x148:i32{=0,1}, 0x14c:u8{=0,1}, 0x150:i32{=0,0,1}, 0x154:f32[-10..10], 0x158:f32[-10..10], 0x160*4/4:ptr[0x40]:{8:u32{=0x005cb680}}, 0x740*4/4:ptr[0x40]:{8:u32{=0x005cb680}}, 0xd20*4/4:ptr[0x40]:{8:u32{=0x005cb680}}, 0x1300*4/4:ptr[0x40]:{8:u32{=0x005cb680}}, 0x18e0*4/4:ptr[0x40]:{8:u32{=0x005cb680}}, 0x1ed0:u32{=0,1}, 0x1f48:u32{=0,1}}) -> void; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b4764a:u8{=0,1}}")
