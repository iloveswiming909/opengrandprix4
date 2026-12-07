#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c8d60 {
    uint8_t Unknown00[0x14];
    int32_t Value14;
    int32_t Value18;
    int32_t Value1c;
    int32_t Value20;
    int32_t Value24;
};
#pragma pack(pop)

// Stores five stack arguments into +0x14, +0x1c, +0x20, +0x24 and +0x18 (the first argument goes to +0x18).
// FUNCTION: GP4 0x005c8d60
void __fastcall FUN_005c8d60(Unknown_005c8d60* self, void* /*edx*/, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e) {
    self->Value14 = b;
    self->Value1c = c;
    self->Value20 = d;
    self->Value24 = e;
    self->Value18 = a;
}
GP4_IMPL(0x005c8d60, FUN_005c8d60, "thiscall(ptr[0x40]:bytes, i32, i32, i32, i32, i32) -> void")
