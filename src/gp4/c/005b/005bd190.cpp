#include <gp4/gp4.h>

// Tail jump (`jmp 0x5c7b20`): forwards the object in ecx to 0x005c7b20 and returns its result.
// Callers can read edx after the call, so edx is passed along and returned with eax as the original leaves it.
// FUNCTION: GP4 0x005bd190
uint64_t __fastcall FUN_005bd190(void* self, uint32_t edx)  {
    return reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t)>(0x005c7b20)(self, edx);
}
GP4_IMPL(0x005bd190, FUN_005bd190, "thiscall(ptr[0x20]:{0xc:nptr[0x84]+4:{0:u32[0..3]}}) -> i32")
