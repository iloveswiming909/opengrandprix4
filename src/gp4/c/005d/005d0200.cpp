#include <gp4/gp4.h>
#include <gp4/x87.h>

struct TextVirtual_005d0200 {
    virtual void Slot00() = 0;
    virtual void Slot04() = 0;
    virtual void Slot08() = 0;
    virtual void Slot0c() = 0;
    virtual void Slot10() = 0;
    virtual void Slot14() = 0;
    virtual void Slot18() = 0;
    virtual void Slot1c() = 0;
};

#pragma pack(push, 1)
struct TextPart_005d0200 {
    uint8_t Unknown00[0x5e0];
};
struct Object_005d0200 {
    int32_t Field00;
    int32_t Index04;
    int32_t Index08;
    int32_t Index0c;
    int32_t Index10;
    int32_t Index14;
    uint16_t* Glyphs18;
    float Field1c;
    float Field20;
    TextPart_005d0200 Part24;
    TextPart_005d0200 Part604;
    TextPart_005d0200 Partbe4;
    TextPart_005d0200 Part11c4;
    TextPart_005d0200 Part17a4;
    float X1d84;
    float Y1d88;
    float Field1d8c;
    float Field1d90;
    uint32_t Field1d94;
    void* Font1d98;
    uint32_t Color1d9c;
    uint32_t Color1da0;
    uint32_t Color1da4;
};
#pragma pack(pop)

static int32_t Setup(TextPart_005d0200* part, float px, float py, float a1, uint32_t a2, float a3,
                     uint32_t color, uint16_t* text) {
    return gp4::thiscall_<0x005bd760, int32_t>(part, 0, 0, px, py, 0x3dcccccdu, a1, a2, a3, 0, color, color,
                                               color, 2, 0, text, 2, 0);
}

static void Update(TextPart_005d0200* part) {
    reinterpret_cast<TextVirtual_005d0200*>(part)->Slot1c();
}

// Steps the list back by one entry and redraws the five visible entries.
// FUNCTION: GP4 0x005d0200
int32_t __fastcall FUN_005d0200(Object_005d0200* self, void* /*edx*/) {
    using gp4::x87::ext_f32;
    using gp4::x87::narrow_f32;
    uint16_t text[2];
    text[1] = 0;
    Update(&self->Part24);
    Update(&self->Partbe4);
    Update(&self->Part604);
    Update(&self->Part17a4);
    Update(&self->Part11c4);

    if (--self->Index04 < 0) {
        self->Index04 = self->Field00 - 1;
    }
    const int32_t index = self->Index04;
    int32_t prev = index - 1;
    int32_t next = index + 1;
    self->Index08 = prev;
    self->Index0c = next;
    if (prev < 0) {
        self->Index08 = self->Field00 - 1;
    }
    if (next >= self->Field00) {
        self->Index0c = 0;
    }
    prev = self->Index08 - 1;
    next = self->Index0c + 1;
    self->Index10 = prev;
    self->Index14 = next;
    if (prev < 0) {
        self->Index10 = self->Field00 - 1;
    }
    if (next >= self->Field00) {
        self->Index14 = 0;
    }

    const uint32_t glyphArg = (static_cast<uint32_t>(index) & 0xffff0000u) | self->Glyphs18[index];
    const double width = gp4::thiscall_<0x005cc3c0, double>(self->Font1d98, glyphArg);
    const gp4::x87::Ext top = ext_f32(GP4_GLOBAL(float, 0x005fa74c)) -
                              gp4::x87::ext(width) * ext_f32(GP4_GLOBAL(float, 0x005fa0cc));
    self->Field1c = narrow_f32(top);

    text[0] = self->Glyphs18[self->Index04];
    Setup(&self->Part24, narrow_f32(ext_f32(self->X1d84) - top), self->Y1d88, self->Field1d8c, self->Field1d94,
          self->Field1d90, self->Color1d9c, text);

    text[0] = self->Glyphs18[self->Index08];
    Setup(&self->Partbe4, narrow_f32(ext_f32(self->X1d84) - ext_f32(self->Field20)),
          narrow_f32(ext_f32(self->Y1d88) - ext_f32(self->Field1d8c) * ext_f32(GP4_GLOBAL(float, 0x005fa748))),
          self->Field1d8c, self->Field1d94,
          narrow_f32(ext_f32(self->Field1d90) * ext_f32(GP4_GLOBAL(float, 0x005fa748))), self->Color1da0, text);

    text[0] = self->Glyphs18[self->Index0c];
    Setup(&self->Part604, narrow_f32(ext_f32(self->X1d84) - ext_f32(self->Field20)),
          narrow_f32(ext_f32(self->Field1d8c) + ext_f32(self->Y1d88)), self->Field1d8c, self->Field1d94,
          narrow_f32(ext_f32(self->Field1d90) * ext_f32(GP4_GLOBAL(float, 0x005fa748))), self->Color1da0, text);

    text[0] = self->Glyphs18[self->Index10];
    Setup(&self->Part17a4, narrow_f32(ext_f32(self->X1d84) - ext_f32(self->Field20)),
          narrow_f32((ext_f32(self->Y1d88) -
                      ext_f32(self->Field1d8c) * ext_f32(GP4_GLOBAL(float, 0x005fa748))) -
                     ext_f32(self->Field1d8c) * ext_f32(GP4_GLOBAL(float, 0x005fa740))),
          self->Field1d8c, self->Field1d94,
          narrow_f32(ext_f32(self->Field1d90) * ext_f32(GP4_GLOBAL(float, 0x005fa744))), self->Color1da4, text);

    text[0] = self->Glyphs18[self->Index14];
    return Setup(&self->Part11c4, narrow_f32(ext_f32(self->X1d84) - ext_f32(self->Field20)),
                 narrow_f32(ext_f32(self->Field1d8c) * ext_f32(GP4_GLOBAL(float, 0x005fa748)) +
                            ext_f32(self->Field1d8c) + ext_f32(self->Y1d88)),
                 self->Field1d8c, self->Field1d94,
                 narrow_f32(ext_f32(self->Field1d90) * ext_f32(GP4_GLOBAL(float, 0x005fa744))), self->Color1da4,
                 text);
}
GP4_IMPL(0x005d0200, FUN_005d0200, "thiscall(ptr[0x1da8]:{0:i32[1..38], 4:i32[0..37], 0x18:ptr[0x50]:u16{=12,32,65,97,98,8}, 0x20:f32{=0.0,3.5,12.25}, 0x24*5/0x5e0:u32{=0x005fa138}, 0x1d84:f32{=0.0,100.0,320.5}, 0x1d88:f32{=0.0,77.7,240.0}, 0x1d8c:f32{=1.0,7.25,16.0,30.0}, 0x1d90:f32{=0.0,1.0,10.5,40.0}, 0x1d94:u32{=1,2}, 0x1d98:ptr[0x2151c]:layout=fontnode_hit_00b2ec28, 0x1d9c:u32, 0x1da0:u32, 0x1da4:u32}) -> i32; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off; gfields={0x00b47630:i32{=1,2}, 0x00b36b0c*4/4:u32{=0}, 0x009ed5d0:ptr[16]:u8{=0}, 0x009ed5b8:i32{=480,600}}")
