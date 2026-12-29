#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c7d90 {
    uint8_t Unknown00[8];
    uint8_t Member08[0x34];
    uint8_t Member3c[0x14];
    uint8_t Member50[0x30];
};
#pragma pack(pop)

// Destructor body (the original wraps it in a compiler exception frame): runs 0x005c8c00 on the object
// (releases the DirectInput device held at +4), the empty destructor routine 0x005ae990 on the members
// at +0x50 and +0x3c, and 0x005c7940 on the member at +8 (releases its array and zeroes it).
// Callers can read edx after the call, so edx is passed along and returned with eax as the original leaves it.
// FUNCTION: GP4 0x005c7d90
uint64_t __fastcall FUN_005c7d90(Unknown_005c7d90* self, uint32_t edx)  {
    edx = static_cast<uint32_t>(reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t)>(0x005c8c00)(self, edx) >> 32);
    edx = static_cast<uint32_t>(reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t)>(0x005ae990)(self->Member50, edx) >> 32);
    edx = static_cast<uint32_t>(reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t)>(0x005ae990)(self->Member3c, edx) >> 32);
    return reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t)>(0x005c7940)(self->Member08, edx);
}
GP4_IMPL(0x005c7d90, FUN_005c7d90, "thiscall(ptr[0x80]:{4:nptr[16]:com=IDirectInputDevice8A, 0xc:nptr[0x84]+4:{0:u32[0..3]}}) -> void; gfields={0x00b2e80c:u32{=0,1,1}}")
