#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Node_005b8cb0 {
    uint32_t Data00;
    uint8_t Unknown04[0xc];
    Node_005b8cb0* Next10;
};
struct List_005b8cb0 { Node_005b8cb0* Head00; };
#pragma pack(pop)

// Pops every node off the list headed at +0 (next link at +0x10): runs 0x005b8bc0 on it and frees it
// (0x00446a60); leaves the head null.
// FUNCTION: GP4 0x005b8cb0
void __fastcall FUN_005b8cb0(List_005b8cb0* self, void* /*edx*/) {
    Node_005b8cb0* node = self->Head00;
    while (node != nullptr) {
        self->Head00 = node->Next10;
        if (node != nullptr) {
            gp4::thiscall_<0x005b8bc0, void>(node);
            gp4::cdecl_<0x00446a60, int>(node);
        }
        node = self->Head00;
    }
    self->Head00 = nullptr;
}
GP4_IMPL(0x005b8cb0, FUN_005b8cb0, "thiscall(ptr[0x10]:{0:nptr[0x20]:{0:u32{=0}, 0x10:nptr[0x20]:{0:u32{=0}, 0x10:nptr[0x20]:{0:u32{=0}, 0x10:u32{=0}}}}}) -> void")
