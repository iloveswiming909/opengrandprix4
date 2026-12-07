#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c0140 { uint8_t Unknown00[0x158]; void* Member158; uint8_t Unknown15c[0x4]; };
#pragma pack(pop)

// FUNCTION: GP4 0x005c0140
int32_t __fastcall FUN_005c0140(Unknown_005c0140* self, void* /*edx*/) {
    return gp4::thiscall_<0x005cfef0, int32_t>(self->Member158);
}
GP4_IMPL(0x005c0140, FUN_005c0140, "thiscall(ptr[0x160]:{0x158:ptr[0x100]:bytes}) -> i32")
