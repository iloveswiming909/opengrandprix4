#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct TextPart_005d0540 {
    uint8_t Unknown00[0x5e0];
};
// The 0x1da8-byte label wheel built by 0x005cf850.
struct Object_005d0540 {
    int32_t Field00;
    int32_t Index04;
    int32_t Index08;
    int32_t Index0c;
    int32_t Index10;
    int32_t Index14;
    uint16_t* Glyphs18;
    float Field1c;
    float Field20;
    TextPart_005d0540 Part24;
    TextPart_005d0540 Part604;
    TextPart_005d0540 Partbe4;
    TextPart_005d0540 Part11c4;
    TextPart_005d0540 Part17a4;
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

typedef void(__fastcall* NoArgSlot)(void*);

static void Reset(TextPart_005d0540* part) {
    (*reinterpret_cast<NoArgSlot**>(part))[0x1c / 4](part);
}

static int32_t Draw(TextPart_005d0540* part, float px, float py, float a1, uint32_t a2, float a3,
                    uint32_t color, uint16_t* text) {
    return gp4::thiscall_<0x005bd760, int32_t>(part, 0, 0, px, py, 0x3dcccccdu, a1, a2, a3, 0, color, color,
                                               color, 2, 0, text, 2, 0);
}

// Steps the label wheel on by one entry (the index wraps) and redraws its five labels.
// FUNCTION: GP4 0x005d0540
int32_t __fastcall FUN_005d0540(Object_005d0540* self) {
    using namespace gp4::x87;
    uint16_t text[2];
    text[1] = 0;
    Reset(&self->Part24);
    Reset(&self->Partbe4);
    Reset(&self->Part604);
    Reset(&self->Part17a4);
    Reset(&self->Part11c4);

    self->Index04++;
    if (self->Index04 >= self->Field00) {
        self->Index04 = 0;
    }
    self->Index08 = self->Index04 - 1;
    self->Index0c = self->Index04 + 1;
    if (self->Index04 - 1 < 0) {
        self->Index08 = self->Field00 - 1;
    }
    if (self->Index04 + 1 >= self->Field00) {
        self->Index0c = 0;
    }
    int32_t before = self->Index08 - 1;
    self->Index10 = before;
    int32_t after = self->Index0c + 1;
    self->Index14 = after;
    if (before < 0) {
        self->Index10 = self->Field00 - 1;
    }
    if (after >= self->Field00) {
        self->Index14 = 0;
    }

    const uint32_t glyphArg = (static_cast<uint32_t>(self->Index10) & 0xffff0000u) |
                              self->Glyphs18[self->Index04];
    const double width = gp4::thiscall_<0x005cc3c0, double>(self->Font1d98, glyphArg);
    const Ext top = ext_f32(GP4_GLOBAL(float, 0x005fa74c)) -
                    ext(width) * ext_f32(GP4_GLOBAL(float, 0x005fa0cc));
    self->Field1c = narrow_f32(top);

    text[0] = self->Glyphs18[self->Index04];
    Draw(&self->Part24, narrow_f32(ext_f32(self->X1d84) - top), self->Y1d88, self->Field1d8c,
         self->Field1d94, self->Field1d90, self->Color1d9c, text);

    text[0] = self->Glyphs18[self->Index08];
    Draw(&self->Partbe4, narrow_f32(ext_f32(self->X1d84) - ext_f32(self->Field20)),
         narrow_f32(ext_f32(self->Y1d88) -
                    ext_f32(self->Field1d8c) * ext_f32(GP4_GLOBAL(float, 0x005fa748))),
         self->Field1d8c, self->Field1d94,
         narrow_f32(ext_f32(self->Field1d90) * ext_f32(GP4_GLOBAL(float, 0x005fa748))), self->Color1da0,
         text);

    text[0] = self->Glyphs18[self->Index0c];
    Draw(&self->Part604, narrow_f32(ext_f32(self->X1d84) - ext_f32(self->Field20)),
         narrow_f32(ext_f32(self->Field1d8c) + ext_f32(self->Y1d88)), self->Field1d8c, self->Field1d94,
         narrow_f32(ext_f32(self->Field1d90) * ext_f32(GP4_GLOBAL(float, 0x005fa748))), self->Color1da0,
         text);

    text[0] = self->Glyphs18[self->Index10];
    Draw(&self->Part17a4, narrow_f32(ext_f32(self->X1d84) - ext_f32(self->Field20)),
         narrow_f32((ext_f32(self->Y1d88) -
                     ext_f32(self->Field1d8c) * ext_f32(GP4_GLOBAL(float, 0x005fa748))) -
                    ext_f32(self->Field1d8c) * ext_f32(GP4_GLOBAL(float, 0x005fa740))),
         self->Field1d8c, self->Field1d94,
         narrow_f32(ext_f32(self->Field1d90) * ext_f32(GP4_GLOBAL(float, 0x005fa744))), self->Color1da4,
         text);

    text[0] = self->Glyphs18[self->Index14];
    return Draw(&self->Part11c4, narrow_f32(ext_f32(self->X1d84) - ext_f32(self->Field20)),
                narrow_f32(ext_f32(self->Field1d8c) * ext_f32(GP4_GLOBAL(float, 0x005fa748)) +
                           ext_f32(self->Field1d8c) + ext_f32(self->Y1d88)),
                self->Field1d8c, self->Field1d94,
                narrow_f32(ext_f32(self->Field1d90) * ext_f32(GP4_GLOBAL(float, 0x005fa744))),
                self->Color1da4, text);
}
GP4_IMPL(0x005d0540, FUN_005d0540, "thiscall(ptr[0x1da8]:layout=labelwheel_005d0200) -> i32; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off; gfields={0x00b47664:u32{=0}, 0x00b47668:u32{=0,7}, 0x00b4766c:f32{=0,2.5}, 0x00b47630:i32{=1,2}, 0x00b36b0c*4/4:u32{=0}, 0x009ed5d0:ptr[16]:u8{=0}, 0x009ed5b8:i32{=480,600}}")
