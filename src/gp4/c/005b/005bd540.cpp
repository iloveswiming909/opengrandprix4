#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa138.h>

#define g_005fa1b4 GP4_GLOBAL(float, 0x005fa1b4)
#define g_009ed5b8 GP4_GLOBAL(int32_t, 0x009ed5b8)
#define g_00b3d52c GP4_ARRAY(void*, 0x00b3d52c)
#define g_00b47630 GP4_GLOBAL(int32_t, 0x00b47630)
#define g_00b47664 GP4_GLOBAL(uint32_t, 0x00b47664)
#define g_00b47668 GP4_GLOBAL(uint32_t, 0x00b47668)
#define g_00b4766c GP4_GLOBAL(float, 0x00b4766c)

// Vtable slot 17 of Class_005fa138: re-lays the gadget out (0x005be970 with its rectangle,
// strings from the lists at 0x00b36ac0/0x00b36ab8, flags at +0x140), optionally builds the two
// 0x40-byte sprite objects at +0x150/+0x154 (constructor 0x005cd290, set-up 0x005cd2c0), runs
// 0x005ced80 and returns the float at +0x164.
// Blocks 0x5bd65e and 0x5bd6d3 (operator new returned null) are exempt from coverage: the null
// then reaches 0x005cd2c0 as ecx and faults there (specs/coverage_exempt.json).
// FUNCTION: GP4 0x005bd540
float __fastcall FUN_005bd540(Class_005fa138* self)
{
    GP4_FIELD(int32_t, self, 0x1a0) = 0;
    int32_t text = gp4::thiscall_<0x005b8f60, int32_t>((void*)0x00b36ac0, self->field_178);
    // +0x5c8 / +0x5cc: gadgets picked from the gadget table 0x00b3d52c by the indexes at +0x194 / +0x190
    void*& linked = GP4_FIELD(void*, self, 0x5c8);
    linked = g_00b3d52c[GP4_FIELD(int32_t, self, 0x194)];
    self->field_5cc = g_00b3d52c[GP4_FIELD(int32_t, self, 0x190)];
    int32_t first = gp4::thiscall_<0x005b9520, int32_t>((void*)0x00b36ab8, self->field_18c);
    int32_t second = gp4::thiscall_<0x005b9520, int32_t>((void*)0x00b36ab8, g_00b47630);
    int32_t layout = gp4::thiscall_<0x005be970, int32_t>(self, self->field_28,
        self->field_84, self->field_88, self->field_8c, self->field_90, first, self->field_184,
        text, self->field_74[0], self->field_74[1], GP4_FIELD(uint32_t, self, 0x17c),
        GP4_FIELD(uint32_t, self, 0x140), second);
    if (linked != 0) {
        gp4::thiscall_<0x005be2f0, void>(linked, layout, GP4_FIELD(uint32_t, self, 0x5c4));
    }
    if (GP4_FIELD(uint8_t, self, 0x15c) != 0 && GP4_FIELD(uint32_t, self, 0x5d4) != 0) {
        void* mem = gp4::cdecl_<0x00446a40, void*>(0x40);
        void* sprite = 0;
        if (mem != 0) {
            sprite = gp4::thiscall_<0x005cd290, void*>(mem);
        }
        GP4_FIELD(void*, self, 0x150) = sprite;
        float scale = gp4::thiscall_<0x005be2c0, float>(self);
        float width = gp4::x87::narrow_f32(gp4::x87::ext_f32(g_005fa1b4) / gp4::x87::ext_i32(g_009ed5b8));
        gp4::thiscall_<0x005cd2c0, int32_t>(GP4_FIELD(void*, self, 0x150), 0, self->field_84,
            self->field_88, width, scale, 0xaaffffffu, 0, 0, 1, 1);
        mem = gp4::cdecl_<0x00446a40, void*>(0x40);
        sprite = 0;
        if (mem != 0) {
            sprite = gp4::thiscall_<0x005cd290, void*>(mem);
        }
        self->field_154 = sprite;
        gp4::thiscall_<0x005cd2c0, int32_t>(sprite, 0, g_00b4766c + self->field_84,
            self->field_88, self->field_8c, self->field_90, self->field_74[3], g_00b47664,
            g_00b47668, 1, 1);
    }
    self->field_14c = 0;
    gp4::thiscall_<0x005ced80, float>(self);
    return GP4_FIELD(float, self, 0x164);
}
#define S_ "ptr[0x5e0]:{*bytes, 0x28:i32[0..3], 0x84:f32{=0,10.5,-3.0,100.0}, 0x88:f32{=0,7.25,50.0}, 0x8c:f32{=1.0,20.0}, 0x90:f32{=1.0,30.0}, 0x9a:u8{=0,1}, 0x48:u32{=0,2,10}, 0x4c:u32{=0,2,10}, 0xa0:u32{=0}, 0xa4:u32{=0}, 0xc8:u32{=0}, 0x140:u32{=0,0x10000,1}, 0x15c:u8{=0,1}, 0x164:f32, 0x178:i32[0..3], 0x184:f32{=1.0,0.5}, 0x18c:i32{=1},0x190:i32[0..3], 0x194:i32[0..3], 0x1bc:f32, 0x5d4:u32{=0,1}}"
// The text lists (0x00b36ab8, 0x00b36ac0) and the font manager (0x00b2ec28) are pinned so that
// 0x005b9740 finds an already loaded font ("Fonts\0.gpf", empty name, size key 0): the sprite
// path needs a font at +0x138 (0x005be2c0 reads it). Font loading paths stay untested.
#define FONT_ "ptr[0x21520]:{0x21480:f32{=1.0,2.0}, 0x21490:u8{=0x46}, 0x21491:u8{=0x6f}, 0x21492:u8{=0x6e}, 0x21493:u8{=0x74}, 0x21494:u8{=0x73}, 0x21495:u8{=0x5c}, 0x21496:u8{=0x30}, 0x21497:u8{=0x2e}, 0x21498:u8{=0x67}, 0x21499:u8{=0x70}, 0x2149a:u8{=0x66}, 0x2149b:u8{=0}, 0x21510:u32[0..9], 0x21514:u32{=0}}"
#define NAME_ "ptr[0x90]:{0x80:ptr[16]:u8{=0}, 0x84:ptr[8]:{0:i32{=0}, 4:u32{=0}}, 0x88:u32{=0}}"
#define TEXT_ "ptr[0x10c]:{0:u32{=1}, 4:ptr[16]:u8{=0}, 0x108:u32{=0}}"
GP4_IMPL(0x005bd540, FUN_005bd540, "thiscall(" S_ ") -> f32; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b3d52c*4/4:nptr[0x5d0]:bytes, 0x00b47664:u32{=0}, 0x00b47668:u32{=0,7}, 0x00b4766c:f32{=0,2.5}, 0x00b47630:i32{=1,2}, 0x00b36ab8:" TEXT_ ", 0x00b36abc:u32{=0}, 0x00b2ec28:" FONT_ ", 0x00b2ec2c:u32{=0}, 0x00b2ec30:" NAME_ ", 0x00b2ec34:u32{=0}, 0x009ed5d0:ptr[16]:u8{=0}, 0x00b36b0c*4/4:u32{=0}, 0x009ed5b8:i32{=480,600}}")
