#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005cb1a0 { uint8_t Unknown00[0x18]; int32_t Value18Bits; int32_t Value1cBits; };
#pragma pack(pop)

static inline float Bits_005cb1a0(int32_t bits) {
    union { int32_t i; float f; } u;
    u.i = bits;
    return u.f;
}

// Sets +0x18 to the argument, then to +0x1c when the argument is greater than +0x1c: fld [arg]; fcomp [this+0x1c];
// test ah,0x41.
// FUNCTION: GP4 0x005cb1a0
void __fastcall FUN_005cb1a0(Unknown_005cb1a0* self, void* /*edx*/, int32_t value) {
    uint32_t status = gp4::x87::fcom(gp4::x87::ext_f32(Bits_005cb1a0(value)),
                                     gp4::x87::ext_f32(Bits_005cb1a0(self->Value1cBits)));
    self->Value18Bits = value;
    if ((status & 0x4100u) == 0u) {
        self->Value18Bits = self->Value1cBits;
    }
}
// f32 value sets are not parsed: the i32 values are float bit patterns (0, 1.0f, -1.0f, 2.0f).
GP4_IMPL(0x005cb1a0, FUN_005cb1a0, "thiscall(ptr[0x28]:{0x1c:i32{=0,1065353216,-1082130432,1073741824}}, i32{=0,1065353216,-1082130432,1073741824}) -> void")
