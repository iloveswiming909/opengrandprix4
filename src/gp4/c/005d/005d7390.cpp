#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa9d4.h>

#define g_005fa124 GP4_GLOBAL(float, 0x005fa124)
#define g_00b471c4 GP4_GLOBAL(void*, 0x00b471c4)

typedef void(__fastcall* NoArgSlot)(void*, void*);
typedef void(__fastcall* BoolSlot)(void*, void*, uint8_t*);
typedef void(__fastcall* IntSlot)(void*, void*, int32_t*);

static uint32_t Bits(const float& value) { return *reinterpret_cast<const uint32_t*>(&value); }

// Draws the element's text through the embedded gadget at +0x120 (0x005bd760) with the given left edge,
// width and alignment style.
template <class X, class W>
static void DrawText(Class_005fa9d4* self, X left, W width, uint32_t style) {
    uint32_t colour = self->field_74[0];
    gp4::thiscall_<0x005bd760, int32_t>(&self->member_120, 0, 0, left, Bits(self->field_88), width,
        Bits(self->field_90), self->field_71c, Bits(self->field_70c), GP4_FIELD(uint32_t, self, 0x704),
        colour, colour, colour, style, 0, 0, 2, 0);
}

// Draws the element's picture through the embedded sprite at +0xe0 (0x005cd2c0).
static void DrawPicture(Class_005fa9d4* self) {
    gp4::thiscall_<0x005cd2c0, int32_t>(&self->member_0e0, 0, Bits(self->field_84), Bits(self->field_88),
        Bits(self->field_8c), Bits(self->field_90), self->field_74[1], self->field_724, self->field_72c, 1, 1);
}

// Text to the right of the picture, then (mode 1) text to the left of it, measured with 0x005be2e0.
static void DrawBoth(Class_005fa9d4* self) {
    DrawPicture(self);
    float right = gp4::x87::narrow_f32(gp4::x87::ext_f32(self->field_84) + gp4::x87::ext_f32(self->field_8c) +
                                       gp4::x87::ext_f32(g_005fa124));
    DrawText(self, right, 0x3f000000u, 0x21);
    float& textWidth = GP4_FIELD(float, self, 0x714);
    textWidth = gp4::thiscall_<0x005be2e0, float>(&self->member_120);
    if (GP4_FIELD(int32_t, self, 0x734) == 1) {
        void* gadget = &self->member_120;
        (*reinterpret_cast<NoArgSlot**>(gadget))[0x1c / 4](gadget, 0);
        float width = gp4::x87::narrow_f32(gp4::x87::ext_f32(textWidth) + gp4::x87::ext_f32(g_005fa124));
        float left = gp4::x87::narrow_f32(gp4::x87::ext_f32(self->field_84) - gp4::x87::ext_f32(width));
        DrawText(self, left, width, 0x21);
    }
}

static void Animate(Class_005fa9d4* self, bool matches) {
    if (matches) {
        void* anim = reinterpret_cast<void*>(self->field_9c[8]);
        if (anim != 0) {
            gp4::thiscall_<0x005c3aa0, int32_t>(anim, self, 1);
            self->field_40 = 1;
        }
    } else {
        void* anim = reinterpret_cast<void*>(self->field_9c[9]);
        if (anim != 0) {
            gp4::thiscall_<0x005c3aa0, int32_t>(anim, self, 1);
            self->field_40 = 0;
        }
    }
}

