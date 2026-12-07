#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b4290_Target { const uint32_t* Vtable00; };
struct Unknown_005b4290 {
    uint32_t Vptr00;
    uint8_t Unknown04[8];
    Unknown_005b4290_Target* Target0c;
};
#pragma pack(pop)

typedef int32_t (__fastcall *Unknown_005b4290_Slot2c)(Unknown_005b4290_Target* self, void* edx, int32_t arg);

// Destructor body: resets the vtable pointer and, when an object is held at +0xc, calls its virtual slot 0x2c
// with 1 (the object's release/delete) and clears the pointer.
// FUNCTION: GP4 0x005b4290
void __fastcall FUN_005b4290(Unknown_005b4290* self, void* /*edx*/) {
    Unknown_005b4290_Target* target = self->Target0c;
    self->Vptr00 = 0x005fa05c;
    if (target != nullptr) {
        Unknown_005b4290_Slot2c method = (Unknown_005b4290_Slot2c)target->Vtable00[0x2c / 4];
        method(target, nullptr, 1);
        self->Target0c = nullptr;
    }
}
GP4_IMPL(0x005b4290, FUN_005b4290, "thiscall(ptr[0x20]:{0xc:nptr[0x10]:{0:ptr[0x40]:{0x2c:u32{=0x0046b3c0}}}}) -> void")
