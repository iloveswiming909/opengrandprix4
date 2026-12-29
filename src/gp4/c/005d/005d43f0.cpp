#include <gp4/gp4.h>

// Forwards (tail jump) to 0x005da780 on the sub-object at +0xe0: ecx is advanced by 0xe0 and nothing else changes.
// Callers can read edx after the call, so edx is passed along and returned with eax as the original leaves it.
// FUNCTION: GP4 0x005d43f0
uint64_t __fastcall FUN_005d43f0(void* self, uint32_t edx)  {
    return reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t)>(0x005da780)(static_cast<uint8_t*>(self) + 0xe0, edx);
}
GP4_IMPL(0x005d43f0, FUN_005d43f0, "thiscall(ptr[0x140]:bytes) -> void")
