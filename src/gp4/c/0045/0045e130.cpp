#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0045e130 {
    uint8_t Unknown00[8];
    int32_t count8;    // offset 0x8
    void* ptrC;        // offset 0xc
    int32_t count10;   // offset 0x10
    void* ptr14;       // offset 0x14
};
#pragma pack(pop)

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);
typedef void*(__stdcall* HeapReAlloc_t)(void* heap, uint32_t flags, void* mem, uint32_t size);

static void* Resize_0045e130(void* mem, uint32_t size) {
    void* heap = GP4_IAT(GetProcessHeap_t, 0x005f02a4)();
    if (mem == 0) {
        return GP4_IAT(HeapAlloc_t, 0x005f02a8)(heap, 0, size);
    }
    return GP4_IAT(HeapReAlloc_t, 0x005f029c)(heap, 0, mem, size);
}

// Takes the next free slot of a block array and returns its index. A block holds eight slots: when all blocks
// are full, both arrays (0xe0 and 0x20 bytes per block) grow by one block.
// FUNCTION: GP4 0x0045e130
int32_t __fastcall FUN_0045e130(Unknown_0045e130* self) {
    if (self->count8 == self->count10 * 8) {
        self->count10++;
        self->ptrC = Resize_0045e130(self->ptrC, static_cast<uint32_t>(self->count10) * 0xe0);
        self->ptr14 = Resize_0045e130(self->ptr14, static_cast<uint32_t>(self->count10) * 0x20);
    }
    return self->count8++;
}
GP4_IMPL(0x0045e130, FUN_0045e130,
         "thiscall(ptr[0x18]:{8:i32{=0,8,16,16,3,24}, 0xc:nptr[0xe0]:bytes@heap, 0x10:i32{=0,1,2,2,3}, 0x14:nptr[0x20]:bytes@heap}) -> i32")
