#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004dc200_Node {
    Unknown_004dc200_Node* Next00;
    uint8_t Unknown04[0xc];
    int32_t Key10;
};
struct Unknown_004dc200_List {
    Unknown_004dc200_Node* Head00;
    Unknown_004dc200_Node* Tail04;
    int32_t Count08;
};
#pragma pack(pop)

// Inserts `node` into the ascending intrusive list by Key10, advancing head/tail and count.
// FUNCTION: GP4 0x004dc200
void __cdecl FUN_004dc200(Unknown_004dc200_List* list, Unknown_004dc200_Node* node) {
    Unknown_004dc200_Node* cur = list->Head00;
    if (cur == nullptr) {
        list->Count08 = 1;
        list->Head00 = node;
        list->Tail04 = node;
        return;
    }
    if (node->Key10 < cur->Key10) {
        node->Next00 = cur;
        list->Head00 = node;
        list->Count08 = list->Count08 + 1;
        return;
    }
    Unknown_004dc200_Node* next = cur->Next00;
    bool insertBefore = false;
    if (next != nullptr) {
        do {
            if (insertBefore) goto insert_after;
            if (node->Key10 < next->Key10) {
                insertBefore = true;
            } else {
                cur = next;
            }
            next = cur->Next00;
        } while (next != nullptr);
        if (insertBefore) {
        insert_after:
            node->Next00 = cur->Next00;
            cur->Next00 = node;
            list->Count08 = list->Count08 + 1;
            return;
        }
    }
    list->Tail04->Next00 = node;
    list->Tail04 = node;
    list->Count08 = list->Count08 + 1;
}
GP4_IMPL(0x004dc200, FUN_004dc200,
         "cdecl(ptr[0xc]:{0:nptr[0x14]:{0:nptr[0x14]:{0:nptr[0x14]:{0x10:i32}, 0x10:i32}, 0x10:i32}, "
         "4:ptr[0x14]:bytes, 8:i32}, ptr[0x14]:{0x10:i32}) -> void")
