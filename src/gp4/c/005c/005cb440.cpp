#include <gp4/gp4.h>
#include <gp4/types/Class_005fa544.h>


// Constructor: runs the base constructor 0x005cad60, stores the vtable pointer 0x005fa544 and zeroes
// the dwords +0x18, +0x1c, +0x20 and +0x24. Returns the object.
// FUNCTION: GP4 0x005cb440
Class_005fa544* __fastcall Class_005fa544_Constructor(Class_005fa544* self, void* /*edx*/) {
    gp4::thiscall_<0x005cad60, uint32_t>(self);
    (*reinterpret_cast<const uint32_t**>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = GP4_ARRAY(const uint32_t, 0x005fa544);
    self->field_18 = 0;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->field_24)))) = 0;
    self->field_20 = 0;
    self->field_1c = 0;
    return self;
}
GP4_IMPL(0x005cb440, Class_005fa544_Constructor, "thiscall(ptr[0x100]:bytes) -> u32")
