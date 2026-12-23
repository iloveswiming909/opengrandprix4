#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct TextPart_005cf850 {
    uint8_t Unknown00[0x5e0];
};
struct Object_005cf850 {
    int32_t Field00;
    int32_t Index04;
    int32_t Index08;
    int32_t Index0c;
    int32_t Index10;
    int32_t Index14;
    uint16_t* Glyphs18;
    float Field1c;
    float Field20;
    TextPart_005cf850 Part24;
    TextPart_005cf850 Part604;
    TextPart_005cf850 Partbe4;
    TextPart_005cf850 Part11c4;
    TextPart_005cf850 Part17a4;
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

static uint32_t Ftol(gp4::x87::Ext v) {
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return c.eax;
}

static void Setup(TextPart_005cf850* part, float px, float py, float a1, uint32_t a2, float a3,
                  uint32_t color, uint16_t* text) {
    gp4::thiscall_<0x005bd760, int>(part, 0, 0, px, py, 0x3dcccccdu, a1, a2, a3, 0, color, color, color,
                                    2, 0, text, 2, 0);
}

// FUNCTION: GP4 0x005cf850
Object_005cf850* __fastcall FUN_005cf850(Object_005cf850* self, void* /*edx*/, float a1, uint32_t a2,
                                         float a3, uint32_t color, void* font) {
    gp4::thiscall_<0x005bd350, int>(&self->Part24);
    gp4::thiscall_<0x005bd350, int>(&self->Part604);
    gp4::thiscall_<0x005bd350, int>(&self->Partbe4);
    gp4::thiscall_<0x005bd350, int>(&self->Part11c4);
    gp4::thiscall_<0x005bd350, int>(&self->Part17a4);

    uint16_t text[2];
    text[1] = 0;
    self->X1d84 = 0.0f;
    self->Y1d88 = 0.0f;
    self->Field1d8c = a1;
    const uint32_t alpha = color & 0xff000000;
    self->Field1d90 = a3;
    self->Field1d94 = a2;
    self->Color1d9c = color;
    self->Font1d98 = font;
    self->Field00 = 0x26;
    const gp4::x87::Ext alphaExt = gp4::x87::ext_i64(static_cast<int64_t>(static_cast<uint64_t>(alpha)));
    const uint32_t t1 = Ftol(alphaExt * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa750)));
    self->Color1da0 = ((t1 ^ color) & 0xffffff) ^ t1;
    const uint32_t t2 = Ftol(alphaExt * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa0cc)));
    self->Index10 = 0x24;
    self->Index08 = 0x25;
    self->Index04 = 0;
    self->Color1da4 = ((t2 ^ color) & 0xffffff) ^ t2;
    self->Index0c = 1;
    self->Index14 = 2;
    self->Glyphs18 = gp4::cdecl_<0x00446a40, uint16_t*>(0x4cu);

    self->Glyphs18[0] = 0xc;
    self->Glyphs18[1] = 'a';
    self->Glyphs18[2] = 'b';
    self->Glyphs18[3] = 'c';
    self->Glyphs18[4] = 'd';
    self->Glyphs18[5] = 'e';
    self->Glyphs18[6] = 'f';
    self->Glyphs18[7] = 'g';
    self->Glyphs18[8] = 'h';
    self->Glyphs18[9] = 'i';
    self->Glyphs18[10] = 'j';
    self->Glyphs18[11] = 'k';
    self->Glyphs18[12] = 'l';
    self->Glyphs18[13] = 'm';
    self->Glyphs18[14] = 'n';
    self->Glyphs18[15] = 'o';
    self->Glyphs18[16] = 'p';
    self->Glyphs18[17] = 'q';
    self->Glyphs18[18] = 'r';
    self->Glyphs18[19] = 's';
    self->Glyphs18[20] = 't';
    self->Glyphs18[21] = 'u';
    self->Glyphs18[22] = 'v';
    self->Glyphs18[23] = 'w';
    self->Glyphs18[24] = 'x';
    self->Glyphs18[25] = 'y';
    self->Glyphs18[26] = 'z';
    self->Glyphs18[27] = '0';
    self->Glyphs18[28] = '1';
    self->Glyphs18[29] = '2';
    self->Glyphs18[30] = '3';
    self->Glyphs18[31] = '4';
    self->Glyphs18[32] = '5';
    self->Glyphs18[33] = '6';
    self->Glyphs18[34] = '7';
    self->Glyphs18[35] = '8';
    self->Glyphs18[36] = '9';
    self->Glyphs18[37] = 8;

    const uint32_t glyphArg = (reinterpret_cast<uint32_t>(self->Glyphs18) & 0xffff0000u) |
                              self->Glyphs18[self->Index04];
    const double width = gp4::thiscall_<0x005cc3c0, double>(font, glyphArg);
    const gp4::x87::Ext top = gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa74c)) -
                              gp4::x87::ext(width) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa0cc));
    self->Field1c = gp4::x87::narrow_f32(top);
    self->Field20 = gp4::x87::narrow_f32(top);

    text[0] = self->Glyphs18[self->Index04];
    Setup(&self->Part24, gp4::x87::narrow_f32(gp4::x87::ext_f32(self->X1d84) - top), self->Y1d88, a1, a2, a3,
          color, text);

    const float a3k = gp4::x87::narrow_f32(gp4::x87::ext_f32(a3) *
                                           gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa748)));
    const float a1k = gp4::x87::narrow_f32(gp4::x87::ext_f32(a1) *
                                           gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa748)));
    text[0] = self->Glyphs18[self->Index08];
    Setup(&self->Partbe4,
          gp4::x87::narrow_f32(gp4::x87::ext_f32(self->X1d84) - gp4::x87::ext_f32(self->Field1c)),
          gp4::x87::narrow_f32(gp4::x87::ext_f32(self->Y1d88) - gp4::x87::ext_f32(a1k)), a1, a2, a3k,
          self->Color1da0, text);

    text[0] = self->Glyphs18[self->Index0c];
    Setup(&self->Part604,
          gp4::x87::narrow_f32(gp4::x87::ext_f32(self->X1d84) - gp4::x87::ext_f32(self->Field1c)),
          gp4::x87::narrow_f32(gp4::x87::ext_f32(a1) + gp4::x87::ext_f32(self->Y1d88)), a1, a2, a3k,
          self->Color1da0, text);

    const float a3s = gp4::x87::narrow_f32(gp4::x87::ext_f32(a3) *
                                           gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa744)));
    text[0] = self->Glyphs18[self->Index10];
    Setup(&self->Part17a4,
          gp4::x87::narrow_f32(gp4::x87::ext_f32(self->X1d84) - gp4::x87::ext_f32(self->Field1c)),
          gp4::x87::narrow_f32((gp4::x87::ext_f32(self->Y1d88) - gp4::x87::ext_f32(a1k)) -
                               gp4::x87::ext_f32(a1) *
                                   gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa740))),
          a1, a2, a3s, self->Color1da4, text);

    text[0] = self->Glyphs18[self->Index14];
    Setup(&self->Part11c4,
          gp4::x87::narrow_f32(gp4::x87::ext_f32(self->X1d84) - gp4::x87::ext_f32(self->Field1c)),
          gp4::x87::narrow_f32(gp4::x87::ext_f32(a1k) + gp4::x87::ext_f32(self->Y1d88) +
                               gp4::x87::ext_f32(a1)),
          a1, a2, a3s, self->Color1da4, text);
    return self;
}
GP4_IMPL(0x005cf850, FUN_005cf850, "thiscall(ptr[0x1da8]:bytes, f32{=1.0,7.25,16.0,30.0}, i32{=1,2}, f32{=0.0,1.0,10.5,40.0}, u32, ptr[0x2151c]:layout=fontnode_hit_00b2ec28) -> u32; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off; gfields={0x00b47630:i32{=1,2}, 0x00b36b0c*4/4:u32{=0}, 0x009ed5d0:ptr[16]:u8{=0}, 0x009ed5b8:i32{=480,600}}")
