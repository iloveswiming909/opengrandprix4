#include <gp4/gp4.h>
#include <gp4/types/Class_005fa850.h>

// Constructor: base constructor 0x005ce0c0, the embedded member at +0xe0 (0x005d9fe0), then stamps the
// vtable 0x005fa850 and the two pointers at +0x2bc/+0x2c0.
// FUNCTION: GP4 0x005d40b0
int32_t __fastcall Class_005fa850_Constructor(Class_005fa850* self) {
    gp4::thiscall_<0x005ce0c0, int>(self);
    gp4::thiscall_<0x005d9fe0, int>(&self->member_0e0);
    GP4_FIELD(uint8_t*, self, 0x2c0) = (uint8_t*)self + 0x27c;
    self->field_2bc = (uint8_t*)self + 0x23c;
    self->vtable = (const void*)0x005fa850;
    self->field_38 = 0;
    GP4_FIELD(uint32_t, self, 0x238) = 0;
    return (int32_t)(intptr_t)self;
}
GP4_IMPL(0x005d40b0, Class_005fa850_Constructor, "thiscall(ptr[0x2d0]:bytes) -> i32")
