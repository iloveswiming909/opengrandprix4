#include <gp4/gp4.h>
#include <gp4/types/Class_005fa8cc.h>

// Constructor: base constructor 0x005ce0c0, then the two embedded members (0x005cd290 at +0xe0 and +0x120),
// stamps vtable 0x005fa8cc and clears/initialises the state fields.
// FUNCTION: GP4 0x005d44f0
int32_t __fastcall FUN_005d44f0(Class_005fa8cc* self) {
    gp4::thiscall_<0x005ce0c0, int>(self);
    gp4::thiscall_<0x005cd290, uint32_t>(&self->member_0e0);
    gp4::thiscall_<0x005cd290, uint32_t>(&self->member_120);
    self->vtable = (const void*)0x005fa8cc;
    self->field_170 = 0;
    GP4_FIELD(uint32_t, self, 0x168) = 0;
    GP4_FIELD(uint32_t, self, 0x16c) = 0;
    GP4_FIELD(uint32_t, self, 0x160) = 0;
    GP4_FIELD(uint32_t, self, 0x164) = 0;
    self->field_38 = 1;
    self->field_17c = 0;
    self->field_184 = 0;
    self->field_18c = 0;
    self->field_194 = 0;
    GP4_FIELD(uint32_t, self, 0x1c8) = 0;
    self->field_1cc = 0;
    self->field_94 = 0x3f800000;
    GP4_FIELD(uint8_t, self, 0x1d9) = 0;
    GP4_FIELD(uint32_t, self, 0x174) = 0;
    return (int32_t)(intptr_t)self;
}
GP4_IMPL(0x005d44f0, FUN_005d44f0, "thiscall(ptr[0x200]:bytes) -> i32")
