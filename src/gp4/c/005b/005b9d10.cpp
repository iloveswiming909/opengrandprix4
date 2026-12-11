#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b9d10_Node { uint32_t Value00; Unknown_005b9d10_Node* Next04; };
struct Unknown_005b9d10 { uint8_t Unknown00[0x84]; Unknown_005b9d10_Node* Head84; };
#pragma pack(pop)

// Pushes a new 8-byte node {value, next} (allocator 0x00446a40, constructor 0x005bbae0) onto the
// singly linked list at +0x84 (thiscall, ret 4). Callers read eax (the node) and ecx, which the
// SEH prologue/epilogue leaves holding the saved chain head (gp4::seh_head()).
// FUNCTION: GP4 0x005b9d10
void __cdecl FUN_005b9d10(gp4::Regs* r, uint32_t value) {
    const uint32_t seh = gp4::seh_head();
    Unknown_005b9d10* self = reinterpret_cast<Unknown_005b9d10*>(r->ecx);
    Unknown_005b9d10_Node* node = nullptr;
    void* block = reinterpret_cast<void*>(gp4::cdecl_<0x00446a40, int>(8));
    if (block != nullptr) {
        node = reinterpret_cast<Unknown_005b9d10_Node*>(gp4::thiscall_<0x005bbae0, int>(block));
    }
    node->Value00 = value;
    node->Next04 = self->Head84;
    self->Head84 = node;
    r->eax = reinterpret_cast<uint32_t>(node);
    r->ecx = seh;
}
GP4_IMPL(0x005b9d10, FUN_005b9d10, "regs(ecx:ptr[0x100]:bytes, arg0:i32) -> (eax, ecx); pop=4")
