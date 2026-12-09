#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d87e0 { uint32_t Vtbl00; uint8_t Unknown04[0x26c]; uint32_t Value270; };
#pragma pack(pop)

// Runs the base routine 0x004d6460 on the object, stamps the class vptr 0x005f0f64 and stores the
// stack argument at +0x270; returns this.
// FUNCTION: GP4 0x004d87e0
void* __fastcall FUN_004d87e0(Unknown_004d87e0* self, void* /*edx*/, int32_t value) {
    gp4::thiscall_<0x004d6460, void>(self);
    self->Vtbl00 = 0x005f0f64u;
    self->Value270 = (uint32_t)value;
    return self;
}
GP4_IMPL(0x004d87e0, FUN_004d87e0, "thiscall(ptr[0x280]:bytes, i32) -> i32")
