#include <gp4/gp4.h>

// Forwarder: `jmp 0x005bcbf0` with ecx passed through. 0x005bcbf0 frees the singly linked
// list headed at +0x28 of the object and clears the head; it is a registered function, so it is
// called through its original address.
// Callers can read edx after the call, so edx is passed along and returned with eax as the original leaves it.
// FUNCTION: GP4 0x005b57a0
uint64_t __fastcall FUN_005b57a0(void* self, uint32_t edx)  {
    return reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t)>(0x005bcbf0)(self, edx);
}
GP4_IMPL(0x005b57a0, FUN_005b57a0, "thiscall(ptr[0x40]:{0x28:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:u32{=0}}}}}}) -> void")
