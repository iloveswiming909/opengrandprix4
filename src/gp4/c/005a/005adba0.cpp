#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005adba0 { uint8_t Unknown00[0x4c]; int32_t State4c; uint8_t Unknown50[0x180]; void** Object1d0; };
#pragma pack(pop)

typedef int32_t(__stdcall* Slot44)(void* obj);

// Runs 0x005a9410, then when the state at +0x4c is 4 calls the COM-style method at vtable +0x44 of the object
// at +0x1d0 (returns 0xbbf if there is none); finally runs 0x005a9d90 and returns 0.
// FUNCTION: GP4 0x005adba0
int32_t __fastcall FUN_005adba0(Unknown_005adba0* self, void* /*edx*/) {
    gp4::thiscall_<0x005a9410, void>(self);
    if (self->State4c == 4) {
        void** obj = self->Object1d0;
        if (obj == nullptr) {
            return 0xbbf;
        }
        ((Slot44)((void**)obj[0])[0x44 / 4])(obj);
    }
    gp4::thiscall_<0x005a9d90, void>(self);
    return 0;
}
GP4_IMPL(0x005adba0, FUN_005adba0, "thiscall(ptr[656]:{0:ptr[0x200]:{0xe8:u32{=0x005cb680}, 0xec:u32{=0x005cb680}, 0xf0:u32{=0x005cb680}}, 0x4c:i32{=0,4}, 0x1d0:nptr[0x40]:{0:ptr[0x100]:{0x44:u32{=0x0046b3c0}}}}) -> i32")
