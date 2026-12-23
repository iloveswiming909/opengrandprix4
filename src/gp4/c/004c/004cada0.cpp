#include <gp4/gp4.h>
#include <gp4/types/Class_005f0d3c.h>

typedef void* (__stdcall* GetProcessHeap_t)();
typedef int (__stdcall* HeapFree_t)(void*, uint32_t, void*);

// Deleting destructor: stamps the vtable 0x005f0d3c, frees self from the process heap when bit 0
// of the flag byte is set, and returns self.
// FUNCTION: GP4 0x004cada0
int32_t __fastcall FUN_004cada0(Class_005f0d3c* self, void* /*edx*/, int32_t flags) {
    self->vtable = reinterpret_cast<const void*>(0x005f0d3c);
    if ((flags & 1) != 0) {
        void* heap = GP4_IAT(GetProcessHeap_t, 0x005f02a4)();
        GP4_IAT(HeapFree_t, 0x005f02a0)(heap, 0u, self);
    }
    return reinterpret_cast<int32_t>(self);
}
GP4_IMPL(0x004cada0, FUN_004cada0, "thiscall(ptr[0x100]:bytes, i32) -> i32")
