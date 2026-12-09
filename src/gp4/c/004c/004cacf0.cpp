#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004cacf0 {
    uint32_t Vptr00;   // written by the destructor body 0x004cad20
    uint32_t Owned04;  // owned object pointer, nullable
};
#pragma pack(pop)

typedef void* (__stdcall* GetProcessHeap_t)();
typedef int32_t (__stdcall* HeapFree_t)(void*, uint32_t, void*);

// Destructor-like thiscall: runs the destructor body 0x004cad20 on self, then when the flag bit 0
// (first stack argument) is set, frees self with HeapFree(GetProcessHeap(), 0, self).
// Returns self.
// FUNCTION: GP4 0x004cacf0
int32_t __fastcall FUN_004cacf0(Unknown_004cacf0* self, void* /*edx*/, int32_t flags) {
    gp4::thiscall_<0x004cad20, void>(self);
    if ((flags & 1) != 0) {
        void* heap = GP4_IAT(GetProcessHeap_t, 0x005f02a4)();
        GP4_IAT(HeapFree_t, 0x005f02a0)(heap, 0u, self);
    }
    return static_cast<int32_t>(reinterpret_cast<uintptr_t>(self));
}
GP4_IMPL(0x004cacf0, FUN_004cacf0, "thiscall(ptr[0x10]:{4:nptr[0x20]:{0:u32{=0x005f0d14}}}, i32) -> i32")
