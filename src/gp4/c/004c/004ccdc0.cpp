#include <gp4/gp4.h>

struct Unknown_004ccdc0 { uint32_t Unknown00; uint8_t Unknown04[8]; uint32_t Unknown0c; };

// FUNCTION: GP4 0x004ccdc0
int __fastcall FUN_004ccdc0(Unknown_004ccdc0* self, void* /*edx*/) {
    self->Unknown00 = 0x005f0e18;
    self->Unknown0c = 0x005f0e10;
    return gp4::thiscall_<0x004d4990, int>(self);
}
GP4_IMPL(0x004ccdc0, FUN_004ccdc0, "thiscall(ptr[0x80]:{0x54:u32{=0}, 0x5c:u32{=0}, 0x60:ptr[0x40]:bytes}) -> i32")
