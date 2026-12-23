#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa2f8.h>

// Virtual slot 17 of the class with vtable 0x005fa2f8: calls its own slot 12, looks up the font
// (family string from the style list 0x00b36ab8, key +0x394) at size 1.0, derives a text height
// (+0x168), then draws the background member +0x180 and the two bars +0xe0 and +0x120.
// FUNCTION: GP4 0x005c92f0
float __fastcall FUN_005c92f0(Class_005fa2f8* self) {
    typedef void(__fastcall * Slot)(Class_005fa2f8*);
    (*(Slot* const*)self)[0x30 / 4](self);

    void* family = gp4::thiscall_<0x005b9520, void*>((void*)0x00b36ab8, GP4_FIELD(uint32_t, self, 0x394));
    void* font = gp4::thiscall_<0x005b9740, void*>((void*)0x00b2ec28, family, 0x3f800000u);
    GP4_FIELD(void*, self, 0x16c) = font;
    float height = gp4::thiscall_<0x005cc430, float>(font);
    GP4_FIELD(float, self, 0x168) = height * GP4_GLOBAL(float, 0x00b2ec38) * GP4_FIELD(float, self, 0x398);
    gp4::thiscall_<0x0050a060, void>((void*)0x00b2ec28, GP4_FIELD(void*, self, 0x16c));

    GP4_FIELD(uint32_t, self, 0x16c) = 0;
    gp4::thiscall_<0x005d4790, void>(
        &self->member_180, 0u, 0u,
        self->field_84 + self->field_8c - GP4_FIELD(float, self, 0x3bc),
        self->field_88, GP4_FIELD(uint32_t, self, 0x3bc), self->field_90, 0u,
        GP4_FIELD(uint32_t, self, 0x378), GP4_FIELD(uint32_t, self, 0x37c), GP4_FIELD(uint32_t, self, 0x388),
        GP4_FIELD(uint32_t, self, 0x38c), GP4_FIELD(uint32_t, self, 0x170), self->field_90,
        GP4_FIELD(uint32_t, self, 0x3c0), self->field_54[0], self->field_54[0], 1u);

    gp4::thiscall_<0x005cd2c0, void>(
        &self->member_0e0, self->field_28, self->field_84, self->field_88,
        self->field_8c - GP4_FIELD(float, self, 0x3bc), self->field_90, self->field_74[0],
        GP4_FIELD(uint32_t, self, 0x368), GP4_FIELD(uint32_t, self, 0x36c), 1, 1);

    gp4::thiscall_<0x005cd2c0, void>(
        &self->member_120, self->field_28, 0u, 0u,
        self->field_8c - (GP4_FIELD(float, self, 0x3b0) + GP4_FIELD(float, self, 0x3b0)) -
            GP4_FIELD(float, self, 0x3bc),
        GP4_FIELD(uint32_t, self, 0x168), 0x66ffffffu, 0, 0, 1, 1);

    GP4_FIELD(uint8_t, self, 0x17c) = 1;
    gp4::thiscall_<0x005c9f00, void>(self);
    if (GP4_FIELD(uint8_t, self, 0x35c) != 0) {
        GP4_FIELD(uint8_t, self, 0x17d) = 1;
    }
    return gp4::thiscall_<0x005ced80, float>(self);
}
GP4_IMPL(0x005c92f0, FUN_005c92f0, "thiscall(ptr[0x3dc]:{*bytes, 0:u32{=0x005fa2f8}, 0x28:i32{=0}, 0x48:u32{=0,1,2,10}, 0x4c:u32{=0,1,2,10}, 0x54:u32{0,0xff000000,0xffffffff}, 0x64:f32{=1.0,2.0,100.0}, 0x68:f32{=1.0,2.0,100.0}, 0x6c:f32{=1.0,2.0,100.0}, 0x70:f32{=1.0,2.0,100.0}, 0x9a:u8{=0,1}, 0xa0:u32{=0}, 0xa4:u32{=0}, 0xc8:u32{=0}, 0x84:f32{=1.0,2.0,100.0}, 0x88:f32{=1.0,2.0,100.0}, 0x8c:f32{=1.0,2.0,100.0}, 0x90:f32{=1.0,2.0,100.0}, 0xe0:u32{=0}, 0x100:f32{=0.25,0.5,1.0}, 0x104:f32{=0.25,0.5,1.0}, 0x108:u32{=0}, 0x120:u32{=0}, 0x164:i32{=0}, 0x3d4:u32{=0}, 0x3d8:u32{=0}, 0x140:f32{=0.25,0.5,1.0}, 0x144:f32{=0.25,0.5,1.0}, 0x148:u32{=0}, 0x170:f32{=0.5,1.0,10.0}, 0x180:u32{=0x005fa8cc}, 0x260:u32{=0}, 0x280:f32{=0.25,0.5,1.0}, 0x284:f32{=0.25,0.5,1.0}, 0x288:u32{=0}, 0x2a0:u32{=0}, 0x2c0:f32{=0.25,0.5,1.0}, 0x2c4:f32{=0.25,0.5,1.0}, 0x2c8:u32{=0}, 0x35c:u8{=0,1}, 0x360:u32{=0}, 0x370:u32{=0}, 0x374:i32[-2..5], 0x380:u32{=0}, 0x384:i32[-2..5], 0x390:u32{=1,2}, 0x394:u32{=1,2}, 0x398:f32{=0.5,1.0}, 0x3ac:i32[0..64], 0x3bc:f32{=1.0,2.0}, 0x3c4:i32{=0}, 0x3c0:i32[-64..64]}) -> f32; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; gfields={0x009ed5b8:i32{=640,800,1024,1600}, 0x009ed5bc:i32{=480,600,768,1200}}; comfail=off")
