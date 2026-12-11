#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

#pragma pack(push, 1)
struct Node_00456f50 { int32_t Value00; Node_00456f50* Next04; };
struct Inner_00456f50 { uint8_t Unknown00[0x28]; int32_t* Table28; };
struct Owner_00456f50 { uint8_t Unknown00[4]; Inner_00456f50* Inner04; };
struct Unknown_00456f50 {
    uint8_t Unknown00[0x1ac];
    Owner_00456f50* Owner1ac;
    uint8_t Unknown1b0[0x64];
    Node_00456f50* List214;
};
#pragma pack(pop)

// Pushes `index` on the singly linked list at +0x214 (8-byte process-heap node, skipped when the allocation
// fails); when `bump` is set and index != -1 increments the first dword of the 0x54-byte record `index` of the
// table at +0x1ac -> +4 -> +0x28. Callers read eax: it is the (pointer or) flag value left by the original.
// FUNCTION: GP4 0x00456f50
int32_t __fastcall FUN_00456f50(Unknown_00456f50* self, void* /*edx*/, int32_t index, char bump) {
    Node_00456f50* node = static_cast<Node_00456f50*>(
        GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, 8));
    if (node != nullptr) {
        node->Value00 = index;
        node->Next04 = self->List214;
        self->List214 = node;
    }
    // eax at exit: the record address when bumped, else the node pointer with its low byte replaced by `bump`.
    int32_t result = (int32_t)(((uint32_t)node & 0xffffff00u) | (uint8_t)bump);
    if (bump != 0 && index != -1) {
        int32_t* count = reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(self->Owner1ac->Inner04->Table28) + index * 0x54);
        *count = *count + 1;
        result = (int32_t)(uint32_t)count;
    }
    return result;
}
GP4_IMPL(0x00456f50, FUN_00456f50, "thiscall(ptr[0x240]:{0x1ac:ptr[0x20]:{4:ptr[0x40]:{0x28:ptr[0x400]:bytes}}}, i32[-1..5], u8{=0,1}) -> i32; allocfail=1")
