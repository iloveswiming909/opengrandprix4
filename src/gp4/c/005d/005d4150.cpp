#include <gp4/gp4.h>
#include <gp4/types/Class_005fa850.h>


// Destructor body: stores the vtable pointer 0x005fa850, runs the (empty) destructor 0x005ae990 on the
// member at +0xe0, then the base destructor body 0x005ce1a0. (The SEH frame the compiler builds around
// the calls is not reproduced.)
// FUNCTION: GP4 0x005d4150
void __fastcall Class_005fa850_Destructor(Class_005fa850* self, void* /*edx*/) {
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = 0x005fa850;
    gp4::thiscall_<0x005ae990, void>(self->unk_0e0);
    gp4::thiscall_<0x005ce1a0, void>(self);
}
GP4_IMPL(0x005d4150, Class_005fa850_Destructor, "thiscall(ptr[0x100]:{0xd0*4/4:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}}) -> void")
