#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Object_00470fa0 {
    uint8_t Unknown00[0xd7c];
    float Value0D7C;
    float Value0D80;
};
#pragma pack(pop)

#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f06b0 GP4_GLOBAL(float, 0x005f06b0)

// fcomp; fnstsw; test ah,5; jp -> taken when both or neither of C0/C2 are set.
static bool ordered_not_less(uint16_t sw) {
    uint32_t b = (sw >> 8) & 5;
    return b == 0 || b == 5;
}

// Stores two values clamped to [lower, upper] (limits at 0x005f06b0 and 0x005f0428) at +0xd7c and +0xd80.
// FUNCTION: GP4 0x00470fa0
void __fastcall FUN_00470fa0(Object_00470fa0* self, void* /*edx*/, float a, float b) {
    using namespace gp4::x87;
    float hi = DAT_005f0428;
    float lo = DAT_005f06b0;
    if (!ordered_not_less(fcom(ext_f32(hi), ext_f32(a)))) {
        a = 1.0f;
    } else if ((fcom(ext_f32(lo), ext_f32(a)) & 0x4100) == 0) {
        a = -1.0f;
    } else if (!ordered_not_less(fcom(ext_f32(hi), ext_f32(a)))) {
        a = 1.0f;
    }
    if (!ordered_not_less(fcom(ext_f32(hi), ext_f32(b)))) {
        b = DAT_005f0428;
    } else if ((fcom(ext_f32(lo), ext_f32(b)) & 0x4100) == 0) {
        self->Value0D7C = a;
        self->Value0D80 = DAT_005f06b0;
        return;
    } else if (!ordered_not_less(fcom(ext_f32(hi), ext_f32(b)))) {
        b = DAT_005f0428;
    }
    self->Value0D80 = b;
    self->Value0D7C = a;
}
GP4_IMPL(0x00470fa0, FUN_00470fa0, "thiscall(ptr[0xd90]:bytes, f32[-3..3], f32[-3..3]) -> void")
