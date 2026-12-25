#include <gp4/gp4.h>
#include <gp4/types/Class_005f0b44.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);


// Scalar deleting destructor: stores the class vtable 0x005f0b44 at +0, frees the four heap blocks
// at +0x1c, +0x18, +0x20, +0x24 when the flag at +0x10 is set, then frees the object itself when bit 0 of
// the flags argument is set. Returns this.
// FUNCTION: GP4 0x004aeca0
Class_005f0b44* __fastcall Class_005f0b44_DeletingDestructor(Class_005f0b44* self, void* /*edx*/, uint8_t flags) {
    HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    int32_t flag = self->count_010;
    self->vtable = (void*)0x005f0b44;
    if (flag != 0) {
        heapFree(getProcessHeap(), 0, self->items4_01c);
        heapFree(getProcessHeap(), 0, self->items64_018);
        heapFree(getProcessHeap(), 0, self->flags8_020);
        heapFree(getProcessHeap(), 0, self->items12_024);
    }
    if (flags & 1) {
        heapFree(getProcessHeap(), 0, self);
    }
    return self;
}
GP4_IMPL(0x004aeca0, Class_005f0b44_DeletingDestructor, "thiscall(ptr[0x30]:{0x10:u32{0,1}, 0x18:nptr[0x20]:bytes, 0x1c:nptr[0x20]:bytes, 0x20:nptr[0x20]:bytes, 0x24:nptr[0x20]:bytes}, i32) -> i32")
