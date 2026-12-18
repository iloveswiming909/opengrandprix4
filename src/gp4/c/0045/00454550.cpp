#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);
typedef void*(__stdcall* HeapReAlloc_t)(void* heap, uint32_t flags, void* mem, uint32_t size);

// Grows a dword array (count at +0x200, data at +0x204) by n entries on the process heap, fills the new
// entries with -1 and returns the old count.
// FUNCTION: GP4 0x00454550
uint32_t __fastcall FUN_00454550(uint8_t* self, void* /*edx*/, uint32_t n) {
    uint32_t old = *(uint32_t*)(self + 0x200);
    uint32_t* data = *(uint32_t**)(self + 0x204);
    uint32_t count = n + old;
    *(uint32_t*)(self + 0x200) = count;
    if (data == 0) {
        data = (uint32_t*)GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, count * 4);
    } else {
        data = (uint32_t*)GP4_IAT(HeapReAlloc_t, 0x005f029c)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, data, count * 4);
    }
    *(uint32_t**)(self + 0x204) = data;
    for (uint32_t i = old; i < *(uint32_t*)(self + 0x200); i++) {
        (*(uint32_t**)(self + 0x204))[i] = 0xffffffff;
    }
    return old;
}
GP4_IMPL(0x00454550, FUN_00454550, "thiscall(ptr[0x230]:{0x200:u32[0..8], 0x204:nptr[0x40]:bytes}, u32{=1}) -> i32")
