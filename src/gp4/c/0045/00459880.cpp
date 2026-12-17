#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct ListNode {
    uint8_t Unknown00[0x44];
    ListNode* Next44;
};
struct Unknown_00459880 {
    uint32_t Vtable00;
    ListNode* First04;
};
#pragma pack(pop)

// Destructor body: stores the class vtable 0x005f0580 at +0 and frees every block of the list
// headed at +4 (next pointer at +0x44).
// FUNCTION: GP4 0x00459880
int __fastcall FUN_00459880(Unknown_00459880* self) {
    HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    ListNode* node = self->First04;
    int result = (int)node;
    self->Vtable00 = 0x005f0580;
    if (node != nullptr) {
        ListNode* next;
        do {
            node = self->First04;
            next = node->Next44;
            result = heapFree(getProcessHeap(), 0, node);
            self->First04 = next;
        } while (next != nullptr);
    }
    return result;
}
GP4_IMPL(0x00459880, FUN_00459880, "thiscall(ptr[0x10]:layout=lst_00459880) -> i32")
