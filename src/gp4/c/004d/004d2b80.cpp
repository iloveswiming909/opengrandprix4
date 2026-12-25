#include <gp4/gp4.h>
#include <gp4/types/Class_005f0eec.h>


typedef void(__fastcall* DeletingDtor)(void* self, void* edx, uint32_t flags);

// Destructor body: stamps the two vtable pointers, deletes the owned children at +0x9c and +0xa0
// through their vtable slot 0 (argument 1) and then runs the base destructor body 0x004d4990.
// FUNCTION: GP4 0x004d2b80
void __fastcall Class_005f0eec_Destructor(Class_005f0eec* self, void* /*edx*/) {
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = 0x005f0eec;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable_00c)))) = 0x005f0ee4;
    if ((*reinterpret_cast<uint32_t***>(const_cast<void*>(static_cast<const void*>(&self->held_09c)))) != nullptr) {
        reinterpret_cast<DeletingDtor>(**(*reinterpret_cast<uint32_t***>(const_cast<void*>(static_cast<const void*>(&self->held_09c)))))((*reinterpret_cast<uint32_t***>(const_cast<void*>(static_cast<const void*>(&self->held_09c)))), nullptr, 1);
    }
    if ((*reinterpret_cast<uint32_t***>(const_cast<void*>(static_cast<const void*>(&self->held_0a0)))) != nullptr) {
        reinterpret_cast<DeletingDtor>(**(*reinterpret_cast<uint32_t***>(const_cast<void*>(static_cast<const void*>(&self->held_0a0)))))((*reinterpret_cast<uint32_t***>(const_cast<void*>(static_cast<const void*>(&self->held_0a0)))), nullptr, 1);
    }
    gp4::thiscall_<0x004d4990, void>(self);
}
GP4_IMPL(0x004d2b80, Class_005f0eec_Destructor, "thiscall(ptr[0x200]:{0x9c:nptr[0x10]:{0:ptr[0x10]:{0:u32{=0x0046b3c0}}}, 0xa0:nptr[0x10]:{0:ptr[0x10]:{0:u32{=0x0046b3c0}}}}) -> void")
