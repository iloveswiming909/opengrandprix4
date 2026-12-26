#include <gp4/gp4.h>
#include <gp4/types/Class_005f0580.h>


// Constructor-like routine: stores the vtable pointer 0x005f0580 at +0, clears
// +4 and +8 and returns this.
// FUNCTION: GP4 0x00459810
Class_005f0580* __fastcall Class_005f0580_Constructor(Class_005f0580* self, void* /*edx*/) {
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = 0x005f0580;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->head_04)))) = 0;
    self->field_08 = 0;
    return self;
}
GP4_IMPL(0x00459810, Class_005f0580_Constructor, "thiscall(ptr[0x100]:bytes) -> i32")
