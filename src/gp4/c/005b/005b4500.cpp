#include <gp4/gp4.h>

#pragma pack(push, 1)
struct QueueNode_005b4500 {
    QueueNode_005b4500* next;
    uint16_t word04;
    uint16_t word06;
    uint32_t block08[6];
    uint8_t* data20;
    uint32_t size24;
};
#pragma pack(pop)

#define g_queueTail GP4_GLOBAL(QueueNode_005b4500*, 0x00b2dce4)
#define g_queueHead GP4_GLOBAL(QueueNode_005b4500*, 0x00b2dce8)

// Body: returns the old tail (0 for an empty list); *edxp gets what the original leaves in edx.
static __declspec(noinline) uint32_t AppendNode(uint32_t a, uint32_t b, const uint32_t* block,
                                                const uint8_t* data, uint32_t size, uint32_t* edxp) {
    QueueNode_005b4500* node = gp4::cdecl_<0x00446a40, QueueNode_005b4500*>(0x28);
    if (node != nullptr) {
        node = gp4::thiscall_<0x005b44d0, QueueNode_005b4500*>(node);
    }
    node->word04 = static_cast<uint16_t>(a);
    node->word06 = static_cast<uint16_t>(b);
    if (block != nullptr) {
        for (int i = 0; i < 6; i++) {
            node->block08[i] = block[i];
        }
    }
    uint32_t edx = data != nullptr ? 1u : 0u;
    if (size != 0 && data != nullptr) {
        // The allocator leaves edx as HeapAlloc left it; the original keeps that when it fails.
        gp4::Regs ar = {};
        const uint32_t args[1] = {size};
        gp4::call_regs_cdecl(0x00446a40, ar, args);
        uint8_t* copy = reinterpret_cast<uint8_t*>(ar.eax);
        edx = ar.edx;
        node->data20 = copy;
        if (copy != nullptr) {
            for (uint32_t i = 0; i < size; i++) {
                copy[i] = data[i];
            }
            edx = size;
        }
        node->size24 = size;
    }
    node->next = nullptr;
    *edxp = edx;
    if (g_queueHead == nullptr) {
        g_queueHead = node;
        g_queueTail = node;
        return 0;
    }
    QueueNode_005b4500* tail = g_queueTail;
    if (tail != nullptr) {
        tail->next = node;
        g_queueTail = node;
    }
    return reinterpret_cast<uint32_t>(tail);
}

// Allocates and clears a 0x28-byte node, fills in two words, an optional 24-byte block and an optional
// copied buffer, then appends it to the global singly linked list (head 0xb2dce8, tail 0xb2dce4).
// A regs routine: callers read eax (the old tail, 0 for an empty list) and edx (1/0 for a buffer
// given, or the copied size, or the allocator's edx when the copy allocation fails).
// FUNCTION: GP4 0x005b4500
void __cdecl FUN_005b4500(gp4::Regs* r, uint32_t a, uint32_t b, const uint32_t* block, const uint8_t* data, uint32_t size) {
    uint32_t edx = 0;
    r->eax = AppendNode(a, b, block, data, size, &edx);
    r->edx = edx;
}
GP4_IMPL(0x005b4500, FUN_005b4500, "regs(arg0:u32[0..0xffff], arg1:u32[0..0xffff], arg2:nptr[0x40]:bytes, arg3:nptr[0x40]:bytes, arg4:u32[0..0x40]) -> (eax, edx); pop=0; allocfail=@2; gfields={0x00b2dce8:nptr[0x40]:{0:u32{=0}}, 0x00b2dce4:nptr[0x40]:{0:u32{=0}}}")
