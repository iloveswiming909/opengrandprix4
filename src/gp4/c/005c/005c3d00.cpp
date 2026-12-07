#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c3d00 { int32_t Value00; int32_t Value04; int32_t Value08; int32_t Value0c; };
#pragma pack(pop)

// Stores the two arguments at +0 and +4 and clears +8 and +0xc.
// FUNCTION: GP4 0x005c3d00
Unknown_005c3d00* __fastcall FUN_005c3d00(Unknown_005c3d00* self, void* /*edx*/, int32_t a, int32_t b) {
    self->Value00 = a;
    self->Value04 = b;
    self->Value08 = 0;
    self->Value0c = 0;
    return self;
}
GP4_IMPL(0x005c3d00, FUN_005c3d00, "thiscall(ptr[0x30]:bytes, i32, i32) -> u32")
