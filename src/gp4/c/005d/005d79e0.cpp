#include <gp4/gp4.h>

typedef int32_t(__thiscall* Slot_0)(void* self);

// Unless the byte at 0x00b4764a is set, calls virtual method +0x64 of the object; then runs 0x005cd4d0 on the
// sub-object at +0xe0 and returns what virtual method +8 of the object at +0x120 leaves in eax.
// FUNCTION: GP4 0x005d79e0
int32_t __fastcall FUN_005d79e0(uint8_t* self, void* /*edx*/) {
    if (GP4_GLOBAL(uint8_t, 0x00b4764a) == 0) {
        const uint32_t* vptr = *(const uint32_t**)self;
        ((Slot_0)vptr[0x64 / 4])(self);
    }
    gp4::thiscall_<0x005cd4d0, void>(self + 0xe0);
    const uint32_t** sub = (const uint32_t**)(self + 0x120);
    return ((Slot_0)(*sub)[8 / 4])(sub);
}
GP4_IMPL(0x005d79e0, FUN_005d79e0, "thiscall(ptr[0x200]:{0:ptr[0x80]:{0x64:u32{=0x005cb680}}, 0xe0:nptr[16]:com=IDirect3DVertexBuffer8, 0xe4:nptr[16]:com=IDirect3DTexture8, 0xf4:u32{=0,1}, 0x100:f32, 0x104:f32, 0x108:u32{=0,1}, 0x10c:u8{=0,1}, 0x110:u32{=0}, 0x114:f32, 0x118:f32, 0x128:u8{=0,1}, 0x120:ptr[0x40]:{8:u32{=0x005cb680}}}) -> i32; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b4764a:u8{=0,1}}")
