#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b6bd0 { uint8_t Unknown00[0x26c8]; void* Unknown26c8; };
#pragma pack(pop)

// Calls 0x005c1b10 with argument 0 on the sub-object pointed to by the field at +0x26c8.
// FUNCTION: GP4 0x005b6bd0
int __fastcall FUN_005b6bd0(Unknown_005b6bd0* self, void* /*edx*/) {
    return gp4::thiscall_<0x005c1b10, int>(self->Unknown26c8, 0);
}
GP4_IMPL(0x005b6bd0, FUN_005b6bd0, "thiscall(ptr[0x26cc]:{0x26c8:ptr[0x40]:{0x1c:nptr[0xa0]:{0:ptr[0x80]:{0x4c:u32{=0x005a82b0,0x005a8270}, 0x60:u32{=0x005ba060}, 0x68:u32{=0x005a82b0}}, 0x94:f32{=0.0,1.0,0.5}}}}) -> i32")
