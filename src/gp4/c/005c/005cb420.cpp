#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005cb420 { uint8_t Unknown00[0x20]; int32_t Value20Bits; };
#pragma pack(pop)

static inline float Bits_005cb420(int32_t bits) {
    union { int32_t i; float f; } u;
    u.i = bits;
    return u.f;
}

// FUNCTION: GP4 0x005cb420
uint8_t __fastcall FUN_005cb420(Unknown_005cb420* self, void* /*edx*/, int32_t threshold) {
    uint32_t status = gp4::x87::fcom(gp4::x87::ext_f32(Bits_005cb420(self->Value20Bits)),
                                     gp4::x87::ext_f32(Bits_005cb420(threshold)));
    return (status & 0x4100u) != 0u ? 1 : 0;
}
GP4_IMPL(0x005cb420, FUN_005cb420, "thiscall(ptr[0x28]:{0x20:i32{=0,1065353216,-1082130432,1073741824}}, i32{=0,1065353216,-1082130432,1073741824}) -> u8")
