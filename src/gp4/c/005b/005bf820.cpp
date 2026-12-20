#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Node_005bf820 {
    uint32_t Id00;
    uint8_t Unknown04[0x10];
    uint32_t Value14;
    uint32_t Value18;
    uint8_t Unknown1c[4];
    Node_005bf820* Next20;
};
struct Node2_005bf820 {
    uint32_t Id00;
    uint8_t Unknown04[0x10];
    void* Target14;
    Node2_005bf820* Next18;
};
struct Widget_005bf820 {
    uint8_t Unknown00[0x78];
    uint32_t Colour78;
    uint32_t Colour7c;
    uint8_t Unknown80[0x74];
    uint8_t List0f4[0x44];
    uint32_t Value138;
    uint32_t Value13c;
    uint8_t Unknown140[0xc];
    Node_005bf820* Selected14c;
    uint8_t Unknown150[0x20];
    Node_005bf820* Head170;
    Node2_005bf820* Head174;
};
#pragma pack(pop)

// Selects the entry with the given id in the list at +0x170 (unless the id is excluded by 0x005c0200
// or already selected): restyles the old and new entries via 0x005cf650, then activates the matching
// node of the list at +0x174. Regs routine: callers read eax and edx as the paths leave them.
// FUNCTION: GP4 0x005bf820
void __cdecl FUN_005bf820(gp4::Regs* r, int id) {
    Widget_005bf820* self = (Widget_005bf820*)r->ecx;
    const uint32_t listPtr = (uint32_t)(uintptr_t)self->List0f4;
    {
        const uint32_t a[1] = {(uint32_t)id};
        gp4::call_regs_stdcall(0x005c0200, *r, a);
    }
    if (r->eax & 0xff) return;
    Node_005bf820* cur = self->Selected14c;
    r->eax = (uint32_t)(uintptr_t)cur;
    if (cur && (int)cur->Id00 == id) return;
    Node_005bf820* node = self->Head170;
    while (node) {
        if ((int)node->Id00 == id) break;
        node = node->Next20;
    }
    if (!node) {
        self->Selected14c = nullptr;
        return;
    }
    cur = self->Selected14c;
    r->eax = (uint32_t)(uintptr_t)cur;
    if (cur) {
        r->edx = cur->Value14;
        r->ecx = listPtr;
        const uint32_t a[4] = {cur->Value14, cur->Value18, self->Colour78, self->Value138};
        gp4::call_regs_stdcall(0x005cf650, *r, a);
    }
    self->Selected14c = node;
    r->edx = node->Value18;
    r->eax = node->Value14;
    r->ecx = listPtr;
    {
        const uint32_t a[4] = {node->Value14, node->Value18, self->Colour7c, self->Value13c};
        gp4::call_regs_stdcall(0x005cf650, *r, a);
    }
    Node2_005bf820* n2 = self->Head174;
    r->eax = (uint32_t)(uintptr_t)n2;
    if (!n2) return;
    r->ecx = self->Selected14c->Id00;
    while ((int)n2->Id00 != (int)r->ecx) {
        n2 = n2->Next18;
        r->eax = (uint32_t)(uintptr_t)n2;
        if (!n2) return;
    }
    r->ecx = (uint32_t)(uintptr_t)n2->Target14;
    const uint32_t a[2] = {0, 1};
    gp4::call_regs_stdcall(0x005d1fa0, *r, a);
}
GP4_IMPL(0x005bf820, FUN_005bf820, "regs(ecx:ptr[0x180]:{0x14c:nptr[0x20]:{0:i32{=1,2,3}, 0x14:u32{=1,2,3}, 0x18:u32}, 0x170:nptr[0x28]:{0:i32{=1,2,3}, 0x14:u32{=1,2,3}, 0x18:u32, 0x20:nptr[0x28]:{0:i32{=1,2,3}, 0x14:u32{=1,2,3}, 0x18:u32, 0x20:nptr[0x28]:{0:i32{=1,2,3}, 0x20:u32{=0}}}}, 0x174:nptr[0x20]:{0:i32{=1,2,3}, 0xc:u8{=0,1}, 0x14:ptr[0x20]:{0xc:u32{=0}}, 0x18:nptr[0x20]:{0:i32{=1,2,3}, 0xc:u8{=0,1}, 0x14:ptr[0x20]:{0xc:u32{=0}}, 0x18:nptr[0x20]:{0:i32{=1,2,3}, 0xc:u8{=0,1}, 0x14:ptr[0x20]:{0xc:u32{=0}}}}}}, edx:u32, arg0:i32{=1,2,3,4}) -> (eax, edx); pop=4")
