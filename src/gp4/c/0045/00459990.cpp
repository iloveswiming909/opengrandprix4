#include <gp4/gp4.h>
#include <gp4/types/Class_005f0584.h>


// Constructor: stores the argument at +0xc, the vtable pointer 0x005f0584 at +0 and clears the
// dwords at +4 and +8; returns this.
// FUNCTION: GP4 0x00459990
Class_005f0584* __fastcall Class_005f0584_Constructor(Class_005f0584* self, void* /*edx*/, int32_t value) {
    self->arg_0c = value;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = 0x005f0584;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->head_04)))) = 0;
    self->field_08 = 0;
    return self;
}
GP4_IMPL(0x00459990, Class_005f0584_Constructor, "thiscall(ptr[0x10]:bytes, i32) -> u32")
