#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c8d40 {
    uint32_t Value00;
    uint8_t Unknown04[4];
    int32_t Value08;
    uint32_t Value0c;
    uint32_t Value10;
    uint8_t Unknown14[8];
    uint32_t Value1c;
};
#pragma pack(pop)

// Clears the words at +0, +0xc, +0x10 and +0x1c, sets +8 to -1, and returns this.
// FUNCTION: GP4 0x005c8d40
int32_t __fastcall FUN_005c8d40(Unknown_005c8d40* self, void* /*edx*/) {
    self->Value0c = 0;
    self->Value00 = 0;
    self->Value10 = 0;
    self->Value08 = -1;
    self->Value1c = 0;
    return (int32_t)(uintptr_t)self;
}
GP4_IMPL(0x005c8d40, FUN_005c8d40, "thiscall(ptr[0x20]:bytes) -> i32")
