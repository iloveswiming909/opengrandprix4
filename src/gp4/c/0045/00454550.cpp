#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);
typedef void*(__stdcall* HeapReAlloc_t)(void* heap, uint32_t flags, void* mem, uint32_t size);

#pragma pack(push, 1)
struct Unknown_454550 {
    uint8_t Unknown00[0x200];
    uint32_t Count200;
    uint32_t* Items204;   // heap array of dwords, new slots filled with -1
};
#pragma pack(pop)

// Grows the dword array by `extra` entries (allocating or reallocating), fills the new entries
// with 0xffffffff and returns the previous count.
// FUNCTION: GP4 0x00454550
uint32_t __fastcall FUN_00454550(Unknown_454550* self, void* /*edx*/, int extra) {
    uint32_t oldCount = self->Count200;
    uint32_t i = oldCount;
    self->Count200 = extra + oldCount;
    if (self->Items204 == nullptr) {
        self->Items204 = (uint32_t*)GP4_IAT(HeapAlloc_t, 0x005f02a8)(
            GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self->Count200 * 4);
    } else {
        self->Items204 = (uint32_t*)GP4_IAT(HeapReAlloc_t, 0x005f029c)(
            GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self->Items204, self->Count200 * 4);
    }
    if (i < self->Count200) {
        do {
            i++;
            self->Items204[i - 1] = 0xffffffff;
        } while (i < self->Count200);
    }
    return oldCount;
}
GP4_IMPL(0x00454550, FUN_00454550, "thiscall(ptr[0x210]:{0x200:u32[0..6], 0x204:nptr[0x40]:bytes@heap}, i32[0..6]) -> i32")
