#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Target_005c2390 { uint8_t Unknown00[0x28]; int32_t Id28; uint8_t Unknown2c[0x14]; };
struct Unknown_005c2390 { uint8_t Unknown00[0x1c]; const Target_005c2390* Target1c; uint8_t Unknown20[0x20]; };
#pragma pack(pop)

// When the object at +0x1c is set and its id (+0x28) equals the argument, runs 0x005c2010 on this object
// (which detaches that target). `ret 4`.
// Callers can read edx after the call, so edx is passed along and returned with eax as the original leaves it.
// FUNCTION: GP4 0x005c2390
uint64_t __fastcall FUN_005c2390(const Unknown_005c2390* self, uint32_t edx, int32_t id)  {
    if (self->Target1c == nullptr) {
        return static_cast<uint64_t>(edx) << 32;
    }
    if (self->Target1c->Id28 != id) {
        return (static_cast<uint64_t>(static_cast<uint32_t>(id)) << 32) | static_cast<uint32_t>(self->Target1c->Id28);
    }
    return reinterpret_cast<uint64_t(__fastcall*)(const void*, uint32_t)>(0x005c2010)(self, static_cast<uint32_t>(id));
}
GP4_IMPL(0x005c2390, FUN_005c2390, "thiscall(ptr[0x40]:{0x1c:nptr[0x200]:{0:ptr[0x80]:{0x60:u32{=0x005ba060}}, 0x28:u32{=0,1,2}, 0x30:u32{=3,4,5}}}, i32{=0,1,2})-> void")
