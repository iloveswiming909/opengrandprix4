#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)(void);
typedef int(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct Item_004e0ef0 {
    uint8_t Unknown00[0x18];
    uint32_t Unknown18;
    void* Block1c;
    uint8_t Unknown20[0x30];
};
struct Slot_004e0ef0 {
    int32_t Count;
    Item_004e0ef0* Items;
};
struct Src_004e0ef0 {
    uint8_t Unknown00[8];
    int32_t Count08;
};
#pragma pack(pop)

// Frees the item array of slot `index` (and each item's block) and reallocates it with src->Count08 zeroed items.
// FUNCTION: GP4 0x004e0ef0
void __stdcall Slot_ResetItemArray(Src_004e0ef0* src, Slot_004e0ef0* slots, int32_t index) {
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x5f02a0);
    Slot_004e0ef0* s = &slots[index];
    if (s->Items != 0) {
        for (int32_t i = 0; i < s->Count; i++) {
            void* p = s->Items[i].Block1c;
            if (p != 0) {
                heapFree(getHeap(), 0, p);
                s->Items[i].Block1c = 0;
            }
        }
        if (s->Items != 0) {
            heapFree(getHeap(), 0, s->Items);
            s->Items = 0;
        }
    }
    s->Count = src->Count08;
    s->Items = (Item_004e0ef0*)GP4_IAT(HeapAlloc_t, 0x5f02a8)(getHeap(), 0, src->Count08 * 0x50);
    for (int32_t i = 0; i < s->Count; i++) {
        s->Items[i].Block1c = 0;
        s->Items[i].Unknown18 = 0;
    }
}
GP4_IMPL(0x004e0ef0, Slot_ResetItemArray, "stdcall(ptr[0x10]:{8:i32[0..4]}, ptr[0x40]:{0:i32[0..3], 4:nptr[0x140]:{0x1c:u32{=0}}, 8:i32[0..3], 12:nptr[0x140]:{0x1c:u32{=0}}, 16:i32[0..3], 20:nptr[0x140]:{0x1c:u32{=0}}, 24:i32[0..3], 28:nptr[0x140]:{0x1c:u32{=0}}}, i32[0..3]) -> void")
