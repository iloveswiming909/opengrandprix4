#include <gp4/gp4.h>

struct Object_005c11e0;
typedef uint8_t(__fastcall* Slot_58)(Object_005c11e0* self, void* /*edx*/, int32_t first, int32_t second);

#pragma pack(push, 1)
struct Object_005c11e0 { const uint32_t* Vptr00; };
struct Unknown_005c11e0 { uint8_t Unknown00[0x1c]; Object_005c11e0* Child1c; };
#pragma pack(pop)

// Forwards both stack arguments to virtual slot 0x58 of the object at +0x1c; returns 0 when it is null.
// FUNCTION: GP4 0x005c11e0
uint8_t __fastcall FUN_005c11e0(Unknown_005c11e0* self, void* /*edx*/, int32_t first, int32_t second) {
    Object_005c11e0* child = self->Child1c;
    if (child == nullptr) {
        return 0;
    }
    Slot_58 fn = (Slot_58)child->Vptr00[22];
    return fn(child, nullptr, first, second);
}
GP4_IMPL(0x005c11e0, FUN_005c11e0, "thiscall(ptr[0x30]:{0x1c:nptr[0x40]:{0:ptr[0x70]:{0x58:u32{=0x005a82a0}}}}, i32, i32) -> u8")
