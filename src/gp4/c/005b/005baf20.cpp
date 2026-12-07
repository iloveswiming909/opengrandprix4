#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005baf20 {
    uint8_t Unknown00[0x30];
    float Value30;
    uint8_t Flag34;
};
#pragma pack(pop)

// Constructor: runs 0x005ccc10 on the object and 0x005c0250 on its sub-object at +0x20, sets the float at +0x30
// to 0.25f and the byte at +0x34 to 1, returns the object (inside an SEH frame).
// FUNCTION: GP4 0x005baf20
Unknown_005baf20* __fastcall FUN_005baf20(Unknown_005baf20* self, void* /*edx*/) {
    gp4::thiscall_<0x005ccc10, int32_t>(self);
    gp4::thiscall_<0x005c0250, int32_t>((uint8_t*)self + 0x20);
    self->Value30 = 0.25f;
    self->Flag34 = 1;
    return self;
}
GP4_IMPL(0x005baf20, FUN_005baf20, "thiscall(ptr[0x100]:bytes) -> u32")
