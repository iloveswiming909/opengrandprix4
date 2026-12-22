#include <gp4/gp4.h>
#include <gp4/types/Class_005fa4d0.h>


// Constructor: runs the base constructor 0x005cad60, stores the vtable pointer 0x005fa4d0 and zeroes
// the dwords +0x18, +0x1c and +0x20. Returns the object.
// FUNCTION: GP4 0x005cb150
Class_005fa4d0* __fastcall Class_005fa4d0_Constructor(Class_005fa4d0* self, void* /*edx*/)
{
    gp4::thiscall_<0x005cad60, uint32_t>(self);
    (*reinterpret_cast<const uint32_t**>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = GP4_ARRAY(const uint32_t, 0x005fa4d0);
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->field_18)))) = 0;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->field_1c)))) = 0;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->field_20)))) = 0;
    return self;
}
GP4_IMPL(0x005cb150, Class_005fa4d0_Constructor, "thiscall(ptr[0x100]:bytes) -> u32")
