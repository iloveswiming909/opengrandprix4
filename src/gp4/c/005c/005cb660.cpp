#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005cb660 { uint8_t Unknown00[0x18]; int32_t Value18; };
#pragma pack(pop)

// FUNCTION: GP4 0x005cb660
int32_t __fastcall FUN_005cb660(Unknown_005cb660* self, void* /*edx*/, int32_t arg) {
    return gp4::cdecl_<0x005db088, int32_t>(arg, 0x00642998, self->Value18);
}
GP4_IMPL(0x005cb660, FUN_005cb660, "thiscall(ptr[0x30]:bytes, ptr[0x100]:bytes) -> i32")
