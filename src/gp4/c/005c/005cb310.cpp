#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005cb310 { uint8_t Unknown00[0x1c]; float Value1c; };
#pragma pack(pop)

// Formats the float at +0x1c with "%6f" into the caller's buffer (sprintf 0x005db088); returns its result.
// FUNCTION: GP4 0x005cb310
int32_t __fastcall Class_005fa2f8_FormatFloatB(Unknown_005cb310* self, void* /*edx*/, int32_t buffer) {
    return gp4::cdecl_<0x005db088, int32_t>(buffer, 0x009ed62c, (double)self->Value1c);
}
GP4_IMPL(0x005cb310, Class_005fa2f8_FormatFloatB, "thiscall(ptr[0x30]:f32, ptr[0x100]:bytes) -> i32")
