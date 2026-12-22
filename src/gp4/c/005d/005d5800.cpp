#include <gp4/gp4.h>
#include <gp4/types/Class_005fa958.h>

// Constructor of Class_005fa958 (size 0x1f54, built by the factory MenuElement_Create 0x005c0540): runs the base
// constructor 0x005ce0c0, the two embedded 0x005cd290 members and the five Class_005fa138 members, stores the
// vtable 0x005fa958 and clears its own fields. Fields the header leaves as padding are reached with GP4_FIELD.
// FUNCTION: GP4 0x005d5800
int32_t __fastcall Class_005fa958_Constructor(Class_005fa958* self, void* /*edx*/) {
    gp4::thiscall_<0x005ce0c0, int>(self);
    gp4::thiscall_<0x005cd290, uint32_t>(&self->member_0e0);
    gp4::thiscall_<0x005cd290, uint32_t>(&self->member_120);
    gp4::thiscall_<0x005bd350, uint32_t>(&self->member_160[0]);
    gp4::thiscall_<0x005bd350, uint32_t>(&self->member_160[1]);
    gp4::thiscall_<0x005bd350, uint32_t>(&self->member_160[2]);
    gp4::thiscall_<0x005bd350, uint32_t>(&self->member_160[3]);
    gp4::thiscall_<0x005bd350, uint32_t>(&self->member_160[4]);
    GP4_FIELD(uint32_t, self, 0x1f4c) = 1;
    self->field_38 = 1;
    self->vtable = reinterpret_cast<const void*>(0x005fa958);
    GP4_FIELD(uint32_t, self, 0x1ed0) = 0;
    GP4_FIELD(uint32_t, self, 0x1ed4) = 0;
    GP4_FIELD(uint32_t, self, 0x1f34) = 0;
    GP4_FIELD(uint32_t, self, 0x1f38) = 0;
    GP4_FIELD(uint32_t, self, 0x1f40) = 0;
    GP4_FIELD(uint32_t, self, 0x1f3c) = 0;
    GP4_FIELD(uint32_t, self, 0x1ec0) = 0;
    self->field_1ee0 = 0;
    self->field_1ee4 = 0;
    self->field_1ef0 = 0;
    self->field_1ef4 = 0;
    self->field_1ec4 = 0;
    GP4_FIELD(uint32_t, self, 0x1f50) = 0;
    GP4_FIELD(uint32_t, self, 0x1f48) = 0;
    self->field_1f44 = 999999;
    GP4_FIELD(uint32_t, self, 0x1f20) = 0;
    self->field_1ef8 = 0;
    self->field_1efc = 0;
    self->field_1f00 = 0;
    self->field_1f04 = 0;
    self->field_1f08 = 0;
    self->field_1f0c = 0;
    self->field_1f10 = 0;
    self->field_1f14 = 0;
    GP4_FIELD(uint32_t, self, 0x1f18) = 0;
    GP4_FIELD(uint32_t, self, 0x1ecc) = 0x1a5ef393;
    return reinterpret_cast<int32_t>(self);
}
GP4_IMPL(0x005d5800, Class_005fa958_Constructor, "thiscall(ptr[0x1f60]:bytes) -> i32")
