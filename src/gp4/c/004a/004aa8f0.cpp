#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004aa8f0 { uint32_t Vtbl00; uint8_t Unknown04[0xfc]; };
#pragma pack(pop)

typedef void* (__stdcall *GetProcessHeap_t)(void);
typedef int (__stdcall *HeapFree_t)(void*, uint32_t, void*);

// Scalar-deleting-destructor shape: stamps the class vptr 0x005f0b04 into the
// object, frees it through the process heap when bit 0 of the flag is set,
// and returns the object pointer.
// FUNCTION: GP4 0x004aa8f0
int32_t __fastcall FUN_004aa8f0(Unknown_004aa8f0* self, void* /*edx*/, uint8_t flags) {
    self->Vtbl00 = 0x005f0b04u;
    if (flags & 1) {
        void* heap = GP4_IAT(GetProcessHeap_t, 0x005f02a4)();
        GP4_IAT(HeapFree_t, 0x005f02a0)(heap, 0u, self);
    }
    return (int32_t)(uintptr_t)self;
}
GP4_IMPL(0x004aa8f0, FUN_004aa8f0, "thiscall(ptr[0x100]:bytes, i32) -> i32")
