#include <gp4/gp4.h>
#include <gp4/types/Class_005f0f08.h>


typedef void(__fastcall* DeletingDtor)(void* self, void* edx, uint32_t flags);

// Destructor body: stamps the two vtable pointers, deletes the owned children at +0x68, +0x6c and
// +0x70 through their vtable slot 0 (argument 1) and then runs the base destructor body 0x004d4990.
// FUNCTION: GP4 0x004d3c50
void __fastcall Class_005f0f08_Destructor(Class_005f0f08* self, void* /*edx*/) {
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = 0x005f0f08;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable_00c)))) = 0x005f0f00;
    if ((*reinterpret_cast<uint32_t***>(const_cast<void*>(static_cast<const void*>(&self->child_068)))) != nullptr) {
        reinterpret_cast<DeletingDtor>(**(*reinterpret_cast<uint32_t***>(const_cast<void*>(static_cast<const void*>(&self->child_068)))))((*reinterpret_cast<uint32_t***>(const_cast<void*>(static_cast<const void*>(&self->child_068)))), nullptr, 1);
    }
    if ((*reinterpret_cast<uint32_t***>(const_cast<void*>(static_cast<const void*>(&self->child_06c)))) != nullptr) {
        reinterpret_cast<DeletingDtor>(**(*reinterpret_cast<uint32_t***>(const_cast<void*>(static_cast<const void*>(&self->child_06c)))))((*reinterpret_cast<uint32_t***>(const_cast<void*>(static_cast<const void*>(&self->child_06c)))), nullptr, 1);
    }
    if ((*reinterpret_cast<uint32_t***>(const_cast<void*>(static_cast<const void*>(&self->child_070)))) != nullptr) {
        reinterpret_cast<DeletingDtor>(**(*reinterpret_cast<uint32_t***>(const_cast<void*>(static_cast<const void*>(&self->child_070)))))((*reinterpret_cast<uint32_t***>(const_cast<void*>(static_cast<const void*>(&self->child_070)))), nullptr, 1);
    }
    gp4::thiscall_<0x004d4990, void>(self);
}
GP4_IMPL(0x004d3c50, Class_005f0f08_Destructor, "thiscall(ptr[0x200]:{0x68:nptr[0x10]:{0:ptr[0x10]:{0:u32{=0x0046b3c0}}}, 0x6c:nptr[0x10]:{0:ptr[0x10]:{0:u32{=0x0046b3c0}}}, 0x70:nptr[0x10]:{0:ptr[0x10]:{0:u32{=0x0046b3c0}}}}) -> void")
