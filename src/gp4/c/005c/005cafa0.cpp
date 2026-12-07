#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005cafa0 { uint8_t Unknown00[0x20]; int32_t Value20; };
#pragma pack(pop)

// FUNCTION: GP4 0x005cafa0
int32_t __fastcall FUN_005cafa0(Unknown_005cafa0* self, void* /*edx*/, int32_t arg) {
    return gp4::cdecl_<0x005db088, int32_t>(arg, 0x00642998, self->Value20);
}
GP4_IMPL(0x005cafa0, FUN_005cafa0, "thiscall(ptr[0x30]:bytes, ptr[0x100]:bytes) -> i32")
