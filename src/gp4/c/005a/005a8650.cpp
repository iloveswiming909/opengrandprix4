#include <gp4/gp4.h>

struct Object_005a8650;
typedef int32_t(__fastcall* Slot_34)(Object_005a8650* self, void* /*edx*/, int32_t arg);

#pragma pack(push, 1)
struct Object_005a8650 { const uint32_t* Vptr00; };
struct Link_005a8650 { uint8_t Unknown00[8]; Object_005a8650* Target08; };
struct Unknown_005a8650 { uint8_t Unknown00[0xc]; Link_005a8650* Link0c; };
#pragma pack(pop)

// Tail-calls virtual slot 0x34 of the object at +0xc -> +8; returns 1 when either link is null.
// FUNCTION: GP4 0x005a8650
int32_t __fastcall FUN_005a8650(Unknown_005a8650* self, void* /*edx*/, int32_t arg) {
    if (self->Link0c == nullptr) {
        return 1;
    }
    Object_005a8650* target = self->Link0c->Target08;
    if (target == nullptr) {
        return 1;
    }
    Slot_34 fn = (Slot_34)target->Vptr00[13];
    return fn(target, nullptr, arg);
}
GP4_IMPL(0x005a8650, FUN_005a8650, "thiscall(ptr[0x10]:{0xc:nptr[0x10]:{8:nptr[0x40]:{0:ptr[0x50]:{0x34:u32{=0x0046b3c0}}}}}, i32) -> i32")
