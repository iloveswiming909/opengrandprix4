#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <string.h>

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f07b4 GP4_GLOBAL(float, 0x005f07b4)
#define DAT_005f08fc GP4_GLOBAL(float, 0x005f08fc)
#define DAT_00a532bc GP4_GLOBAL(uint32_t, 0x00a532bc)

#pragma pack(push, 1)
struct SpriteUv_004c01f0 { float Uv[8]; };
struct Unknown_004c01f0 {
    uint8_t Unknown00[0x68];
    float Scale68;
    uint8_t Unknown6c[0x1630 - 0x6c];
    SpriteUv_004c01f0 Digits[11];      // 0x1630
    uint8_t Unknown1790[0x18f0 - 0x1790];
    SpriteUv_004c01f0 Colon;           // 0x18f0
    uint8_t Unknown1910[0x1a30 - 0x1910];
    SpriteUv_004c01f0 CloseParen;      // 0x1a30
    SpriteUv_004c01f0 OpenParen;       // 0x1a50
    SpriteUv_004c01f0 Point;           // 0x1a70
    SpriteUv_004c01f0 Plus;            // 0x1a90
    SpriteUv_004c01f0 Minus;           // 0x1ab0
};
#pragma pack(pop)

// Draws a number string right-aligned-style: the start x is moved left by the string's width times
// the factor at 0x005f0424, then one sprite quad is appended per known character.
// Name: provisional, from gp4-decomp by deoka31.
// FUNCTION: GP4 0x004c01f0
void __fastcall HUD_DrawNumericString(Unknown_004c01f0* self, void* /*edx*/, float x, int32_t y, const char* text) {
    using namespace gp4::x87;
    Ext scale = ext_i64(static_cast<int64_t>(static_cast<uint64_t>(DAT_00a532bc)));
    Ext width = ext_f32(DAT_005f0420);
    float digitWidth = narrow_f32(ext_f32(DAT_005f07b4) * scale * ext_f32(self->Scale68));
    float otherWidth = narrow_f32(scale * ext_f32(DAT_005f08fc) * ext_f32(self->Scale68));
    for (uint32_t i = 0; i < strlen(text); ++i) {
        char c = text[i];
        if ((c >= '0' && c <= '9') || c == ' ')
            width = width + ext_f32(digitWidth);
        else
            width = width + ext_f32(otherWidth);
    }
    x = narrow_f32(ext_f32(x) - width * ext_f32(DAT_005f0424));

    for (uint32_t j = 0; j < strlen(text); ++j) {
        char c = text[j];
        const SpriteUv_004c01f0* sprite;
        if (c >= '0' && c <= '9') {
            int32_t digit = c - '0';
            if (digit > 10)
                digit = 0;
            sprite = &self->Digits[digit];
        } else if (c == '.') {
            sprite = &self->Point;
        } else if (c == ' ') {
            x = narrow_f32(ext_i64(static_cast<int64_t>(static_cast<uint64_t>(DAT_00a532bc))) * ext_f32(DAT_005f07b4)
                           + ext_f32(x));
            continue;
        } else if (c == ':') {
            sprite = &self->Colon;
        } else if (c == '(') {
            sprite = &self->OpenParen;
        } else if (c == ')') {
            sprite = &self->CloseParen;
        } else if (c == '-') {
            sprite = &self->Minus;
        } else if (c == '+') {
            sprite = &self->Plus;
        } else {
            continue;
        }
        x = gp4::thiscall_<0x004bf160, float>(self, 9, x, y, sprite, 1);
    }
}
GP4_IMPL(0x004c01f0, HUD_DrawNumericString,
         "thiscall(ptr[0x1ad8]:{0:ptr[0x2000]:{*bytes, 0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1f7c:i32{=0,1,2}, 0x1f9c:u8{=0,1,0x80}}, 0x24:i32{=0,1,2}, 0x28:i32{=0,1,2}, 0x64:ptr[0x100]:bytes, 0x68:f32{=1.0,0.7,1.25,0.1}, 0xe40:u32, 0xe44:u32, 0xe48:u32, 0x1630*296/4:f32{=0.0,1.0,0.5,0.25,0.1}}, f32{=0.0,1.5,-3.25,640.0,0.1,16777216.0}, f32{=0.0,2.5,-7.75,480.0,0.3}, ptr[0x20]:{0*12/1:u8{=0,0x30,0x39,0x35,0x31,0x20,0x2e,0x3a,0x28,0x29,0x2d,0x2b,0x41,0x2f}}) -> void; globals=fuzz:i32")
