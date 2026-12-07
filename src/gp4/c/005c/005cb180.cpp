#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005cb180 { uint8_t Unknown00[0x18]; int32_t Value18Bits; int32_t Value1cBits; };
#pragma pack(pop)

static inline float Bits_005cb180(int32_t bits) {
    union { int32_t i; float f; } u;
    u.i = bits;
    return u.f;
}

// Sets +0x1c to the argument, then to +0x18 when +0x18 is greater than the argument (a clamp from above on the
// stored limit): fld [this+0x18]; fcomp [arg]; test ah,0x41.
// FUNCTION: GP4 0x005cb180
void __fastcall FUN_005cb180(Unknown_005cb180* self, void* /*edx*/, int32_t value) {
    uint32_t status = gp4::x87::fcom(gp4::x87::ext_f32(Bits_005cb180(self->Value18Bits)),
                                     gp4::x87::ext_f32(Bits_005cb180(value)));
    self->Value1cBits = value;
    if ((status & 0x4100u) == 0u) {
        self->Value1cBits = self->Value18Bits;
    }
}
// f32 value sets are not parsed: the i32 values are float bit patterns (0, 1.0f, -1.0f, 2.0f).
GP4_IMPL(0x005cb180, FUN_005cb180, "thiscall(ptr[0x28]:{0x18:i32{=0,1065353216,-1082130432,1073741824}}, i32{=0,1065353216,-1082130432,1073741824}) -> void")
