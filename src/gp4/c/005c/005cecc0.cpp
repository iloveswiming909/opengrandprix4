#include <gp4/gp4.h>
#include <gp4/types/Class_005fa6b0.h>


// Copies the eight dwords at +0x54..+0x73 to +0x74..+0x93.
// FUNCTION: GP4 0x005cecc0
void __fastcall FUN_005cecc0(Class_005fa6b0* self, void* /*edx*/) {
    self->field_74[0] = self->field_54[0];
    self->field_74[1] = self->field_54[1];
    self->field_74[2] = self->field_54[2];
    self->field_74[3] = self->field_54[3];
    self->field_74[4] = self->field_54[4];
    self->field_74[5] = self->field_54[5];
    self->field_74[6] = self->field_54[6];
    self->field_74[7] = self->field_54[7];
}
GP4_IMPL(0x005cecc0, FUN_005cecc0, "thiscall(ptr[0x100]:bytes) -> void")
