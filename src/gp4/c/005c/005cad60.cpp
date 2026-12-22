#include <gp4/gp4.h>
#include <gp4/types/Class_005fa374.h>


// Constructor: vtable pointer 0x005fa374 at +0, then zeroes the dwords +4, +8, +0x10, +0x14 and the bytes
// +0xc, +0xd. Returns the object.
// FUNCTION: GP4 0x005cad60
Class_005fa374* __fastcall Class_005fa374_Constructor(Class_005fa374* self, void* /*edx*/) {
    (*reinterpret_cast<const uint32_t**>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = GP4_ARRAY(const uint32_t, 0x005fa374);
    self->field_04 = 0;
    self->field_08 = 0;
    self->field_0c = 0;
    self->field_0d = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    return self;
}
GP4_IMPL(0x005cad60, Class_005fa374_Constructor, "thiscall(ptr[0x100]:bytes) -> u32")
