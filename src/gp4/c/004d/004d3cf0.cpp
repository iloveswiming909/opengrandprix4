#include <gp4/gp4.h>
#include <gp4/types/Class_005f0f20.h>


// Constructor: base constructor 0x004d4800 with (arg0, arg1, 0, 0, 4), stamps the two vtable
// pointers and stores arg2 at +0x68. Returns this.
// FUNCTION: GP4 0x004d3cf0
Class_005f0f20* __fastcall Class_005f0f20_Constructor(Class_005f0f20* self, void* /*edx*/, uint32_t arg0, uint32_t arg1, uint32_t arg2) {
    gp4::thiscall_<0x004d4800, int32_t>(self, arg0, arg1, 0u, 0u, 4u);
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = 0x005f0f20;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable_00c)))) = 0x005f0f18;
    self->arg_068 = arg2;
    return self;
}
GP4_IMPL(0x004d3cf0, Class_005f0f20_Constructor, "thiscall(ptr[0x200]:bytes, i32, i32, i32) -> u32")
