#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005bb9b0 { uint8_t Unknown00[4]; int32_t Value04; int32_t Value08; int32_t Value0c; uint8_t Unknown10[0xf0]; };
#pragma pack(pop)

// Base constructor 0x005c0250, then Value04 = 0, Value08 = 0, Value0c = 0x40000000. Returns this.
// FUNCTION: GP4 0x005bb9b0
Unknown_005bb9b0* __fastcall FUN_005bb9b0(Unknown_005bb9b0* self, void* /*edx*/) {
    gp4::thiscall_<0x005c0250, void>(self);
    self->Value0c = 0x40000000;
    self->Value08 = 0;
    self->Value04 = 0;
    return self;
}
GP4_IMPL(0x005bb9b0, FUN_005bb9b0, "thiscall(ptr[0x100]:bytes) -> u32")
