#include <gp4/gp4.h>
#include <gp4/types/Class_005fa138.h>

// Constructor of Class_005fa138 (size 0x5e0): runs the base constructor 0x005ce0c0, the member
// constructors 0x005c0250 (+0xe0) and 0x005ceed0 (+0xf4), stores the vtable 0x005fa138 and clears the state.
// FUNCTION: GP4 0x005bd350
uint32_t __fastcall FUN_005bd350(Class_005fa138* self, void* /*edx*/) {
    gp4::thiscall_<0x005ce0c0, int>(self);
    gp4::thiscall_<0x005c0250, int>(&self->member_0e0);
    gp4::thiscall_<0x005ceed0, int>(&self->member_0f4);
    self->vtable = reinterpret_cast<const void*>(0x005fa138);
    GP4_FIELD(uint32_t, self, 0x5c8) = 0;
    self->field_5cc = 0;
    GP4_FIELD(uint32_t, self, 0x190) = 0;
    GP4_FIELD(uint32_t, self, 0x194) = 0;
    GP4_FIELD(uint32_t, self, 0x140) = 0;
    self->field_38 = 0;
    GP4_FIELD(uint32_t, self, 0x5c4) = 0;
    GP4_FIELD(uint32_t, self, 0x170) = 0;
    GP4_FIELD(uint32_t, self, 0x148) = 0;
    self->field_14c = 0;
    self->field_174 = 0;
    GP4_FIELD(uint32_t, self, 0x1a0) = 0;
    GP4_FIELD(uint8_t, self, 0x5d0) = 0;
    GP4_FIELD(uint8_t, self, 0x5d1) = 0;
    GP4_FIELD(uint32_t, self, 0x5d4) = 0;
    GP4_FIELD(uint32_t, self, 0x1b4) = 0;
    GP4_FIELD(uint32_t, self, 0x158) = 0;
    self->field_154 = 0;
    GP4_FIELD(uint32_t, self, 0x150) = 0;
    GP4_FIELD(uint32_t, self, 0x138) = 0;
    GP4_FIELD(uint8_t, self, 0x15c) = 1;
    GP4_FIELD(uint32_t, self, 0x5d8) = 0;
    GP4_FIELD(uint32_t, self, 0x160) = 0;
    GP4_FIELD(uint8_t, self, 0x5dc) = 0;
    GP4_FIELD(uint32_t, self, 0x164) = 0;
    GP4_FIELD(uint32_t, self, 0x168) = 0;
    GP4_FIELD(uint32_t, self, 0x16c) = 0;
    return reinterpret_cast<uint32_t>(self);
}
GP4_IMPL(0x005bd350, FUN_005bd350, "thiscall(ptr[0x5e0]:bytes) -> u32")
