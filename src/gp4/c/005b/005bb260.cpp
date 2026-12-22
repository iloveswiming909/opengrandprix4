#include <gp4/gp4.h>

#pragma pack(push, 1)
struct ListNode_005bb260 { uint32_t Value00; uint8_t Body04[4]; ListNode_005bb260* Next08; ListNode_005bb260* Prev0C; };
struct List_005bb260 { ListNode_005bb260* Head00; ListNode_005bb260* Tail04; uint32_t Unknown08; int32_t Count0C; };
#pragma pack(pop)

static void FreeNode(ListNode_005bb260* n) {
    gp4::thiscall_<0x005ccf30, int>(reinterpret_cast<uint8_t*>(n) + 4);
    gp4::cdecl_<0x00446a60, int>(n);
}

// Appends a node holding `value` to a bounded list (at most 0x100 nodes kept; the oldest is dropped).
// Nodes after the old tail are freed first. A regs routine: callers read edx, which is what the
// last call left (constructor or free) or the old tail; eax is likewise path-dependent.
// FUNCTION: GP4 0x005bb260
void __cdecl MenuList_AppendBounded(gp4::Regs* r, uint32_t value) {
    List_005bb260* self = reinterpret_cast<List_005bb260*>(static_cast<uintptr_t>(r->ecx));
    gp4::Regs ar = *r;
    const uint32_t size[1] = {0x10};
    gp4::call_regs_cdecl(0x00446a40, ar, size);
    ListNode_005bb260* node = reinterpret_cast<ListNode_005bb260*>(static_cast<uintptr_t>(ar.eax));
    uint32_t eax = ar.eax;
    uint32_t edx = ar.edx;
    if (node != nullptr) {
        ar.ecx = ar.eax + 4;
        gp4::call_regs(0x005bb0f0, ar);
        edx = ar.edx;
    }
    node->Value00 = value;
    node->Prev0C = self->Tail04;
    node->Next08 = nullptr;
    ListNode_005bb260* tail = self->Tail04;
    eax = reinterpret_cast<uint32_t>(tail);
    if (tail != nullptr) {
        ListNode_005bb260* p = tail->Next08;
        while (p != nullptr) {
            ListNode_005bb260* q = p->Next08;
            FreeNode(p);
            self->Count0C--;
            p = q;
        }
        tail = self->Tail04;
        edx = reinterpret_cast<uint32_t>(tail);
        tail->Next08 = node;
        self->Count0C++;
        eax = static_cast<uint32_t>(self->Count0C);
    }
    ListNode_005bb260* old = self->Head00;
    self->Tail04 = node;
    if (old == nullptr) {
        self->Head00 = node;
    } else if (self->Count0C > 0x100) {
        self->Head00 = old->Next08;
        gp4::thiscall_<0x005ccf30, int>(reinterpret_cast<uint8_t*>(old) + 4);
        gp4::Regs fr = *r;
        const uint32_t args[1] = {reinterpret_cast<uint32_t>(old)};
        gp4::call_regs_cdecl(0x00446a60, fr, args);
        eax = fr.eax;
        edx = fr.edx;
        self->Count0C--;
    }
    r->eax = eax;
    r->edx = edx;
}
GP4_IMPL(0x005bb260, MenuList_AppendBounded, "regs(ecx:ptr[0x20]:{0:nptr[0x10]:{8:nptr[0x10]:bytes}, 4:nptr[0x10]:{8:nptr[0x10]:{8:nptr[0x10]:{8:u32{=0}}}}, 0xc:i32[0xfd..0x103]}, eax:u32, edx:u32, arg0:i32) -> (eax, edx); pop=4")
