#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Node_005d2050 {
    uint8_t Unknown00[4];
    int32_t Value04;
    Node_005d2050* Next08;
    Node_005d2050* Prev0c;
    uint8_t Unknown10[0x6c];
};
struct Unknown_005d2050 {
    int32_t Count00;
    int32_t Value04;
    uint8_t Unknown08[4];
    Node_005d2050* Nodes0c;
    Node_005d2050* Last10;
};
#pragma pack(pop)

// Allocates `count` 0x7c-byte nodes (constructed by 0x005d0890), links them into a list.
// FUNCTION: GP4 0x005d2050
uint8_t __fastcall MenuElement_InsertNode(Unknown_005d2050* self, void* /*edx*/, int32_t arg, int32_t count) {
    self->Nodes0c = nullptr;
    self->Count00 = count;
    if (count <= 0) {
        return 0;
    }
    int32_t* block = (int32_t*)gp4::cdecl_<0x00446a40, int32_t>(count * 0x7c + 4);
    Node_005d2050* nodes = nullptr;
    if (block != nullptr) {
        nodes = (Node_005d2050*)(block + 1);
        *block = count;
        gp4::stdcall_<0x005dbb2e, int32_t>((int32_t)nodes, 0x7c, count, 0x005d0890, 0x005d08f0);
    }
    self->Nodes0c = nodes;
    for (int32_t i = 0; i < self->Count00; i++) {
        Node_005d2050* node = (Node_005d2050*)((uint8_t*)self->Nodes0c + i * 0x7c);
        node->Value04 = self->Value04;
        gp4::thiscall_<0x005d1ae0, int32_t>(node, arg);
        if (self->Last10 != nullptr) {
            node->Prev0c = self->Last10;
            self->Last10->Next08 = node;
        }
        self->Last10 = node;
    }
    return 1;
}
GP4_IMPL(0x005d2050, MenuElement_InsertNode, "thiscall(ptr[0x100]:{0xc:u32{=0}, 0x10:nptr[0x40]:bytes}, i32[0..7], i32[-1..3]) -> u8")
