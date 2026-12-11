#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00471590 { uint8_t Unknown00[8]; void* File08; };
#pragma pack(pop)

// With no CRT FILE at +8 returns 0; otherwise seeks it (0x005dcb47, offset 0, origin 0) and forwards the argument to 0x004715c0.
// FUNCTION: GP4 0x00471590
int32_t __fastcall FUN_00471590(Unknown_00471590* self, void* /*edx*/, int32_t arg) {
    if (self->File08 == nullptr) {
        return 0;
    }
    gp4::cdecl_<0x005dcb47, int32_t>(self->File08, 0, 0);
    return gp4::thiscall_<0x004715c0, int32_t>(self, arg);
}
GP4_IMPL(0x00471590, FUN_00471590, "thiscall(ptr[0x100]:{8:nptr[0x20]:{0:ptr[0x200]:bytes, 4:i32[-2..0x100], 0xc:u32{=0x40,0x41,0x42,0x49}}}, ptr[0x110]:bytes) -> i32")
