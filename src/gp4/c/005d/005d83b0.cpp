#include <gp4/gp4.h>
#include <gp4/types/Class_005faa50.h>

// Constructor of Class_005faa50 (size 0x134, built by the factory MenuElement_Create 0x005c0540): runs the
// base constructor 0x005ce0c0, the member constructor 0x005bb210 at +0xe8, stores the vtable 0x005faa50,
// clears its own fields and finishes with the virtual-slot-12 body 0x005d8500. (The SEH frame is not reproduced.)
// FUNCTION: GP4 0x005d83b0
int32_t __fastcall FUN_005d83b0(Class_005faa50* self, void* /*edx*/) {
    gp4::thiscall_<0x005ce0c0, int>(self);
    gp4::thiscall_<0x005bb210, int>(&self->member_0e8);
    self->vtable = reinterpret_cast<const void*>(0x005faa50);
    self->field_108 = 0;
    self->field_10c = 0;
    self->field_11c = nullptr;
    GP4_FIELD(uint32_t, self, 0xe0) = 0;
    GP4_FIELD(uint32_t, self, 0xe4) = 0;
    self->field_0fc = 0;
    GP4_FIELD(uint32_t, self, 0x100) = 0;
    GP4_FIELD(uint32_t, self, 0x104) = 0;
    self->field_38 = 0;
    self->field_98 = 1;
    GP4_FIELD(uint8_t, self, 0x118) = 0;
    self->field_120 = 0;
    self->field_124 = 0;
    self->field_128 = 0;
    self->field_12c = 0;
    GP4_FIELD(uint8_t, self, 0xf8) = 0;
    GP4_FIELD(uint8_t, self, 0x130) = 0;
    GP4_FIELD(uint8_t, self, 0x131) = 0;
    gp4::thiscall_<0x005d8500, void>(self);
    return reinterpret_cast<int32_t>(self);
}
GP4_IMPL(0x005d83b0, FUN_005d83b0, "thiscall(ptr[0x140]:bytes) -> i32")
