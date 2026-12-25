#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Node_005bfe00 {
    int32_t Key00;
    int32_t Value04;
    uint8_t Unknown08[0x10];
    const Node_005bfe00* Next18;
};
struct Unknown_005bfe00 {
    uint8_t Unknown00[0x174];
    const Node_005bfe00* List174;
    uint8_t Unknown178[0x454];
    const Unknown_005bfe00* Parent5cc;
};
#pragma pack(pop)

// Follows the parent chain at +0x5cc to the root object; when `mode` is 0 and `key` is not -1, looks up the root's
// list at +0x174 (next pointer at +0x18) for the node whose first dword equals `key` and posts two records (kinds
// 6 and 0xd) for that node's dword at +4 through FUN_005b7bf0 on the object at 0xb2ea18.
// FUNCTION: GP4 0x005bfe00
void __fastcall FUN_005bfe00(const Unknown_005bfe00* self, void* /*edx*/, int32_t mode, int32_t key) {
    while (self->Parent5cc != nullptr) {
        self = self->Parent5cc;
    }
    if (mode == 0 && key != -1) {
        const Node_005bfe00* node = self->List174;
        if (node != nullptr) {
            while (node->Key00 != key) {
                node = node->Next18;
                if (node == nullptr) {
                    return;
                }
            }
            gp4::thiscall_<0x005b7bf0, void>((void*)0x00b2ea18, 6u, (uint32_t)node->Value04, 0u, 0u, 0u);
            gp4::thiscall_<0x005b7bf0, void>((void*)0x00b2ea18, 0xdu, (uint32_t)node->Value04, 0u, 0u, 0u);
        }
    }
}
GP4_IMPL(0x005bfe00, FUN_005bfe00,
         "thiscall(ptr[0x600]:{0x5cc:nptr[0x600]:{0x5cc:nptr[0x600]:{0x174:nptr[0x20]:{0:i32{=0,1,2,3}, 4:i32, 0x18:nptr[0x20]:{0:i32{=0,1,2,3}, 4:i32}}}, 0x174:nptr[0x20]:{0:i32{=0,1,2,3}, 4:i32, 0x18:nptr[0x20]:{0:i32{=0,1,2,3}, 4:i32}}}, 0x174:nptr[0x20]:{0:i32{=0,1,2,3}, 4:i32, 0x18:nptr[0x20]:{0:i32{=0,1,2,3}, 4:i32, 0x18:nptr[0x20]:{0:i32{=0,1,2,3}, 4:i32}}}}, i32{=0,1}, i32{=0,1,2,3,0xffffffff}) -> void; globals=fuzz:i32")
