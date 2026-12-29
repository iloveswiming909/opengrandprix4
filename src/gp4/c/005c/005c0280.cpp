#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c0280 {
    uint8_t Unknown00[0x44];
    uint32_t Value44;
    uint8_t Unknown48[0xb8];
};
#pragma pack(pop)

// Constructor: resets the base part with 0x005cd290, runs the sub-object constructor 0x005c0250 on the
// member at +0x40, then stores 0x40000000 at +0x44. Returns this. (The SEH frame the compiler builds
// around the calls is not reproduced.)
// Callers can read edx after the call, so edx is passed along and returned with eax as the original leaves it.
// FUNCTION: GP4 0x005c0280
uint64_t __fastcall FUN_005c0280(Unknown_005c0280* self, uint32_t edx)  {
    uint64_t part = reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t)>(0x005cd290)(self, edx);
    part = reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t)>(0x005c0250)(reinterpret_cast<uint8_t*>(self) + 0x40, static_cast<uint32_t>(part >> 32));
    self->Value44 = 0x40000000;
    return (part & 0xffffffff00000000u) | reinterpret_cast<uint32_t>(self);
}
GP4_IMPL(0x005c0280, FUN_005c0280, "thiscall(ptr[0x100]:bytes) -> u32")
