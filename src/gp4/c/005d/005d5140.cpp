#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005fa950 GP4_GLOBAL(double, 0x005fa950)

#pragma pack(push, 1)
struct Unknown_005d5140 {
    uint8_t Unknown00[0x8c]; float Value8c; float Value90;
    uint8_t Unknown94[0xdc]; int32_t Flag170;
    uint8_t Unknown174[0x2c]; float Value1a0; float Value1a4; float Value1a8; float Value1ac;
    float Value1b0; float Value1b4; float Value1b8; float Value1bc;
};
#pragma pack(pop)

// Splits the size (+0x8c,+0x90) minus twice the margins (+0x1a8,+0x1ac) in two parts using the ratio
// +0x1b4/+0x1b8 (clamped to 1.0); the axis order depends on +0x170.
static void Split(Unknown_005d5140* self, float* first, float* second, float a, float aMargin, float b, float bMargin) {
    using namespace gp4::x87;
    *first = narrow_f32(ext_f32(a) - (ext_f32(aMargin) + ext_f32(aMargin)));
    Ext f = ext_f32(b) - (ext_f32(bMargin) + ext_f32(bMargin));
    Ext ratio = ext_f32(self->Value1b4) / ext_f32(self->Value1b8);
    self->Value1b0 = narrow_f32(ratio);
    uint16_t sw = fcom(ratio, ext(DAT_005fa950));
    if ((sw & 0x4100) == 0) self->Value1b0 = 1.0f;
    Ext p = f * ext_f32(self->Value1b0);
    *second = narrow_f32(p);
    self->Value1bc = narrow_f32(f - p);
}

// FUNCTION: GP4 0x005d5140
void __fastcall Gadget_SplitRect(Unknown_005d5140* self) {
    if (self->Flag170 == 0) {
        Split(self, &self->Value1a0, &self->Value1a4, self->Value8c, self->Value1a8, self->Value90, self->Value1ac);
    } else {
        Split(self, &self->Value1a4, &self->Value1a0, self->Value90, self->Value1ac, self->Value8c, self->Value1a8);
    }
}
GP4_IMPL(0x005d5140, Gadget_SplitRect, "thiscall(ptr[0x1c0]:{0x8c:f32, 0x90:f32, 0x170:i32{=0,1}, 0x1a8:f32, 0x1ac:f32, 0x1b4:f32, 0x1b8:f32}) -> void")
