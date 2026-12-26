#include <gp4/gp4.h>
#include <gp4/types/Class_005f0f64.h>


// Runs the base routine 0x004d6460 on the object, stamps the class vptr 0x005f0f64 and stores the
// stack argument at +0x270; returns this.
// FUNCTION: GP4 0x004d87e0
void* __fastcall Class_005f0f64_Constructor(Class_005f0f64* self, void* /*edx*/, int32_t value) {
    gp4::thiscall_<0x004d6460, void>(self);
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = 0x005f0f64u;
    self->arg_270 = (uint32_t)value;
    return self;
}
GP4_IMPL(0x004d87e0, Class_005f0f64_Constructor, "thiscall(ptr[0x280]:bytes, i32) -> i32")
