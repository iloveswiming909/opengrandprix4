#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)();
typedef int (__stdcall* HeapFree_t)(void*, unsigned long, void*);

static __forceinline int Release(uint8_t* self, int offset, GetProcessHeap_t getHeap, HeapFree_t heapFree) {
    void*& block = *reinterpret_cast<void**>(self + offset);
    if (block) {
        const int result = heapFree(getHeap(), 0, block);
        block = 0;
        return result;
    }
    return 0;
}

// Frees the six heap buffers the object holds at +0x17c..+0x194 and clears the pointers.
// FUNCTION: GP4 0x00467aa0
int __fastcall FUN_00467aa0(uint8_t* self) {
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    Release(self, 0x184, getHeap, heapFree);
    Release(self, 0x17c, getHeap, heapFree);
    Release(self, 0x188, getHeap, heapFree);
    Release(self, 0x18c, getHeap, heapFree);
    Release(self, 0x190, getHeap, heapFree);
    return Release(self, 0x194, getHeap, heapFree);
}
GP4_IMPL(0x00467aa0, FUN_00467aa0, "thiscall(ptr[0x1a0]:{*bytes, 0x17c*7/4:u32{=0,0x1000}}) -> i32")
