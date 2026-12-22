#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa7d4.h>

// Constructor of Class_005fa7d4 (size 0x81c): base constructor 0x005ce0c0, three Member_005cd290
// members, the Class_005fa138 member at +0x1a8, then the vtable and cleared state.
// FUNCTION: GP4 0x005d27f0
uint32_t __fastcall Class_005fa7d4_Constructor(Class_005fa7d4* self, void* /*edx*/) {
    gp4::thiscall_<0x005ce0c0, int>(self);
    gp4::thiscall_<0x005cd290, int>(&self->member_0e4);
    gp4::thiscall_<0x005cd290, int>(&self->member_124);
    gp4::thiscall_<0x005cd290, int>(&self->member_164);
    gp4::thiscall_<0x005bd350, int>(&self->member_1a8);
    self->vtable = reinterpret_cast<const void*>(0x005fa7d4);
    GP4_FIELD(uint8_t, self, 0xe0) = 0;
    GP4_FIELD(uint8_t, self, 0x818) = 0;
    self->field_7c4 = 0;
    GP4_FIELD(uint32_t, self, 0x788) = 0;
    GP4_FIELD(uint32_t, self, 0x78c) = 0xffffffff;
    for (uint32_t off = 0x7d0; off <= 0x80c; off += 4) {
        GP4_FIELD(uint32_t, self, off) = 0;
    }
    GP4_FIELD(uint32_t, self, 0x7ac) = 0x20;
    GP4_FIELD(uint32_t, self, 0x790) = 0;
    GP4_FIELD(uint32_t, self, 0x7b4) = 0;
    GP4_FIELD(uint32_t, self, 0x7b8) = 0;
    GP4_FIELD(uint32_t, self, 0x7bc) = 0;
    gp4::x87::Ext q = gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa7d0)) /
                      gp4::x87::ext_i32(GP4_GLOBAL(int32_t, 0x009ed5b8));
    GP4_FIELD(uint32_t, self, 0x7a4) = 0;
    GP4_FIELD(uint32_t, self, 0x7c0) = 0x3f800000;
    GP4_FIELD(uint32_t, self, 0x798) = 0;
    GP4_FIELD(uint32_t, self, 0x7a0) = 0;
    GP4_FIELD(uint8_t, self, 0x7a8) = 0;
    GP4_FIELD(uint32_t, self, 0x7c8) = 0;
    GP4_FIELD(uint32_t, self, 0x7cc) = 0;
    GP4_FIELD(float, self, 0x7b0) = gp4::x87::narrow_f32(q);
    return (uint32_t)self;
}
GP4_IMPL(0x005d27f0, Class_005fa7d4_Constructor, "thiscall(ptr[0x820]:layout=type_Class_005fa7d4) -> i32; gfields={0x009ed5b8:i32[-1000..1000]}")
