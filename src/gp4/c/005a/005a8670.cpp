#include <gp4/gp4.h>

struct Object_005a8670;
typedef int32_t(__fastcall* Slot_28)(Object_005a8670* self, void* /*edx*/);

#pragma pack(push, 1)
struct Object_005a8670 { const uint32_t* Vptr00; };
struct Link_005a8670 { uint8_t Unknown00[8]; Object_005a8670* Target08; };
struct Unknown_005a8670 { uint8_t Unknown00[0xc]; Link_005a8670* Link0c; uint8_t Unknown10[0xf0]; };
#pragma pack(pop)

// Calls virtual slot 0x28 of the object reached through +0xc then +8 (tail jump); returns 1 when either link is null.
// FUNCTION: GP4 0x005a8670
int32_t __fastcall FUN_005a8670(Unknown_005a8670* self, void* /*edx*/) {
    if (self->Link0c == nullptr) {
        return 1;
    }
    Object_005a8670* target = self->Link0c->Target08;
    if (target == nullptr) {
        return 1;
    }
    return ((Slot_28)target->Vptr00[0x28 / 4])(target, nullptr);
}
GP4_IMPL(0x005a8670, FUN_005a8670, "thiscall(ptr[0x10]:{0xc:nptr[0x10]:{8:nptr[0x40]:{0:ptr[0x50]:{0x28:u32{=0x005cb680}}}}}) -> i32")
