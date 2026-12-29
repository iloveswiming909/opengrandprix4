#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c8c30 { uint8_t Unknown00[0x4c]; uint8_t Flag4c; uint8_t Unknown4d[0xb3]; };
#pragma pack(pop)

// Releases the held DirectInput device through 0x005c8c00, then sets the byte at +0x4c to 1.
// Callers can read edx after the call, so edx is passed along and returned with eax as the original leaves it.
// FUNCTION: GP4 0x005c8c30
uint64_t __fastcall FUN_005c8c30(Unknown_005c8c30* self, uint32_t edx)  {
    const uint64_t released = reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t)>(0x005c8c00)(self, edx);
    self->Flag4c = 1;
    return released;
}
GP4_IMPL(0x005c8c30, FUN_005c8c30, "thiscall(ptr[0x100]:{4:nptr[16]:com=IDirectInputDevice8A}) -> void; gfields={0x00b2e80c:u32{=0,1,1}}")
