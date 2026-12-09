#include <gp4/gp4.h>

struct Unknown_004d3d60 { uint32_t Unknown00; uint8_t Unknown04[8]; uint32_t Unknown0c; };

// FUNCTION: GP4 0x004d3d60
int __fastcall FUN_004d3d60(Unknown_004d3d60* self, void* /*edx*/) {
    self->Unknown00 = 0x005f0f20;
    self->Unknown0c = 0x005f0f18;
    return gp4::thiscall_<0x004d4990, int>(self);
}
GP4_IMPL(0x004d3d60, FUN_004d3d60, "thiscall(ptr[0x80]:{0x54:u32{=0}, 0x5c:u32{=0}, 0x60:ptr[0x40]:bytes}) -> i32")
