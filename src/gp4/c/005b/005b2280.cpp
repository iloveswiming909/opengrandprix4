#include <gp4/gp4.h>
#include <gp4/types/Class_005f9e9c.h>


// Stores the two vtable words (0x005f9e9c at +0, 0x005f9e94 at +0xc), then tail-jumps to 0x005ab6f0 with this
// in ecx. Written as a call to that start, which returns straight to our caller.
// FUNCTION: GP4 0x005b2280
void __fastcall Class_005f9e9c_Destructor(Class_005f9e9c* self, void* /*edx*/) {
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = 0x005f9e9cu;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable_00c)))) = 0x005f9e94u;
    gp4::thiscall_<0x005ab6f0, void>(self);
}
GP4_IMPL(0x005b2280, Class_005f9e9c_Destructor, "thiscall(ptr[0x10]:bytes) -> void")
