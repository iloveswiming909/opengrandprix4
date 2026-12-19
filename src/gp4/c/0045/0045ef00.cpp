#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Object_0045ef00 {
    uint32_t Vptr00;  // stored as the constant 0x005f05f4 (vtable address)
};
#pragma pack(pop)

typedef void* (__stdcall* GetProcessHeap_t)();
typedef int32_t (__stdcall* HeapFree_t)(void*, uint32_t, void*);

// Destructor-like thiscall: stores the vtable 0x005f05f4, then when the flag bit 0 (first stack
// argument, low byte) is set, frees self with HeapFree(GetProcessHeap(), 0, self). Returns self.
// FUNCTION: GP4 0x0045ef00
int32_t __fastcall CGP4Shader_DeletingDestructor(Object_0045ef00* self, void* /*edx*/, int32_t flags) {
    self->Vptr00 = 0x005f05f4u;
    if ((flags & 1) != 0) {
        void* heap = GP4_IAT(GetProcessHeap_t, 0x005f02a4)();
        GP4_IAT(HeapFree_t, 0x005f02a0)(heap, 0u, self);
    }
    return static_cast<int32_t>(reinterpret_cast<uintptr_t>(self));
}
GP4_IMPL(0x0045ef00, CGP4Shader_DeletingDestructor, "thiscall(ptr[0x10]:bytes, i32) -> i32")
