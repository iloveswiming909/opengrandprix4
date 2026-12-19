#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Node_0049f300 {
    uint8_t Unknown00[0x14];
    int32_t Key14;
    uint8_t Unknown18[0x50];
    Node_0049f300* Prev68;
    Node_0049f300* Next6c;
};
struct Unknown_0049f300 {
    uint8_t Unknown00[0xc];
    Node_0049f300* Nodes;
    uint8_t Unknown10[0x24];
    Node_0049f300 Heads34[1];
};
#pragma pack(pop)

// Moves node `index` from its current list to the list of head `key` (-1: unlinks only). Callers read
// eax (the node offset) and edx (the node, or the head's record base when it was relinked).
// FUNCTION: GP4 0x0049f300
void __cdecl FUN_0049f300(gp4::Regs* r, int index, int key) {
    Unknown_0049f300* self = reinterpret_cast<Unknown_0049f300*>(r->ecx);
    int offset = index * 0x70;
    Node_0049f300* node = (Node_0049f300*)((uint8_t*)self->Nodes + offset);
    uint32_t edx = (uint32_t)(uintptr_t)node;
    if (node->Key14 != key) {
        if (node->Prev68 != nullptr) {
            node->Prev68->Next6c = node->Next6c;
        }
        node = (Node_0049f300*)((uint8_t*)self->Nodes + offset);
        edx = (uint32_t)(uintptr_t)node;
        if (node->Next6c != nullptr) {
            node->Next6c->Prev68 = node->Prev68;
            edx = (uint32_t)(uintptr_t)node->Prev68;
        }
        if (key != -1) {
            uint8_t* base = (uint8_t*)self + key * 0x70;
            Node_0049f300* head = (Node_0049f300*)(base + 0x34);
            edx = (uint32_t)(uintptr_t)base;
            ((Node_0049f300*)((uint8_t*)self->Nodes + offset))->Prev68 = head;
            ((Node_0049f300*)((uint8_t*)self->Nodes + offset))->Next6c = head->Next6c;
            node = (Node_0049f300*)((uint8_t*)self->Nodes + offset);
            if (node->Next6c != nullptr) {
                node->Next6c->Prev68 = node;
            }
            head->Next6c = (Node_0049f300*)((uint8_t*)self->Nodes + offset);
            ((Node_0049f300*)((uint8_t*)self->Nodes + offset))->Key14 = key;
        }
    }
    r->eax = (uint32_t)offset;
    r->edx = edx;
}
GP4_IMPL(0x0049f300, FUN_0049f300, "regs(ecx:ptr[0x300]:{0xc:ptr[0x400]:{0x14*4/0x70:i32{=0,1,2,-1}, 0x68*4/0x70:nptr[0x80]:bytes, 0x6c*4/0x70:nptr[0x80]:bytes}, 0xa0*3/0x70:nptr[0x80]:bytes}, arg0:i32[0..3], arg1:i32{=0,1,2,-1}) -> (eax, edx); pop=8")
