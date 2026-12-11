#include <gp4/gp4.h>
#include <gp4/types/Class_005fa9d4.h>

// Constructor of Class_005fa9d4 (size 0x744, built by the factory MenuElement_Create 0x005c0540): runs the base
// constructor 0x005ce0c0, the member constructors at +0xe0 and +0x120, stores the vtable and initialises fields.
// Fields the header leaves as padding are reached with GP4_FIELD.
// FUNCTION: GP4 0x005d7210
Class_005fa9d4* __fastcall FUN_005d7210(Class_005fa9d4* self, void* /*edx*/) {
    gp4::thiscall_<0x005ce0c0, int>(self);
    gp4::thiscall_<0x005cd290, uint32_t>(&self->member_0e0);
    gp4::thiscall_<0x005bd350, uint32_t>(&self->member_120);
    self->vtable = reinterpret_cast<const void*>(0x005fa9d4);
    self->field_710 = 5;
    GP4_FIELD(uint32_t, self, 0x734) = 0;
    self->field_38 = 1;
    self->field_728 = 0;
    self->field_72c = 0;
    self->field_738 = 0;
    GP4_FIELD(uint32_t, self, 0x73c) = 0;
    GP4_FIELD(uint8_t, self, 0x740) = 0;
    GP4_FIELD(uint8_t, self, 0x700) = 0;
    return self;
}
GP4_IMPL(0x005d7210, FUN_005d7210, "thiscall(ptr[0x744]:bytes) -> u32")
