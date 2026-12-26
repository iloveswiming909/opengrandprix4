#include <gp4/gp4.h>
#include <gp4/types/Class_005f0588.h>


// Constructor: stores the vtable pointer 0x005f0588, clears the dwords at +4 and +8 and the
// bytes at +0x10, +0x11 and +0x12, and returns the object (eax = ecx).
// FUNCTION: GP4 0x0045a070
Class_005f0588* __fastcall Class_005f0588_Constructor(Class_005f0588* self, void* /*edx*/) {
    self->vtable = GP4_ARRAY(const uint8_t, 0x005f0588);
    self->field_08 = 0;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->owned_04)))) = 0;
    self->flag_10 = 0;
    self->flag_12 = 0;
    self->flag_11 = 0;
    return self;
}
GP4_IMPL(0x0045a070, Class_005f0588_Constructor, "thiscall(ptr[0x20]:bytes) -> i32")
