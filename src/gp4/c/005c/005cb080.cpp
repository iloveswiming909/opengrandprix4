#include <gp4/gp4.h>
#include <gp4/types/Class_005fa45c.h>


// Base constructor 0x005cad60, then installs the vtable 0x005fa45c and clears +0x18/+0x1c. Returns this.
// FUNCTION: GP4 0x005cb080
Class_005fa45c* __fastcall Class_005fa45c_Constructor(Class_005fa45c* self, void* /*edx*/) {
    gp4::thiscall_<0x005cad60, void>(self);
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = 0x005fa45c;
    self->field_18 = 0;
    self->field_1c = 0;
    return self;
}
GP4_IMPL(0x005cb080, Class_005fa45c_Constructor, "thiscall(ptr[0x100]:bytes) -> u32")
