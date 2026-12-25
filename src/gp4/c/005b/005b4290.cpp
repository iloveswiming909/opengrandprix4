#include <gp4/gp4.h>
#include <gp4/types/Class_005fa05c.h>

#pragma pack(push, 1)
struct Unknown_005b4290_Target { const uint32_t* Vtable00; };
#pragma pack(pop)

typedef int32_t (__fastcall *Unknown_005b4290_Slot2c)(Unknown_005b4290_Target* self, void* edx, int32_t arg);

// Destructor body: resets the vtable pointer and, when an object is held at +0xc, calls its virtual slot 0x2c
// with 1 (the object's release/delete) and clears the pointer.
// FUNCTION: GP4 0x005b4290
void __fastcall Class_005fa05c_Destructor(Class_005fa05c* self, void* /*edx*/) {
    Unknown_005b4290_Target* target = (*reinterpret_cast<Unknown_005b4290_Target**>(const_cast<void*>(static_cast<const void*>(&self->table))));
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = 0x005fa05c;
    if (target != nullptr) {
        Unknown_005b4290_Slot2c method = (Unknown_005b4290_Slot2c)target->Vtable00[0x2c / 4];
        method(target, nullptr, 1);
        (*reinterpret_cast<Unknown_005b4290_Target**>(const_cast<void*>(static_cast<const void*>(&self->table)))) = nullptr;
    }
}
GP4_IMPL(0x005b4290, Class_005fa05c_Destructor, "thiscall(ptr[0x20]:{0xc:nptr[0x10]:{0:ptr[0x40]:{0x2c:u32{=0x0046b3c0}}}}) -> void")
