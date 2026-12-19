#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

#pragma pack(push, 1)
struct Unknown_00472ee0 { uint8_t Unknown00[0x68]; uint8_t* Glyphs68[0x101]; };
#pragma pack(pop)

// Measures a zero-terminated UTF-16 string with the glyph table at +0x68: the width is the largest running
// sum of glyph widths seen, the height that of the first glyph. Returns E_FAIL (0x80004005) on null arguments.
// FUNCTION: GP4 0x00472ee0
int32_t __fastcall CGP4Font_GetTextExtent(Unknown_00472ee0* self, void* /*edx*/, const uint16_t* text, float* outWidth, float* outHeight) {
    using namespace gp4::x87;
    if (text == nullptr || outWidth == nullptr || outHeight == nullptr) return static_cast<int32_t>(0x80004005);
    uint16_t c = text[0];
    if (c > 0x100) {
        *outWidth = 0.0f;
        *outHeight = 0.0f;
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00642a6c));
        return 0;
    }
    const uint8_t* g = self->Glyphs68[c];
    if (g == nullptr) return 0;
    Ext best = ext_f32(DAT_005f0420);
    float height = narrow_f32(ext_f32(*reinterpret_cast<const float*>(g + 0x10)) - ext_f32(*reinterpret_cast<const float*>(g + 8)));
    float sum = 0.0f;
    if (c != 0) {
        do {
            c = *text++;
            const uint8_t* gc = self->Glyphs68[c];
            if (gc != nullptr) {
                Ext v = (ext_f32(*reinterpret_cast<const float*>(gc + 0xc)) - ext_f32(*reinterpret_cast<const float*>(gc + 4))) + ext_f32(sum);
                sum = narrow_f32(v);
                if ((fcom(v, best) & 0x4100) == 0) best = ext_f32(sum);
            }
        } while (*text != 0);
    }
    *outWidth = narrow_f32(best);
    *outHeight = height;
    return 0;
}
GP4_IMPL(0x00472ee0, CGP4Font_GetTextExtent, "thiscall(ptr[0x470]:{0x68*0x101/4:nptr[0x20]:f32[-100..100]}, nptr[0x20]:u16[0..0x101], nptr[8]:bytes, nptr[8]:bytes) -> i32")
