#include <gp4/gp4.h>
#include <gp4/types/Class_005f05bc.h>


// Constructor-style initialiser: installs the vtable at 0x005f05bc, clears +4, returns this.
// FUNCTION: GP4 0x0045afb0
Class_005f05bc* __fastcall Class_005f05bc_Constructor(Class_005f05bc* self, void* /*edx*/) {
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = 0x005f05bc;
    (*reinterpret_cast<int32_t*>(const_cast<void*>(static_cast<const void*>(&self->owner_04)))) = 0;
    return self;
}
GP4_IMPL(0x0045afb0, Class_005f05bc_Constructor, "thiscall(ptr[0x10]:bytes) -> u32")
