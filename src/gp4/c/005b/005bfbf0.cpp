#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Node_005bfbf0 {
    int32_t Key00;
    int32_t Value04;
    uint8_t Unknown08[0x10];
    const Node_005bfbf0* Next18;
};
struct Unknown_005bfbf0 {
    uint8_t Unknown00[0x14c];
    const int32_t* KeyPtr14c;
    uint8_t Unknown150[0x24];
    const Node_005bfbf0* List174;
    uint8_t Unknown178[0x88];
};
#pragma pack(pop)

// Walks the linked list at +0x174 (next pointer at +0x18 of each node) for the node whose first dword equals the
// dword the pointer at +0x14c points to; returns that node's dword at +4, or 0 when there is no pointer, no list or
// no match.
// Callers can read edx after the call, so edx is passed along and returned with eax as the original leaves it.
// FUNCTION: GP4 0x005bfbf0
uint64_t __fastcall FUN_005bfbf0(const Unknown_005bfbf0* self, uint32_t edx)  {
    const int32_t* keyPtr = self->KeyPtr14c;
    if (keyPtr == nullptr) {
        return 0;
    }
    const Node_005bfbf0* node = self->List174;
    if (node == nullptr) {
        return static_cast<uint64_t>(reinterpret_cast<uint32_t>(keyPtr)) << 32;
    }
    const int32_t key = *keyPtr;
    do {
        if (node->Key00 == key) {
            return (static_cast<uint64_t>(static_cast<uint32_t>(key)) << 32) | static_cast<uint32_t>(node->Value04);
        }
        node = node->Next18;
    } while (node != nullptr);
    return static_cast<uint64_t>(static_cast<uint32_t>(key)) << 32;
}
GP4_IMPL(0x005bfbf0, FUN_005bfbf0, "thiscall(ptr[0x200]:{0x14c:nptr[8]:{0:i32{=0,1,2,3}}, 0x174:nptr[0x20]:{0:i32{=0,1,2,3}, 4:i32, 0x18:nptr[0x20]:{0:i32{=0,1,2,3}, 4:i32, 0x18:nptr[0x20]:{0:i32{=0,1,2,3}, 4:i32}}}}) -> i32")
