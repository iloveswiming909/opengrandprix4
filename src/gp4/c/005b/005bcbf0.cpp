#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005bcbf0_Node {
    uint8_t Unknown00[0x4c];
    Unknown_005bcbf0_Node* Next4c;
};
struct Unknown_005bcbf0 {
    uint8_t Unknown00[0x28];
    Unknown_005bcbf0_Node* Head28;
};
#pragma pack(pop)

// Frees the chain of nodes headed at +0x28 (next link at +0x4c, 0x00446a60) and clears the head; returns 0.
// FUNCTION: GP4 0x005bcbf0
int32_t __fastcall FUN_005bcbf0(Unknown_005bcbf0* self, void* /*edx*/) {
    Unknown_005bcbf0_Node* node = self->Head28;
    if (node != nullptr) {
        Unknown_005bcbf0_Node* next;
        do {
            next = node->Next4c;
            gp4::cdecl_<0x00446a60, int>(node);
            node = next;
        } while (next != nullptr);
        self->Head28 = next;
        return 0;
    }
    self->Head28 = nullptr;
    return 0;
}
GP4_IMPL(0x005bcbf0, FUN_005bcbf0, "thiscall(ptr[0x40]:{0x28:nptr[0x60]:{0x4c:nptr[0x60]:{0x4c:nptr[0x60]:{0x4c:u32{=0}}}}}) -> i32")
