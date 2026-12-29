#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c7940 {
    uint32_t Value00;
    uint32_t Array04;   // the new[]-style array released by 0x005c79e0
    uint32_t Value08;
    uint32_t Value0c;
    uint32_t Value10;
};
#pragma pack(pop)

// Releases the array stored at +4 (0x005c79e0, which also clears that pointer) and zeroes the five
// dwords at +0 .. +0x10.
// Callers can read edx after the call, so edx is passed along and returned with eax as the original leaves it.
// FUNCTION: GP4 0x005c7940
uint64_t __fastcall FUN_005c7940(Unknown_005c7940* self, uint32_t edx)  {
    const uint64_t released = reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t)>(0x005c79e0)(self, edx);
    self->Value00 = 0;
    self->Array04 = 0;
    self->Value08 = 0;
    self->Value0c = 0;
    self->Value10 = 0;
    return released & 0xffffffff00000000u;
}
GP4_IMPL(0x005c7940, FUN_005c7940, "thiscall(ptr[0x20]:{4:nptr[0x84]+4:{0:u32[0..3]}}) -> void")
