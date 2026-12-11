#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c0440 {
    uint32_t Field00;
    uint32_t Field04;
    uint8_t Flag08;
    uint8_t Flag09;
    uint8_t Flag0a;
    uint8_t Unknown0b;
    uint32_t Field0c;
    uint32_t Unknown10;
    uint32_t Field14;
    uint32_t Field18;
    uint32_t Field1c;
    uint8_t Unknown20[0x18];
    uint32_t Field38;
    uint32_t Field3c;
    uint32_t Unknown40;
    uint32_t Field44;
    uint32_t Field48;
    uint32_t Field4c;
    uint32_t Field50;
    uint32_t Field54;
    uint32_t Field58;
    uint32_t Field5c;
    uint32_t Field60;
    uint32_t Field64;
    uint32_t Field68;
    uint8_t Flag6c;
};
#pragma pack(pop)

// Resets the object's fields to zero, except the two dwords at +0x5c/+0x60 which become -1.
// FUNCTION: GP4 0x005c0440
void __fastcall FUN_005c0440(Unknown_005c0440* self, void* /*edx*/) {
    self->Field38 = 0;
    self->Field3c = 0;
    self->Field18 = 0;
    self->Field00 = 0;
    self->Field1c = 0;
    self->Field14 = 0;
    self->Flag08 = 0;
    self->Field44 = 0;
    self->Flag09 = 0;
    self->Field48 = 0;
    self->Field0c = 0;
    self->Field04 = 0;
    self->Field4c = 0;
    self->Field50 = 0;
    self->Flag0a = 0;
    self->Field54 = 0;
    self->Field58 = 0;
    self->Field5c = 0xffffffffu;
    self->Field60 = 0xffffffffu;
    self->Field64 = 0;
    self->Field68 = 0;
    self->Flag6c = 0;
}
GP4_IMPL(0x005c0440, FUN_005c0440, "thiscall(ptr[0x80]:bytes) -> void")
