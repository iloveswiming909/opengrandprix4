#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005caf80 { uint8_t Unknown00[0x1c]; int32_t Value1c; };
#pragma pack(pop)

// FUNCTION: GP4 0x005caf80
int32_t __fastcall FUN_005caf80(Unknown_005caf80* self, void* /*edx*/, int32_t arg) {
    return gp4::cdecl_<0x005db088, int32_t>(arg, 0x00642998, self->Value1c);
}
GP4_IMPL(0x005caf80, FUN_005caf80, "thiscall(ptr[0x30]:bytes, ptr[0x100]:bytes) -> i32")
