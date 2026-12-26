#include <gp4/gp4.h>
#include <gp4/types/Class_005f05c8.h>


// Constructor: stores the vtable pointer 0x005f05c8 at +0, clears +4 and sets +8 to -1, clears +0xc and
// +0x10 and initialises the 4x4 float matrix at +0x14 to the identity. Returns this.
// FUNCTION: GP4 0x0045c120
Class_005f05c8* __fastcall Class_005f05c8_Constructor(Class_005f05c8* self, void* /*edx*/) {
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = 0x005f05c8;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->owner_04)))) = 0;
    self->value_08 = 0xffffffffu;
    self->value_10 = 0;
    self->value_0c = 0;
    (reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->matrix_14[0]))))[14] = 0;
    (reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->matrix_14[0]))))[13] = 0;
    (reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->matrix_14[0]))))[12] = 0;
    (reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->matrix_14[0]))))[11] = 0;
    (reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->matrix_14[0]))))[9] = 0;
    (reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->matrix_14[0]))))[8] = 0;
    (reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->matrix_14[0]))))[7] = 0;
    (reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->matrix_14[0]))))[6] = 0;
    (reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->matrix_14[0]))))[4] = 0;
    (reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->matrix_14[0]))))[3] = 0;
    (reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->matrix_14[0]))))[2] = 0;
    (reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->matrix_14[0]))))[1] = 0;
    (reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->matrix_14[0]))))[15] = 0x3f800000u;
    (reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->matrix_14[0]))))[10] = 0x3f800000u;
    (reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->matrix_14[0]))))[5] = 0x3f800000u;
    (reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->matrix_14[0]))))[0] = 0x3f800000u;
    return self;
}
GP4_IMPL(0x0045c120, Class_005f05c8_Constructor, "thiscall(ptr[0x60]:bytes) -> i32")
