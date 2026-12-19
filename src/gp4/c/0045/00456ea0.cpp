#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);
typedef int (__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct Node_00456ea0 { int32_t Value00; Node_00456ea0* Next04; };
struct Unknown_00456ea0 {
    uint8_t Unknown00[0x208];
    int32_t Count208;
    int32_t* Array20c;
    Node_00456ea0* List210;
};
#pragma pack(pop)

// Flattens the linked list at +0x210 into a freshly allocated array at +0x20c (last node first), then frees the list.
// FUNCTION: GP4 0x00456ea0
void __fastcall FUN_00456ea0(Unknown_00456ea0* self, void* /*edx*/) {
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    int count = 0;
    for (Node_00456ea0* n = self->List210; n != nullptr; n = n->Next04) count++;
    if (self->Array20c != nullptr) {
        heapFree(getHeap(), 0, self->Array20c);
    }
    self->Array20c = nullptr;
    self->Count208 = count;
    if (count != 0) {
        self->Array20c = static_cast<int32_t*>(
            GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, count * 4));
        Node_00456ea0* n = self->List210;
        do {
            count--;
            self->Array20c[count] = n->Value00;
            n = n->Next04;
        } while (count != 0);
    }
    while (self->List210 != nullptr) {
        Node_00456ea0* n = self->List210;
        Node_00456ea0* next = n->Next04;
        heapFree(getHeap(), 0, n);
        self->List210 = next;
    }
}
GP4_IMPL(0x00456ea0, FUN_00456ea0, "thiscall(ptr[0x220]:{0x20c:u32{=0}, 0x210:nptr[16]:{0:u32[0..9], 4:nptr[16]:{0:u32[0..9], 4:nptr[16]:{0:u32[0..9], 4:u32{=0}}}}}) -> void")
