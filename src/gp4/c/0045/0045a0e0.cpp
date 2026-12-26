#include <gp4/gp4.h>
#include <gp4/types/Class_005f0588.h>


typedef void*(__stdcall* GetProcessHeap_t)(void);
typedef int(__stdcall* HeapFree_t)(void*, uint32_t, void*);

// Destructor body: sets the vtable pointer to 0x005f0588 and frees the heap block at +4, clearing +4 and +8.
// eax leaves holding what HeapFree returned, or 0 (the null block pointer) when there was nothing to free.
// FUNCTION: GP4 0x0045a0e0
int32_t __fastcall Class_005f0588_Destructor(Class_005f0588* self, void* /*edx*/) {
    void* mem = self->owned_04;
    int32_t result = 0;
    (*reinterpret_cast<void**>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = reinterpret_cast<void*>(0x005f0588);
    if (mem != nullptr) {
        HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
        GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
        result = heapFree(getHeap(), 0, mem);
        self->owned_04 = nullptr;
        self->field_08 = 0;
    }
    return result;
}
GP4_IMPL(0x0045a0e0, Class_005f0588_Destructor, "thiscall(ptr[0x10]:{4:nptr[0x40]:bytes, 8:u32}) -> i32")
