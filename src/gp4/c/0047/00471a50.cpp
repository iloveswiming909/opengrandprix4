#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00471a50 { uint8_t Unknown00[8]; void* File08; };
#pragma pack(pop)

// Rewinds to the end of the stream held at +8, then writes one string
// with the format string at 0x0063e910. Returns the object.
// FUNCTION: GP4 0x00471a50
int __fastcall FUN_00471a50(Unknown_00471a50* self, void* /*edx*/, const char* text) {
    gp4::cdecl_<0x005dcb47, int>(self->File08, 0, 2);
    gp4::cdecl_<0x005dca51, int>(self->File08, (const char*)0x0063e910, text);
    return (int)self;
}
GP4_IMPL(0x00471a50, FUN_00471a50, "thiscall(ptr[0x100]:{0:u32[0..3],4:u32[0..3],8:ptr[0x40]:{0xc:u32{=0}}}, i32{=0x63e31c,0x643550}) -> i32")
