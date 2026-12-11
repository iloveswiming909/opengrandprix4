#include <gp4/gp4.h>
#include <gp4/types/Class_005faacc.h>

// Constructor of Class_005faacc (size 0x13c, built by the factory MenuElement_Create 0x005c0540): runs the base
// constructor 0x005ce0c0, the member constructor at +0xe0, stores the vtable and clears fields.
// +0x138 is a byte flag the header leaves as padding.
// FUNCTION: GP4 0x005d8da0
Class_005faacc* __fastcall FUN_005d8da0(Class_005faacc* self, void* /*edx*/) {
    gp4::thiscall_<0x005ce0c0, int>(self);
    gp4::thiscall_<0x005cd290, uint32_t>(&self->member_0e0);
    self->vtable = reinterpret_cast<const void*>(0x005faacc);
    self->field_128 = 0;
    self->field_12c = 0;
    self->field_38 = 0;
    GP4_FIELD(uint8_t, self, 0x138) = 0;
    return self;
}
GP4_IMPL(0x005d8da0, FUN_005d8da0, "thiscall(ptr[0x13c]:bytes) -> u32")
