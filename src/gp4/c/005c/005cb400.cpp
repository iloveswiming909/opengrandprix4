#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005cb400 { uint8_t Unknown00[0x20]; int32_t Value20Bits; };
#pragma pack(pop)

static inline float Bits_005cb400(int32_t bits) {
    union { int32_t i; float f; } u;
    u.i = bits;
    return u.f;
}

// fld dword [this+0x20]; fcomp dword [arg]; fnstsw ax; test ah,1; jne -> al = 1 when C0 clear (this >= arg).
// FUNCTION: GP4 0x005cb400
uint8_t __fastcall FUN_005cb400(Unknown_005cb400* self, void* /*edx*/, int32_t threshold) {
    uint32_t status = gp4::x87::fcom(gp4::x87::ext_f32(Bits_005cb400(self->Value20Bits)),
                                     gp4::x87::ext_f32(Bits_005cb400(threshold)));
    return (status & 0x0100u) == 0u ? 1 : 0;
}
GP4_IMPL(0x005cb400, FUN_005cb400, "thiscall(ptr[0x28]:{0x20:i32{=0,1065353216,-1082130432,1073741824}}, i32{=0,1065353216,-1082130432,1073741824}) -> u8")
