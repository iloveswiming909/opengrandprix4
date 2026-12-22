#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005cb2f0 { uint8_t Unknown00[0x18]; float Value18; };
#pragma pack(pop)

// Formats the float at +0x18 with "%6f" into the caller's buffer (sprintf 0x005db088); returns its result.
// FUNCTION: GP4 0x005cb2f0
int32_t __fastcall Class_005fa2f8_FormatFloatA(Unknown_005cb2f0* self, void* /*edx*/, int32_t buffer) {
    return gp4::cdecl_<0x005db088, int32_t>(buffer, 0x009ed62c, (double)self->Value18);
}
GP4_IMPL(0x005cb2f0, Class_005fa2f8_FormatFloatA, "thiscall(ptr[0x30]:f32, ptr[0x100]:bytes) -> i32")
