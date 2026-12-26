#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

#pragma pack(push, 1)
struct Node_004598c0 {
    uint32_t Data00[0x10];
    uint32_t Refs40;
    Node_004598c0* Next44;
};
struct List_004598c0 {
    uint8_t Unknown00[4];
    Node_004598c0* First04;
    int32_t Count08;
};
#pragma pack(pop)

// Finds the list node matching rec on Data00[9], Data00[8] and the first (Data00[10] >> 8) & 0xf
// dwords; bumps that node's Refs40 and returns its index. Otherwise appends a fresh 0x48-byte
// copy of rec (Refs40 becomes 1), bumps the list count and returns the insertion index.
// FUNCTION: GP4 0x004598c0
int __fastcall FUN_004598c0(List_004598c0* self, void* /*edx*/, const uint32_t* rec, int /*unused2*/, int /*unused3*/) {
    Node_004598c0* node = self->First04;
    Node_004598c0** link = &self->First04;
    int index = 0;
    while (node != nullptr) {
        if (node->Data00[9] == rec[9] && node->Data00[8] == rec[8]) {
            const uint32_t count = (node->Data00[10] >> 8) & 0xf;
            uint32_t i = 0;
            while (i < count && node->Data00[i] == rec[i]) {
                ++i;
            }
            if (i == count) {
                node->Refs40 += 1;
                return index;
            }
        }
        link = &node->Next44;
        index += 1;
        node = node->Next44;
    }
    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    Node_004598c0* fresh = static_cast<Node_004598c0*>(heapAlloc(getProcessHeap(), 0, 0x48));
    *link = fresh;
    for (int i = 0; i < 0x10; ++i) {
        fresh->Data00[i] = rec[i];
    }
    fresh->Next44 = nullptr;
    fresh->Refs40 = 0;
    self->Count08 += 1;
    fresh->Refs40 += 1;
    return index;
}
GP4_IMPL(0x004598c0, FUN_004598c0, "thiscall(ptr[0x10]:{4:nptr[0x48]:{0:u32{=5,6},4:u32{=5,6},8:u32{=5,6},0x20:u32{=1,2},0x24:u32{=1,2},0x28:u32{=0,0x100,0x200},0x44:nptr[0x48]:{0:u32{=5,6},4:u32{=5,6},8:u32{=5,6},0x20:u32{=1,2},0x24:u32{=1,2},0x28:u32{=0,0x100,0x200},0x44:u32{=0}}},8:i32[0..4]}, ptr[0x48]:{0:u32{=5,6},4:u32{=5,6},8:u32{=5,6},0x20:u32{=1,2},0x24:u32{=1,2}}, i32, i32) -> i32")
