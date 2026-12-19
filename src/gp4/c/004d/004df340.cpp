#include <gp4/gp4.h>

#define DAT_00a94e50 GP4_GLOBAL(int32_t, 0x00a94e50)

#pragma pack(push, 1)
struct SortNode_004df340 {
    SortNode_004df340* Next00;
    uint8_t Unknown04[0x10];
    float Key14;
};
struct SortList_004df340 {
    SortNode_004df340* Head00;
    SortNode_004df340* Tail04;
    int32_t Count08;
};
#pragma pack(pop)

// Inserts `node` into the singly linked list ordered by the float key at +0x14: before the head
// when its key is smaller, otherwise after the last node whose successor does not have a larger
// key. Bumps the global insert counter at 0x00a94e50.
// FUNCTION: GP4 0x004df340
void __cdecl FUN_004df340(SortList_004df340* list, SortNode_004df340* node) {
    DAT_00a94e50 = DAT_00a94e50 + 1;
    SortNode_004df340* head = list->Head00;
    if (head == nullptr) {
        list->Count08 = 1;
        list->Head00 = node;
        list->Tail04 = node;
        return;
    }
    if (node->Key14 < head->Key14) {
        node->Next00 = head;
        list->Head00 = node;
        list->Count08 = list->Count08 + 1;
        return;
    }
    SortNode_004df340* cur = head;
    SortNode_004df340* next = cur->Next00;
    while (next != nullptr) {
        if (node->Key14 < next->Key14) {
            node->Next00 = cur->Next00;
            cur->Next00 = node;
            list->Count08 = list->Count08 + 1;
            return;
        }
        cur = next;
        next = cur->Next00;
    }
    list->Tail04->Next00 = node;
    list->Tail04 = node;
    list->Count08 = list->Count08 + 1;
}
GP4_IMPL(0x004df340, FUN_004df340, "cdecl(ptr[0x10]:{0:nptr[0x20]:{0:nptr[0x20]:{0:nptr[0x20]:{0:u32{=0}, 0x14:f32{=0.5,1.0,2.0,-1.0}}, 0x14:f32{=0.5,1.0,2.0,-1.0}}, 0x14:f32{=0.5,1.0,2.0,-1.0}}, 4:ptr[0x20]:bytes, 8:u32[0..5]}, ptr[0x20]:{0x14:f32{=0.5,1.0,2.0,-1.0}}) -> void")
