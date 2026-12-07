#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005bb100_Node {
    uint8_t Unknown00[8];
    Unknown_005bb100_Node* Next08;
};
struct Unknown_005bb100 {
    Unknown_005bb100_Node* Head00;
};
#pragma pack(pop)

// Walks the list headed at +0 (next link at +8): for every node runs 0x005ae990 on it and frees it (0x00446a60).
// FUNCTION: GP4 0x005bb100
void __fastcall FUN_005bb100(Unknown_005bb100* self, void* /*edx*/) {
    Unknown_005bb100_Node* node = self->Head00;
    if (node != nullptr) {
        do {
            Unknown_005bb100_Node* next = node->Next08;
            if (node != nullptr) {
                gp4::thiscall_<0x005ae990, void>(node);
                gp4::cdecl_<0x00446a60, int>(node);
            }
            node = next;
        } while (node != nullptr);
    }
}
GP4_IMPL(0x005bb100, FUN_005bb100, "thiscall(ptr[0x10]:{0:nptr[0x20]:{8:nptr[0x20]:{8:nptr[0x20]:{8:u32{=0}}}}}) -> void")
