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
    self->field_5c8 = 0;
    self->field_5cc = 0;
    self->field_190 = 0;
    self->field_194 = 0;
    self->field_140 = 0;
    self->field_38 = 0;
    self->field_5c4 = 0;
    self->field_170 = 0;
    self->field_148 = 0;
    self->field_14c = 0;
    self->field_174 = 0;
    self->field_1a0 = 0;
    self->field_5d0 = 0;
    self->field_5d1 = 0;
    self->field_5d4 = 0;
    self->field_1b4 = 0;
    self->field_158 = 0;
    self->field_154 = 0;
    self->field_150 = 0;
    self->field_138 = 0;
    self->field_15c = 1;
    self->field_5d8 = 0;
    self->field_160 = 0;
    self->field_5dc = 0;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->field_164)))) = 0;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->field_168)))) = 0;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->field_16c)))) = 0;
    return reinterpret_cast<uint32_t>(self);
}
GP4_IMPL(0x005bd350, FUN_005bd350, "thiscall(ptr[0x5e0]:bytes) -> u32")
