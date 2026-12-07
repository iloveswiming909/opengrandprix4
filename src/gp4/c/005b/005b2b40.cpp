#include <gp4/gp4.h>

struct Object_005b2b40;
typedef void(__thiscall* Slot_2c)(void* self, int32_t arg);

#pragma pack(push, 1)
struct Object_005b2b40 { const uint32_t* Vptr00; };
struct Unknown_005b2b40 { uint8_t Unknown00[0x1c]; Object_005b2b40* Target1c; uint8_t Unknown20[0xe0]; };
#pragma pack(pop)

// Releases the owned object at +0x1c through its virtual method at +0x2c (argument 1), then clears the pointer.
// FUNCTION: GP4 0x005b2b40
void __fastcall FUN_005b2b40(Unknown_005b2b40* self, void* /*edx*/) {
    Object_005b2b40* target = self->Target1c;
    if (target) {
        ((Slot_2c)target->Vptr00[0x2c / 4])(target, 1);
    }
    self->Target1c = nullptr;
}
GP4_IMPL(0x005b2b40, FUN_005b2b40, "thiscall(ptr[0x100]:{0x1c:nptr[0x40]:{0:ptr[0x40]:{0x2c:u32{=0x0046b3c0,0x0046b380}}}}) -> void")
