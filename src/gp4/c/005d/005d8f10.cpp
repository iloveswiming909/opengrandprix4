#include <gp4/gp4.h>
#include <gp4/types/Class_005faacc.h>

#define DAT_00b304d4 GP4_ARRAY(uint8_t, 0x00b304d4)    // per element id: value changed
#define DAT_00b471c4 GP4_GLOBAL(void*, 0x00b471c4)     // element manager

// Virtual slot 25 of the image control (vtable 0x005faacc): when the image follows an element (+0x138) and that
// element (id +0x124) has changed, sets the image at +0xe0 to the element's current choice (0x005cbb50); then runs
// the base update 0x005cebf0.
// FUNCTION: GP4 0x005d8f10
void __fastcall FUN_005d8f10(Class_005faacc* self, void* /*edx*/) {
    if (GP4_FIELD(uint8_t, self, 0x138) != 0 && DAT_00b304d4[self->field_124] != 0) {
        void* element = gp4::thiscall_<0x005bcd00, void*>(DAT_00b471c4, self->field_124);
        const uint32_t imageId = gp4::thiscall_<0x005cbb50, uint32_t>(element);
        gp4::thiscall_<0x005cd650, void>(&self->member_0e0, imageId);
    }
    gp4::thiscall_<0x005cebf0, void>(self);
}
GP4_IMPL(0x005d8f10, FUN_005d8f10,
         "thiscall(ptr[0x140]:{*bytes, 0:u32{=0x005faacc}, 0x28:i32[0..3], 0x4c:u32[0..12], "
         "0x9c*13/4:nptr[0x100]:{*bytes, 4:f32{=0.0,1.5,100.0}, 8:u8{=0,1}, 0xc:f32{=0.0,-1000000000.0,1000000000.0}, "
         "0x10:u32{=0}, 0x18:u32{=0,1,2,3}, 0x1c:u32{=0,1,2}}, "
         "0xe0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0xe8*2/4:f32{=-1.0,0.5,1.0,10.0}, 0xf0:i32{=0,1}, "
         "0xf4:i32{=0,1,2}, 0xf8:u32{0,0xff000000,0xffffffff}, 0xfc:nptr[0x10]:f32, 0x100*2/4:f32{=0.25,0.5,1.0}, "
         "0x108:i32{=0,64,128,512}, 0x124:i32[1..0x38], 0x138:u8{=0,1,1,0x80}}) -> void; "
         "globals=layout=gadgets_00b3d52c+d3ddev_00b2e808+imagecache_005b7e10; comfail=off; "
         "gfields={0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4}, 8:i32[1..0x38], "
         "0x24:i32[0..7], 0x28:ptr[0x20]:{0*8/4:u32{=0,1,2,3,4}}}}, 0x00b304d4*64/1:u8{=0,1}}")