// Vtable slot 17 of Class_005fa9d4: lays out the element by its kind (+0x710): 5 text and picture,
// 6 and 7 picture with text (placement by +0x734), then for 6 and 7 compares the linked value object
// (+0x738) to pick an animation. Ends with the base slot 0x005ced80, whose st0 result it returns.
// FUNCTION: GP4 0x005d7390
double __fastcall FUN_005d7390(Class_005fa9d4* self) {
    if (self->field_9a == 0) {
        self->field_4c = self->field_48;
    }
    GP4_FIELD(uint32_t, self, 0x714) = 0;
    switch (self->field_710) {
    case 5:
        DrawText(self, Bits(self->field_84), Bits(self->field_8c), GP4_FIELD(uint32_t, self, 0x730));
        DrawPicture(self);
        break;
    case 6:
        self->field_3c = 1;
        if (GP4_FIELD(int32_t, self, 0x734) == 2) {
            DrawPicture(self);
            DrawText(self, Bits(self->field_84), Bits(self->field_8c), GP4_FIELD(uint32_t, self, 0x730));
        } else {
            DrawBoth(self);
        }
        if (self->field_738 != 0) {
            void* value = gp4::thiscall_<0x005bcd00, void*>(g_00b471c4, self->field_738);
            int32_t current;
            (*reinterpret_cast<IntSlot**>(value))[0x44 / 4](value, 0, &current);
            Animate(self, current == GP4_FIELD(int32_t, self, 0x73c));
        }
        break;
    case 7:
        self->field_3c = 1;
        if (GP4_FIELD(int32_t, self, 0x734) == 2) {
            DrawPicture(self);
            DrawText(self, Bits(self->field_84), Bits(self->field_8c), GP4_FIELD(uint32_t, self, 0x730));
        } else {
            DrawBoth(self);
        }
        if (self->field_738 != 0) {
            void* value = gp4::thiscall_<0x005bcd00, void*>(g_00b471c4, self->field_738);
            uint8_t current;
            (*reinterpret_cast<BoolSlot**>(value))[0x3c / 4](value, 0, &current);
            Animate(self, current == 1);
        }
        break;
    }
    return gp4::thiscall_<0x005ced80, double>(self);
}
#define ANIM_ "nptr[0x20]:{4:f32{=0,1.0}, 8:u8{=0,1}, 0xc:f32{=0,1000000000.0}, 0x10:u32{=0}, 0x1c:u32{=0,1,2}}"
#define VALUE_ "ptr[0x80]:{0:ptr[0x50]:{0x3c:u32{=0x005cbd80}, 0x44:u32{=0x005cbd00}}, 0x18:u8{=0,1,2}, 0x24:i32{=0,1,2}}"
#define S_ "ptr[0x744]:{*bytes, 0x3c:u32, 0x40:u32, 0x48:u32{=0,2,10}, 0x4c:u32{=0,2,10}, 0x74:u32, 0x78:u32{0,0xff000000,0xffffffff}, 0x84:f32{=0,10.5,-3.0,100.0}, 0x88:f32{=0,7.25,50.0}, 0x8c:f32{=1.0,20.0}, 0x90:f32{=1.0,30.0}, 0x9a:u8{=0,1}, 0xa0:" ANIM_ ", 0xa4:" ANIM_ ", 0xbc:" ANIM_ ", 0xc0:" ANIM_ ", 0xc8:" ANIM_ ", 0xe0:nptr[16]:com=IDirect3DVertexBuffer8, 0x100:f32{=1.0,0.5}, 0x104:f32{=1.0,2.0}, 0x108:i32{=0}, 0x120:u32{=0x005fa138}, 0x148:i32[0..3], 0x1ba:u8{=0,1}, 0x168:u32{=0,2,10}, 0x16c:u32{=0,2,10}, 0x1c0:u32{=0}, 0x1c4:u32{=0}, 0x1e8:u32{=0}, 0x260:u32{=0,0x10000,1}, 0x214:nptr[16]:com=IDirect3DVertexBuffer8, 0x21c:u32{=0}, 0x270:u32{=0}, 0x274:u32{=0}, 0x27c:u8{=0}, 0x290:u32{=0}, 0x284:f32, 0x298:i32[0..3], 0x2a4:f32{=1.0,0.5}, 0x2ac:i32{=1}, 0x2b0:i32[0..3], 0x2b4:i32[0..3], 0x2dc:f32, 0x6e8:u32{=0}, 0x6ec:u32{=0}, 0x6f4:u32{=0}, 0x704:i32[0..3], 0x70c:f32{=1.0,0.5}, 0x710:u32{=5,6,7,4}, 0x714:f32, 0x71c:i32{=1}, 0x724:u32{=0}, 0x72c:u32, 0x730:i32{=0,2,0x21}, 0x734:u32{=0,1,2}, 0x738:u32{=0,1,2}, 0x73c:i32{=0,1,2}}"
#define FONT_ "ptr[0x21520]:{0x21480:f32{=1.0,2.0}, 0x21490:u8{=0x46}, 0x21491:u8{=0x6f}, 0x21492:u8{=0x6e}, 0x21493:u8{=0x74}, 0x21494:u8{=0x73}, 0x21495:u8{=0x5c}, 0x21496:u8{=0x30}, 0x21497:u8{=0x2e}, 0x21498:u8{=0x67}, 0x21499:u8{=0x70}, 0x2149a:u8{=0x66}, 0x2149b:u8{=0}, 0x21510:u32[0..9], 0x21514:u32{=0}}"
#define NAME_ "ptr[0x90]:{0x80:ptr[16]:u8{=0}, 0x84:ptr[8]:{0:i32{=0}, 4:u32{=0}}, 0x88:u32{=0}}"
#define TEXT_ "ptr[0x10c]:{0:u32{=1}, 4:ptr[16]:u8{=0}, 0x108:u32{=0}}"
GP4_IMPL(0x005d7390, FUN_005d7390, "thiscall(" S_ ") -> f64; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b471c4:ptr[0x40]:{0x14:" VALUE_ ", 0x18:" VALUE_ "}, 0x00b3d52c*4/4:nptr[0x5d0]:bytes, 0x00b47664:u32{=0}, 0x00b47668:u32{=0,7}, 0x00b4766c:f32{=0,2.5}, 0x00b47630:i32{=1}, 0x00b36ab8:" TEXT_ ", 0x00b36abc:u32{=0}, 0x00b2ec28:" FONT_ ", 0x00b2ec2c:u32{=0}, 0x00b2ec30:" NAME_ ", 0x00b2ec34:u32{=0}, 0x009ed5d0:ptr[16]:u8{=0}, 0x00b36b0c*4/4:u32{=0}, 0x009ed5b8:i32{=480,600}}")
