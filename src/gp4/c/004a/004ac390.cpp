#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)();
typedef int (__stdcall* HeapFree_t)(void*, uint32_t, void*);

#pragma pack(push, 1)
struct Unknown_004ac390_node {
    uint8_t Unknown00[0x230];
    Unknown_004ac390_node* Next230;
};
struct Unknown_004ac390 {
    uint8_t Unknown00[0x18];
    Unknown_004ac390_node* Head18;
};
#pragma pack(pop)

// Frees the node list at this+0x18, reading each node's link after it has been freed.
// FUNCTION: GP4 0x004ac390
void __fastcall FUN_004ac390(Unknown_004ac390* self, void* /*edx*/) {
    if (self->Head18 != nullptr) {
        const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
        const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
        do {
            heapFree(getProcessHeap(), 0, self->Head18);
            self->Head18 = self->Head18->Next230;
        } while (self->Head18 != nullptr);
    }
    self->Head18 = nullptr;
}
GP4_IMPL(0x004ac390, FUN_004ac390, "thiscall(ptr[0x20]:{0x18:nptr[0x240]:{0x230:nptr[0x240]:{0x230:nptr[0x240]:{0x230:u32{=0}}}}}) -> void")
