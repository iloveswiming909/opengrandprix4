#include <gp4/gp4.h>
#include <gp4/types/Class_005fa6b0.h>

// Base constructor of the 31-slot class: stamps the vtable 0x005fa6b0, zeroes the state, sets the
// two mode fields to 2 and the two groups of four slots (+0x54, +0x74) to -1. Returns this in eax and edx (the callers read edx).
// FUNCTION: GP4 0x005ce0c0
void __cdecl FUN_005ce0c0(gp4::Regs* r) {
    Class_005fa6b0* self = reinterpret_cast<Class_005fa6b0*>(r->ecx);
    self->field_4c = 2;
    self->field_48 = 2;
    self->vtable = reinterpret_cast<const void*>(0x005fa6b0);
    self->field_0c = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1c = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_30 = 0;
    self->field_54[4] = 0;
    self->field_54[5] = 0;
    self->field_54[6] = 0;
    self->field_54[7] = 0;
    for (int i = 0; i < 13; i++) {
        self->field_9c[i] = 0;
    }
    self->field_d0[0] = nullptr;
    self->field_d0[1] = nullptr;
    self->field_d0[2] = nullptr;
    self->field_d0[3] = nullptr;
    for (int i = 0; i < 4; i++) {
        self->field_74[i] = 0xffffffffu;
        self->field_54[i] = 0xffffffffu;
    }
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_3c = 0;
    self->field_40 = 0;
    self->field_44 = 0;
    self->field_04 = 0;
    self->field_94 = 0;
    self->field_08 = 0;
    self->field_98 = 0;
    self->field_50 = 0;
    self->field_99 = 0;
    self->field_9a = 0;
    r->eax = r->ecx;
    r->edx = r->ecx;
}
GP4_IMPL(0x005ce0c0, FUN_005ce0c0, "regs(ecx:ptr[0x100]:bytes) -> (eax, edx)")
