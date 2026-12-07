#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b9de0 {
    uint8_t Unknown00[0x24];
    uint32_t Value24, Value28, Value2c, Value30, Value34, Value38, Value3c;
    uint8_t Unknown40[0xc0];
};
#pragma pack(pop)

// Constructor: runs the base constructor 0x005cc800, clears the dwords +0x24..+0x3c and returns this.
// FUNCTION: GP4 0x005b9de0
uint32_t __fastcall FUN_005b9de0(Unknown_005b9de0* self, void* /*edx*/) {
    gp4::thiscall_<0x005cc800, void>(self);
    self->Value28 = 0;
    self->Value2c = 0;
    self->Value30 = 0;
    self->Value34 = 0;
    self->Value38 = 0;
    self->Value3c = 0;
    self->Value24 = 0;
    return (uint32_t)(uintptr_t)self;
}
GP4_IMPL(0x005b9de0, FUN_005b9de0, "thiscall(ptr[0x100]:bytes) -> u32")
