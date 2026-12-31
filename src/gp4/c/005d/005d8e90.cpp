#include <gp4/gp4.h>
#include <gp4/types/Class_005faacc.h>

#define DAT_00b471c4 GP4_GLOBAL(void*, 0x00b471c4)     // element manager

static uint32_t Bits(const float& value) { return reinterpret_cast<const uint32_t&>(value); }

// Virtual slot 17 of the image control (vtable 0x005faacc): builds its image at +0xe0 (0x005cd2c0) from the
// rectangle, the colour and the image id at +0x124, or, when the image follows an element (+0x138), from the
// current choice of the element with that id (0x005cbb50); then runs the base set-up 0x005ced80.
// FUNCTION: GP4 0x005d8e90
double __fastcall FUN_005d8e90(Class_005faacc* self, void* /*edx*/) {
    uint32_t imageId = self->field_124;
    if (GP4_FIELD(uint8_t, self, 0x138) != 0) {
        void* element = gp4::thiscall_<0x005bcd00, void*>(DAT_00b471c4, imageId);
        imageId = gp4::thiscall_<0x005cbb50, uint32_t>(element);
    }
    gp4::thiscall_<0x005cd2c0, void>(&self->member_0e0, self->field_28, Bits(self->field_84), Bits(self->field_88),
                                     Bits(self->field_8c), Bits(self->field_90), self->field_74[0], imageId,
                                     self->field_12c, self->field_130, self->field_134);
    return gp4::thiscall_<0x005ced80, double>(self);  // leaves a float sum in st0
}
GP4_IMPL(0x005d8e90, FUN_005d8e90,
         "thiscall(ptr[0x140]:{*bytes, 0:u32{=0x005faacc}, 4:f32{=0.0,1.5,100.0}, 8:u8{=0,1}, "
         "0xc:f32{=0.0,-1000000000.0,1000000000.0}, 0x10:u32{=0}, 0x1c:u32{=0,1,2}, 0x48:u32{=0,1,2,10}, "
         "0x4c:u32{=0,1,2,10}, 0x74:u32{0,0xff000000,0xffffffff}, 0x84:f32{=0.0,0.25,10.5}, 0x88:f32{=0.25,1.5,100.0}, "
         "0x8c:f32{=0.1,0.5,1.0,10.0}, 0x90:f32{=0.25,4.0,1000.0}, 0x9a:u8{=0,1}, "
         "0xa0*2/4:nptr[0x100]:{*bytes, 8:u8{=0,1}, 0xc:f32{=0.0,-1000000000.0,1000000000.0}, 0x10:u32{=0}, 0x1c:u32{=0,1,2}}, "
         "0xc8:nptr[0x100]:{*bytes, 8:u8{=0,1}, 0xc:f32{=0.0,-1000000000.0,1000000000.0}, 0x10:u32{=0}, 0x1c:u32{=0,1,2}}, "
         "0xe0*2/4:u32{=0}, 0xe8*2/4:f32{=0.1,0.5,1.0,10.0}, 0xf0*2/4:i32{=0,1}, 0xf8:u32{0,0xff000000,0xffffffff}, "
         "0xfc:u32{=0}, 0x100*2/4:f32{=0.25,0.5,1.0}, 0x108:i32{=0}, 0x110:u32{=0,1,2,0xfffffffe}, "
         "0x124:i32{=1,2,3,4}, 0x12c:i32{=0}, 0x130:i32{=0,1}, 0x134:i32{=0,1}, 0x138:u8{=0,1,1,0x80}}) -> f64; "
         "globals=layout=d3ddev_00b2e808+imagecache_005b7e10; comfail=off; "
         "gfields={0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4}, 8:i32[1..0x38], "
         "0x24:i32[0..7], 0x28:ptr[0x20]:{0*8/4:u32{=0,1,2,3,4}}}}}")
