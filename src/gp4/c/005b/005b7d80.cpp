#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b7d80 {
    uint8_t Unknown00[4];
    uint32_t Value04;
    uint32_t Value08;
    uint32_t Block0c[0x80];
    uint32_t Value20c_pad;
    uint32_t Value210;
};
#pragma pack(pop)

// Clears +4, +8, +0x210 and the 0x80 dwords at +0xc; returns the object.
// FUNCTION: GP4 0x005b7d80
Unknown_005b7d80* __fastcall FUN_005b7d80(Unknown_005b7d80* self, void* /*edx*/) {
    self->Value04 = 0;
    self->Value210 = 0;
    self->Value08 = 0;
    for (int i = 0; i < 0x80; i++) {
        self->Block0c[i] = 0;
    }
    return self;
}
GP4_IMPL(0x005b7d80, FUN_005b7d80, "thiscall(ptr[0x220]:bytes) -> u32")
