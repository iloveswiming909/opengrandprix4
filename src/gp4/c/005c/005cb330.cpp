#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005cb330 { uint8_t Unknown00[0x20]; float Value20; };
#pragma pack(pop)

// Formats the float at +0x20 with "%6f" into the caller's buffer (sprintf 0x005db088); returns its result.
// FUNCTION: GP4 0x005cb330
int32_t __fastcall Class_005fa2f8_FormatFloatC(Unknown_005cb330* self, void* /*edx*/, int32_t buffer) {
    return gp4::cdecl_<0x005db088, int32_t>(buffer, 0x009ed62c, (double)self->Value20);
}
GP4_IMPL(0x005cb330, Class_005fa2f8_FormatFloatC, "thiscall(ptr[0x30]:f32, ptr[0x100]:bytes) -> i32")
