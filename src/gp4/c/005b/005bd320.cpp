#include <gp4/gp4.h>

// Forwards its two stack arguments to 0x005c8c40 on the same object (ecx is passed through
// untouched; the first argument is pushed last, i.e. stays first).
// Callers can read edx after the call, so edx is passed along and returned with eax as the original leaves it.
// FUNCTION: GP4 0x005bd320
uint64_t __fastcall FUN_005bd320(void* self, uint32_t edx, int32_t first, int32_t second)  {
    return reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t, int32_t, int32_t)>(0x005c8c40)(self, static_cast<uint32_t>(first), first, second);
}
GP4_IMPL(0x005bd320, FUN_005bd320, "thiscall(ptr[0x100]:bytes, i32, i32) -> void")
