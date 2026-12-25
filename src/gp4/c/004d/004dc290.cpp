#include <gp4/gp4.h>

#pragma pack(push, 1)
struct SortedNode {
    SortedNode* Next;
    uint8_t Unknown04[0xc];
    int32_t Key;
};
struct SortedList {
    SortedNode* Head;
    SortedNode* Tail;
    int32_t Count;
};
#pragma pack(pop)

// Inserts a node into a singly linked list ordered by ascending key.
// FUNCTION: GP4 0x004dc290
void __cdecl FUN_004dc290(SortedList* list, SortedNode* node) {
    SortedNode* prev = list->Head;
    if (prev == 0) {
        list->Count = 1;
        list->Head = node;
        list->Tail = node;
        return;
    }
    if (node->Key <= prev->Key) {
        node->Next = prev;
        list->Head = node;
        list->Count++;
        return;
    }
    SortedNode* cur = prev->Next;
    bool found = false;
    while (cur != 0 && !found) {
        if (node->Key > cur->Key) {
            prev = cur;
        } else {
            found = true;
        }
        cur = prev->Next;
    }
    if (found) {
        node->Next = prev->Next;
        prev->Next = node;
        list->Count++;
        return;
    }
    list->Tail->Next = node;
    list->Tail = node;
    list->Count++;
}
GP4_IMPL(0x004dc290, FUN_004dc290,
         "cdecl(ptr[0x10]:{0:nptr[0x18]:{0:nptr[0x18]:{0:nptr[0x18]:{0:u32{=0},0x10:i32[0..5]},0x10:i32[0..5]},0x10:i32[0..5]},4:ptr[0x18]:bytes,8:u32[0..9]}, ptr[0x18]:{0x10:i32[0..6]}) -> void")
