#include <gp4/gp4.h>
#include <gp4/types/Class_005f0580.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct ListNode {
    uint8_t Unknown00[0x44];
    ListNode* Next44;
};
#pragma pack(pop)

// Destructor body: stores the class vtable 0x005f0580 at +0 and frees every block of the list
// headed at +4 (next pointer at +0x44).
// FUNCTION: GP4 0x00459880
int __fastcall Class_005f0580_Destructor(Class_005f0580* self) {
    HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    ListNode* node = (*reinterpret_cast<ListNode**>(const_cast<void*>(static_cast<const void*>(&self->head_04))));
    int result = (int)node;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = 0x005f0580;
    if (node != nullptr) {
        ListNode* next;
        do {
            node = (*reinterpret_cast<ListNode**>(const_cast<void*>(static_cast<const void*>(&self->head_04))));
            next = node->Next44;
            result = heapFree(getProcessHeap(), 0, node);
            (*reinterpret_cast<ListNode**>(const_cast<void*>(static_cast<const void*>(&self->head_04)))) = next;
        } while (next != nullptr);
    }
    return result;
}
GP4_IMPL(0x00459880, Class_005f0580_Destructor, "thiscall(ptr[0x10]:layout=lst_00459880) -> i32")
