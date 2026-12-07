#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005bbe60 {
    float One00[8];
    uint32_t Value20;
    uint32_t Value24;
    uint8_t Byte28;
    uint8_t Unknown29[3];
    uint32_t Value2c;
    uint32_t Value30;
    uint32_t Value34;
    uint32_t Value38;
};
#pragma pack(pop)

// Constructor: sets the eight floats at +0 to 1.0, zeroes +0x20, +0x24, the byte at +0x28 and +0x2c..+0x38;
// returns this.
// FUNCTION: GP4 0x005bbe60
Unknown_005bbe60* __fastcall FUN_005bbe60(Unknown_005bbe60* self, void* /*edx*/) {
    for (int i = 0; i < 8; i++) {
        self->One00[i] = 1.0f;
    }
    self->Value20 = 0;
    self->Value24 = 0;
    self->Value2c = 0;
    self->Value30 = 0;
    self->Value34 = 0;
    self->Value38 = 0;
    self->Byte28 = 0;
    return self;
}
GP4_IMPL(0x005bbe60, FUN_005bbe60, "thiscall(ptr[0x40]:bytes) -> u32")
