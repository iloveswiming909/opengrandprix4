#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Node_005bf8f0 {
    uint32_t Id00;
    uint8_t Unknown04[0x10];
    uint32_t Value14;
    uint32_t Value18;
    uint8_t Unknown1c[4];
    Node_005bf8f0* Next20;
};
struct Node2_005bf8f0 {
    uint32_t Id00;
    uint8_t Unknown04[0x10];
    void* Target14;
    Node2_005bf8f0* Next18;
};
struct Widget_005bf8f0 {
    uint8_t Unknown00[0x7c];
    uint32_t Colour7c;
    uint8_t Unknown80[0x74];
    uint8_t List0f4[0x48];
    uint32_t Value13c;
    uint8_t Unknown140[0xc];
    Node_005bf8f0* Selected14c;
    uint8_t Unknown150[0x20];
    Node_005bf8f0* Head170;
    Node2_005bf8f0* Head174;
};
#pragma pack(pop)

// Selects the first entry of the list at +0x170 (skipping entries 0x005c0200 reports nonzero for
// only when the first one is nonzero), restyles it through 0x005cf650 and activates the matching
// node of the list at +0x174. Regs routine: callers read edx as the paths leave it.
// FUNCTION: GP4 0x005bf8f0
void __cdecl FUN_005bf8f0(gp4::Regs* r) {
    Widget_005bf8f0* self = (Widget_005bf8f0*)r->ecx;
    Node_005bf8f0* head = self->Head170;
    self->Selected14c = head;
    if (!head) return;
    {
        r->ecx = (uint32_t)(uintptr_t)self;
        const uint32_t a[1] = {head->Id00};
        gp4::call_regs_stdcall(0x005c0200, *r, a);
    }
    if (r->eax & 0xff) {
        while (self->Selected14c) {
            uint32_t id = self->Selected14c->Id00;
            r->edx = id;
            r->ecx = (uint32_t)(uintptr_t)self;
            const uint32_t a[1] = {id};
            gp4::call_regs_stdcall(0x005c0200, *r, a);
            if (r->eax & 0xff) break;
            r->eax = (uint32_t)(uintptr_t)self->Selected14c->Next20;
            self->Selected14c = (Node_005bf8f0*)(uintptr_t)r->eax;
            if (!r->eax) break;
        }
    }
    Node_005bf8f0* sel = self->Selected14c;
    r->eax = (uint32_t)(uintptr_t)sel;
    if (!sel) return;
    r->edx = sel->Value14;
    r->ecx = (uint32_t)(uintptr_t)self->List0f4;
    {
        const uint32_t a[4] = {sel->Value14, sel->Value18, self->Colour7c, self->Value13c};
        gp4::call_regs_stdcall(0x005cf650, *r, a);
    }
    Node2_005bf8f0* n2 = self->Head174;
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
GP4_IMPL(0x005bf8f0, FUN_005bf8f0, "regs(ecx:ptr[0x180]:{0x170:nptr[0x28]:{0:i32{=1,2,3}, 0x14:u32{=1,2,3}, 0x18:u32, 0x20:nptr[0x28]:{0:i32{=1,2,3}, 0x14:u32{=1,2,3}, 0x18:u32, 0x20:nptr[0x28]:{0:i32{=1,2,3}, 0x14:u32{=1,2,3}, 0x18:u32, 0x20:u32{=0}}}}, 0x174:nptr[0x20]:{0:i32{=1,2,3}, 0xc:u8{=0,1}, 0x14:ptr[0x20]:{0xc:u32{=0}}, 0x18:nptr[0x20]:{0:i32{=1,2,3}, 0xc:u8{=0,1}, 0x14:ptr[0x20]:{0xc:u32{=0}}, 0x18:nptr[0x20]:{0:i32{=1,2,3}, 0xc:u8{=0,1}, 0x14:ptr[0x20]:{0xc:u32{=0}}}}}}, edx:u32) -> (edx); pop=0")
