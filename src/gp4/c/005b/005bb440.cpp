#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005bb440 {
    uint8_t Base00[0x40];
    uint8_t Member40[0x5e0];
    uint32_t Field620;
    uint32_t Field624;
    uint32_t Field628;
    uint8_t Unknown62c[0xc];
    uint8_t Flag638;
    uint8_t Unknown639[3];
    int32_t Field63c;
    int32_t Field640;
    uint32_t Field644;
    uint32_t Field648;
    uint32_t Field64c;
    uint32_t Field650;
};
#pragma pack(pop)

// Constructor: runs the base constructor 0x005cd290 and the member constructor 0x005bd350 (at
// +0x40), then sets the state fields; returns this.
// FUNCTION: GP4 0x005bb440
Unknown_005bb440* __fastcall FUN_005bb440(Unknown_005bb440* self) {
    gp4::thiscall_<0x005cd290, uint32_t>(self);
    gp4::thiscall_<0x005bd350, uint32_t>(self->Member40);
    self->Field63c = -1;
    self->Field640 = -1;
    self->Field644 = 0;
    self->Field648 = 0;
    self->Field64c = 0;
    self->Field650 = 1;
    self->Field620 = 0;
    self->Field624 = 0;
    self->Field628 = 0;
    self->Flag638 = 0;
    return self;
}
GP4_IMPL(0x005bb440, FUN_005bb440, "thiscall(ptr[0x660]:bytes) -> u32")
