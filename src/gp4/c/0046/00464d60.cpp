#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Object_00464d60 {
    uint8_t Unknown00[4];
    uint32_t Value04;
    uint32_t Value08;
    uint32_t Value0C;
    uint8_t Unknown10[0x11c];
    uint32_t Value12C;
    uint32_t Value130;
    uint32_t Value134;
    uint32_t Value138;
    uint32_t Value13C;
    uint32_t Value140;
    int32_t Value144;
    uint8_t Unknown148[4];
    uint32_t Value14C;
    uint8_t Unknown150[0x10];
    uint32_t Value160;
    uint8_t Unknown164[4];
    uint32_t Value168;
    uint32_t Value16C;
    uint32_t Value170;
    uint32_t Value174;
    uint32_t Value178;
    uint32_t Value17C;
    uint32_t Value180;
    uint32_t Value184;
    uint32_t Value188;
    uint32_t Value18C;
    uint32_t Value190;
    uint32_t Value194;
    uint32_t Value198;
    uint8_t Flag19C;
};
#pragma pack(pop)

#define DAT_00a03560 GP4_GLOBAL(int, 0x00a03560)

// Resets the object's fields to their initial values, stamps +0x168 from 0x0045ee60 (then zeroes it
// again) and counts one more instance in the global at 0x00a03560.
// FUNCTION: GP4 0x00464d60
void __fastcall FUN_00464d60(Object_00464d60* self, void* /*edx*/) {
    self->Value04 = 0;
    self->Value0C = 0;
    self->Value168 = gp4::cdecl_<0x0045ee60, uint32_t>();
    self->Value138 = 0;
    DAT_00a03560 = DAT_00a03560 + 1;
    self->Flag19C = 0;
    self->Value178 = 0;
    self->Value17C = 0;
    self->Value180 = 0;
    self->Value184 = 0;
    self->Value08 = 0;
    self->Value130 = 0;
    self->Value134 = 0;
    self->Value13C = 0;
    self->Value140 = 0;
    self->Value144 = -1;
    self->Value170 = 0;
    self->Value174 = 0;
    self->Value188 = 0;
    self->Value18C = 0;
    self->Value190 = 0;
    self->Value194 = 0;
    self->Value160 = 0;
    self->Value168 = 0;
    self->Value12C = 0x260;
    self->Value198 = 5;
    self->Value14C = 0;
}
GP4_IMPL(0x00464d60, FUN_00464d60, "thiscall(ptr[0x1c0]:bytes) -> void; globals=fuzz:i32")
