#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005ccbf0 { uint8_t Unknown00[0x10]; int32_t Value10; int32_t Value14; int32_t Value18; int32_t Value1c; };
#pragma pack(pop)

// Stores its four stack arguments at +0x10, +0x14, +0x18, +0x1c.
// FUNCTION: GP4 0x005ccbf0
void __fastcall FUN_005ccbf0(Unknown_005ccbf0* self, void* /*edx*/, int32_t a, int32_t b, int32_t c, int32_t d) {
    self->Value10 = a;
    self->Value14 = b;
    self->Value18 = c;
    self->Value1c = d;
}
GP4_IMPL(0x005ccbf0, FUN_005ccbf0, "thiscall(ptr[0x30]:bytes, i32, i32, i32, i32) -> void")
