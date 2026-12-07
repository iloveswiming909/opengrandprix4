#include <gp4/gp4.h>
#include <gp4/flags.h>

#pragma pack(push, 1)
struct Unknown_005b8ac0 { uint8_t Unknown00[0x800]; void* List800; };
struct Unknown_005b8ac0_Node { uint8_t Unknown00[0x100]; Unknown_005b8ac0_Node* Next100; };
#pragma pack(pop)

// Frees every node of the singly linked list headed at +0x800 (next pointer at +0x100 of each node):
// each node gets 0x005ae990 (a stub) then is released through 0x00446a60; the head is cleared.
// eax is left as it was on an empty list, else the result of the last 0x00446a60.
// FUNCTION: GP4 0x005b8ac0
void __cdecl FUN_005b8ac0(gp4::Regs* r) {
    Unknown_005b8ac0* self = (Unknown_005b8ac0*)r->ecx;
    Unknown_005b8ac0_Node* node = (Unknown_005b8ac0_Node*)self->List800;
    if (node == nullptr) {
        self->List800 = nullptr;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(0));
        return;
    }
    Unknown_005b8ac0_Node* next;
    do {
        next = node->Next100;
        gp4::Regs c = *r;
        c.ecx = (uint32_t)node;
        gp4::call_regs(0x005ae990, c);
        r->eax = (uint32_t)gp4::cdecl_<0x00446a60, int>(node);
        r->ecx = 0;  /* scratch registers left by the modelled HeapFree */
        r->edx = 0;
        node = next;
    } while (next != nullptr);
    self->List800 = nullptr;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(0));
}
GP4_IMPL(0x005b8ac0, FUN_005b8ac0, "regs(eax:u32, ecx:ptr[0x900]:{0x800:nptr[0x110]:{0x100:nptr[0x110]:{0x100:u32{=0}}}}) -> (eax, ecx, edx, cf, pf, af, zf, sf, of)")
