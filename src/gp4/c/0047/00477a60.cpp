#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_00477a60_Font { uint8_t Unknown00[0x24]; float Scale24; float Scale28; };
struct Unknown_00477a60 { Unknown_00477a60_Font* Fonts[4]; };
#pragma pack(pop)

// Text extent from the font in slot `font`, then divided by the font's scale values at +0x28 and +0x24.
// FUNCTION: GP4 0x00477a60
int __fastcall CGP4FontMgr_GetTextExtentNormalized(Unknown_00477a60* self, void* /*edx*/, int text, int font,
                                                   float* width, float* height) {
    int result = gp4::thiscall_<0x00472ee0, int>(self->Fonts[font], text, width, height);
    *width = (float)(*width / self->Fonts[font]->Scale28);
    *height = (float)(*height / self->Fonts[font]->Scale24);
    return result;
}
GP4_IMPL(0x00477a60, CGP4FontMgr_GetTextExtentNormalized, "thiscall(ptr[0x10]:{0*3/4:ptr[0x470]:{0x24:f32{=1.0,3.0,640.0,0.3}, 0x28:f32{=1.0,7.0,480.0,0.1}, 0x68*0x101/4:nptr[0x20]:f32[-100..100]}}, nptr[0x20]:u16[0..0x101], i32{=0,1,2}, ptr[8]:f32[-100..100], ptr[8]:f32[-100..100]) -> i32")
