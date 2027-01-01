#include <gp4/gp4.h>
#include <gp4/types/Class_005fa2f8.h>

// Virtual slot 9 of the list control (vtable 0x005fa2f8): sets the image id of part 0 (the background image at
// +0xe0) or of part 1 or 2 (the two images of the embedded scroll bar at +0x180, through its slots 9 and 10),
// also as the home id when keep's low byte is nonzero; then re-applies the size through the control's slot 3.
// FUNCTION: GP4 0x005ca260
int32_t __fastcall FUN_005ca260(Class_005fa2f8* self, void* /*edx*/, int32_t part, uint32_t imageId, uint32_t keep) {
    typedef int32_t(__fastcall * SetPart)(void*, void*, int32_t, uint32_t, uint32_t);
    typedef int32_t(__fastcall * SetSize)(void*, void*, uint32_t, uint32_t, uint32_t);
    if (static_cast<uint8_t>(keep) != 0) {
        switch (part) {
        case 0:
            GP4_FIELD(uint32_t, self, 0x360) = imageId;
            break;
        case 1:
            GP4_FIELD(uint32_t, self, 0x370) = imageId;
            break;
        case 2:
            GP4_FIELD(uint32_t, self, 0x380) = imageId;
            break;
        }
    }
    switch (part) {
    case 0: {
        void* image = &self->member_0e0;
        GP4_FIELD(uint32_t, self, 0x368) = imageId;
        gp4::thiscall_<0x005cd650, int32_t>(image, imageId);
        gp4::thiscall_<0x005cd6f0, int32_t>(image, GP4_FIELD(uint32_t, self, 0x36c));
        break;
    }
    case 1: {
        void* scrollBar = &self->member_180;
        GP4_FIELD(uint32_t, self, 0x378) = imageId;
        reinterpret_cast<SetPart>((*reinterpret_cast<void***>(scrollBar))[0x24 / 4])(scrollBar, 0, 0, imageId, keep);
        reinterpret_cast<SetPart>((*reinterpret_cast<void***>(scrollBar))[0x28 / 4])(
            scrollBar, 0, 0, GP4_FIELD(uint32_t, self, 0x37c), keep);
        break;
    }
    case 2: {
        void* scrollBar = &self->member_180;
        GP4_FIELD(uint32_t, self, 0x388) = imageId;
        reinterpret_cast<SetPart>((*reinterpret_cast<void***>(scrollBar))[0x24 / 4])(scrollBar, 0, 1, imageId, keep);
        reinterpret_cast<SetPart>((*reinterpret_cast<void***>(scrollBar))[0x28 / 4])(
            scrollBar, 0, 1, GP4_FIELD(uint32_t, self, 0x38c), keep);
        break;
    }
    }
    return reinterpret_cast<SetSize>((*reinterpret_cast<void***>(self))[0xc / 4])(
        self, 0, *reinterpret_cast<const uint32_t*>(&self->field_8c),
        *reinterpret_cast<const uint32_t*>(&self->field_90), keep);
}
GP4_IMPL(0x005ca260, FUN_005ca260,
         "thiscall(ptr[0x400]:{0:u32{=0x005fa2f8}, 0x7c:u32[0..3], 0x84*4/4:f32[-100..100], "
         "0xe0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0xe8*2/4:f32{=-1.0,0.5,1.0,10.0}, 0xf0:i32{=0,1}, "
         "0xf4:i32{=0,1,2}, 0xf8:u32{0,0xff000000,0xffffffff}, 0xfc:nptr[0x10]:f32, 0x100*2/4:f32{=0.25,0.5,1.0}, "
         "0x108:i32{=0,64,128,512}, "
         "0x164:i32[4..8], 0x168:f32{=1.0,16.0,2.5}, 0x170:f32{=2.0,60.0,-20.0}, 0x17c:u8{=0,1}, "
         "0x180:u32{=0x005fa8cc}, 0x204*4/4:f32[-100..100], "
         "0x260*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x268*2/4:f32{=-1.0,0.5,1.0,10.0}, 0x270:i32{=0,1}, "
         "0x274:i32{=0,1,2}, 0x278:u32{0,0xff000000,0xffffffff}, 0x27c:nptr[0x10]:f32, 0x280*2/4:f32{=0.25,0.5,1.0}, "
         "0x288:i32{=0,64,128,512}, "
         "0x2a0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x2a8*2/4:f32{=-1.0,0.5,1.0,10.0}, 0x2b0:i32{=0,1}, "
         "0x2b4:i32{=0,1,2}, 0x2b8:u32{0,0xff000000,0xffffffff}, 0x2bc:nptr[0x10]:f32, 0x2c0*2/4:f32{=0.25,0.5,1.0}, "
         "0x2c8:i32{=0,64,128,512}, "
         "0x2e0*2/4:u32{=0}, 0x2f0:i32{=0,1}, 0x2f4:f32[-100..100], 0x30c:i32{=0,1,2}, 0x314:i32{=0,1,2}, "
         "0x318*4/4:f32[-100..100], 0x328*2/4:f32{=0.5,2.0,4.0}, 0x334*3/4:f32[-100..100], "
         "0x36c:i32{=0,1,2}, 0x37c:i32{=0,1,2}, 0x38c:i32{=0,1,2}, 0x394:u32[0..3], 0x398:u32[0..3], 0x3b0:f32{=1.0,2.0}, "
         "0x3b4:f32{=0.3,2.1,5.0}, 0x3bc:f32{=1.0,4.0}, 0x3c4:i32[0..3], 0x3c8:ptr[0x40]:{0*4/4:u32[0..3]}, "
         "0x3cc:ptr[0x40]:{0*4/4:f32{=0.25,0.5}}, 0x3d0:ptr[0x40]:u8{=0,1}, 0x3d4:ptr[0x80]:u32[0..3]}, "
         "i32[0..3], i32{=0,1,2,3,4}, u32{0,1,0x100,0x101}) -> i32; "
         "globals=layout=d3ddev_00b2e808+imagecache_005b7e10; comfail=off; "
         "gfields={0x00b471c4:ptr[0x100]:{0x10*4/4:ptr[0x40]:{0x18:i32[-1..6], 0x1c:i32{=1}, 0x20:i32{=0}, 0x28:ptr[0x40]:bytes}}}")
