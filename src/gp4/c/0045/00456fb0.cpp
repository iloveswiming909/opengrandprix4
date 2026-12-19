#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);
typedef int (__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct Node_00456fb0 { int32_t Value00; Node_00456fb0* Next04; };
struct Unknown_00456fb0 {
    uint8_t Unknown00[0x200];
    int32_t Count200;
    int32_t* Array204;
    uint8_t Unknown208[0xc];
    Node_00456fb0* List214;
};
#pragma pack(pop)

// Flattens the linked list at +0x214 into a freshly allocated array at +0x204 (last node first), then frees the list.
// FUNCTION: GP4 0x00456fb0
void __fastcall FUN_00456fb0(Unknown_00456fb0* self, void* /*edx*/) {
    int count = 0;
    for (Node_00456fb0* n = self->List214; n != nullptr; n = n->Next04) count++;
    int32_t* old = self->Array204;
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    self->Count200 = count;
    if (old != nullptr) {
        heapFree(getHeap(), 0, old);
    }
    self->Array204 = nullptr;
    if (count != 0) {
        self->Array204 = static_cast<int32_t*>(
            GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, count * 4));
        Node_00456fb0* n = self->List214;
        do {
            count--;
            self->Array204[count] = n->Value00;
            n = n->Next04;
        } while (count != 0);
    }
    while (self->List214 != nullptr) {
        Node_00456fb0* n = self->List214;
        Node_00456fb0* next = n->Next04;
        heapFree(getHeap(), 0, n);
        self->List214 = next;
    }
}
GP4_IMPL(0x00456fb0, FUN_00456fb0, "thiscall(ptr[0x220]:{0x204:u32{=0}, 0x214:nptr[16]:{0:u32[0..9], 4:nptr[16]:{0:u32[0..9], 4:nptr[16]:{0:u32[0..9], 4:u32{=0}}}}}) -> void")
