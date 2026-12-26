#include <gp4/gp4.h>
#include <gp4/types/Class_005f0f20.h>


// FUNCTION: GP4 0x004d3d60
int __fastcall Class_005f0f20_Destructor(Class_005f0f20* self, void* /*edx*/) {
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = 0x005f0f20;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable_00c)))) = 0x005f0f18;
    return gp4::thiscall_<0x004d4990, int>(self);
}
GP4_IMPL(0x004d3d60, Class_005f0f20_Destructor, "thiscall(ptr[0x80]:{0x54:u32{=0}, 0x5c:u32{=0}, 0x60:ptr[0x40]:bytes}) -> i32")
