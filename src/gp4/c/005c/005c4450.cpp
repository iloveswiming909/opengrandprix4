#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005c4450 {
    int32_t Value00;
    int32_t Value04;
    int32_t Value08;
    int32_t Value0c;
    int32_t Value10;
    float Extent14;
    float Extent18;
    int32_t Value1c;
    int32_t Value20;
    int32_t Value24;
    uint8_t Unknown28[1];
    uint8_t Pad29[7];
    uint8_t* Pointer30;
    int32_t Value34;
    uint8_t Unknown38[4];
    int32_t Value3c;
};
#pragma pack(pop)

// Initialises a rectangle-like record from four floats (a0..a3, given as their raw bits) and two dwords: stores them
// (swapped pairwise), the spans a1-a0 and a3-a2 as floats, clears the fields and returns this.
// FUNCTION: GP4 0x005c4450
Unknown_005c4450* __fastcall FUN_005c4450(Unknown_005c4450* self, void* /*edx*/, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5) {
    using namespace gp4::x87;
    float f0 = *(float*)&a0;
    float f1 = *(float*)&a1;
    float f2 = *(float*)&a2;
    float f3 = *(float*)&a3;
    self->Extent14 = narrow_f32(ext_f32(f1) - ext_f32(f0));
    self->Value04 = a1;
    self->Value08 = a0;
    self->Value0c = a3;
    self->Value10 = a2;
    self->Extent18 = narrow_f32(ext_f32(f3) - ext_f32(f2));
    self->Value1c = a4;
    self->Value20 = a5;
    self->Value00 = 0;
    self->Value3c = 0;
    self->Value24 = -1;
    self->Pointer30 = self->Unknown28;
    self->Value34 = 0;
    self->Unknown28[0] = 0;
    return self;
}
// float arguments as i32 bit patterns (no f32 value sets in the spec parser)
GP4_IMPL(0x005c4450, FUN_005c4450, "thiscall(ptr[0x40]:bytes, i32{=0,1065353216,-1082130432,1073741824,2139095040}, i32{=0,1065353216,-1082130432,1073741824,2139095040}, i32{=0,1065353216,-1082130432,1073741824}, i32{=0,1065353216,-1082130432,1073741824}, i32, i32) -> u32")
