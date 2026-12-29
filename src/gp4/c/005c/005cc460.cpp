#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>
#include <gp4/types/FontManager.h>
#include <string.h>

using gp4::x87::ext_i32;
using gp4::x87::narrow_f32;

typedef int32_t(__stdcall* MessageBoxA_t)(void* window, const char* text, const char* caption, uint32_t type);
typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

#pragma pack(push, 1)
// The five floats of a FontGlyph as the loader fills them.
struct GlyphMetrics_005cc460 {
    float Left00;        // texture coordinates of the glyph's top left corner
    float Top04;
    float Unknown08;
    float Width0c;       // width in texture coordinates
    float Advance10;     // width as a part of the screen width
};
#pragma pack(pop)

static_assert(sizeof(GlyphMetrics_005cc460) == sizeof(FontGlyph), "glyph record size");

#define g_nScreenWidth GP4_GLOBAL(int32_t, 0x009ed5b8)
#define g_nScreenHeight GP4_GLOBAL(int32_t, 0x009ed5bc)
#define DAT_005fa6a0 GP4_GLOBAL(double, 0x005fa6a0)
#define DAT_00b2e590 GP4_GLOBAL(uint32_t, 0x00b2e590)  // texture format of the menu fonts

static __forceinline void Read(void* dest, int32_t size, int32_t stream) {
    gp4::cdecl_<0x005c2890, uint32_t>(dest, size, 1, stream);  // Stream_ReadBuffer
}

// Loads a ".gpf" font file: glyph count, row height, texture width and height, one (character, width) pair
// per glyph, then one alpha byte per texel. The glyphs are laid out in rows from left to right; glyph 0 is a
// copy of glyph 2, and the characters 8 and 12 get the glyphs 3 and 4. The texture is A4R4G4B4 or 32 bits.
// FUNCTION: GP4 0x005cc460
void __fastcall Font_Create(FontNode* self, void* /*edx*/, const char* path) {
    self->texture = nullptr;
    const int32_t stream = gp4::cdecl_<0x005c27a0, int32_t>(path, GP4_ARRAY(const char, 0x0063ea60));
    if (stream == 0) {
        char message[0x200];
        gp4::cdecl_<0x005db088, int32_t>(static_cast<char*>(message), GP4_ARRAY(const char, 0x009ed97c), path);
        GP4_IAT(MessageBoxA_t, 0x5f02e4)(nullptr, message, GP4_ARRAY(const char, 0x0066d070), 0);
        return;
    }

    int32_t glyphCount;
    int16_t rowHeight;
    int32_t width;
    int32_t height;
    Read(&glyphCount, 4, stream);
    Read(&rowHeight, 2, stream);
    Read(&width, 4, stream);
    Read(&height, 4, stream);

    const gp4::x87::Ext row = ext_i32(rowHeight);
    self->height = narrow_f32(row / ext_i32(g_nScreenHeight));
    float* const heights = &self->height;
    heights[1] = narrow_f32(row / ext_i32(height));
    heights[2] = narrow_f32(gp4::x87::ext_f32(self->height) * gp4::x87::ext(DAT_005fa6a0));

    GlyphMetrics_005cc460* const glyphs = reinterpret_cast<GlyphMetrics_005cc460*>(self->glyphs);
    const int32_t end = static_cast<int32_t>(static_cast<uint32_t>(glyphCount) + 1u);
    int16_t x = 0;
    int16_t y = 0;
    for (int16_t i = 1; i < end; i++) {
        uint16_t character;
        int16_t glyphWidth;
        Read(&character, 2, stream);
        Read(&glyphWidth, 2, stream);
        if (glyphWidth + x > static_cast<int16_t>(width)) {
            y = static_cast<int16_t>(y + rowHeight);
            x = 0;
        }
        GlyphMetrics_005cc460* glyph = &glyphs[i];
        glyph->Left00 = narrow_f32(ext_i32(x) / ext_i32(width));
        glyph->Top04 = narrow_f32(ext_i32(y) / ext_i32(height));
        glyph->Advance10 = narrow_f32(ext_i32(glyphWidth) / ext_i32(g_nScreenWidth));
        glyph->Width0c = narrow_f32(ext_i32(glyphWidth) / ext_i32(width));
        self->glyphIndex[character] = i;
        x = static_cast<int16_t>(x + glyphWidth);
    }

    uint32_t* const first = reinterpret_cast<uint32_t*>(&glyphs[0]);
    const uint32_t* const third = reinterpret_cast<const uint32_t*>(&glyphs[2]);
    first[0] = third[0];
    first[1] = third[1];
    first[4] = third[4];
    first[3] = third[3];
    self->glyphIndex[8] = 3;
    self->glyphIndex[12] = 4;

    const OutputDebugStringA_t debugString = GP4_IAT(OutputDebugStringA_t, 0x5f0290);
    if (GP4_D3D_DEVICE->CreateTexture(width, height, 1, 0, DAT_00b2e590, 1, &self->texture) < 0) {
        debugString(GP4_ARRAY(const char, 0x009ed9e8));  // "ERROR:Font..."
    }
    if (self->texture != nullptr) {
        debugString(GP4_ARRAY(const char, 0x009ed99c));  // "Font Created!"
        D3DLOCKED_RECT locked;
        self->texture->LockRect(0, &locked, nullptr, 0);
        uint8_t* line = static_cast<uint8_t*>(locked.pBits);
        if (DAT_00b2e590 == 0x1a) {  // D3DFMT_A4R4G4B4
            for (int16_t v = 0; v < height; v++) {
                uint8_t* texel = line;
                for (int16_t u = 0; u < width; u++) {
                    uint8_t alpha;
                    Read(&alpha, 1, stream);
                    texel[1] = alpha & 0xf0;
                    texel += 2;
                }
                if (v != height - 1) {
                    line += locked.Pitch;
                }
            }
        } else {
            for (int16_t v = 0; v < height; v++) {
                uint8_t* texel = line;
                for (int16_t u = 0; u < width; u++) {
                    Read(texel + 3, 1, stream);
                    texel += 4;
                }
                line += locked.Pitch;
            }
        }
        self->texture->UnlockRect(0);
        strcpy(self->key, path);
    }
    gp4::cdecl_<0x005c2940, int32_t>(stream);
}
// A path starting with Z is an empty file, so its open fails.
GP4_IMPL(0x005cc460, Font_Create,
    "thiscall(ptr[0x21800]:bytes, ptr[0x20]:{0:u8{=0x41,0x42,0x43,0x5a}, 1*3/1:u8{=0x61,0x62}, 4:u8{=0,0x2e}, 5:u8{=0x67}}) -> void; "
    "globals=layout=d3ddev_00b2e808; comfail=off:IDirect3DTexture8::LockRect; "
    "gfields={0x00b2e590:u32{=0x1a,0x15}, 0x009ed5b8:i32{=512,640,800}, 0x009ed5bc:i32{=384,480,600}}; "
    "files={Z*!:empty, *!:buf[0x80]:{0:u32[0..4], 4:u16[1..9], 6:u32{=0,1,2,4,8}, 0xa:u32{=0,1,2,4,8}, "
    "0xe*4/4:u16, 0x10*4/4:u16{=1,2,3,4,0xfffe}, 0x1e*98/1:u8}}")
