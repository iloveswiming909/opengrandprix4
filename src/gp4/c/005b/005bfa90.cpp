#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Node_005bfa90 {
    uint32_t Id00;
    uint8_t Unknown04[0x10];
    uint32_t Value14;
    uint32_t Value18;
    uint8_t Unknown1c[4];
    Node_005bfa90* Next20;
    Node_005bfa90* Prev24;
};
struct Node2_005bfa90 {
    uint32_t Id00;
    uint8_t Unknown04[0x10];
    void* Target14;
    Node2_005bfa90* Next18;
};
struct Widget_005bfa90 {
    uint8_t Unknown00[0x78];
    uint32_t Colour78;
    uint32_t Colour7c;
    uint8_t Unknown80[0x74];
    uint8_t List0f4[0x44];
    uint32_t Value138;
    uint32_t Value13c;
    uint8_t Unknown140[0xc];
    Node_005bfa90* Selected14c;
    uint8_t Unknown150[0x20];
    Node_005bfa90* Head170;
    Node2_005bfa90* Head174;
};
#pragma pack(pop)

// Moves the selection to the previous entry of the list at +0x170 that 0x005c0200 does not
// exclude, restyling old and new entries through 0x005cf650. With no old selection it starts
// from the tail. Returns old id + 1 (1 with no old selection) when no entry is left, else 0
// after activating the matching node of the list at +0x174.
// Regs routine: callers read eax and ecx as the paths leave them.
// FUNCTION: GP4 0x005bfa90
void __cdecl FUN_005bfa90(gp4::Regs* r) {
    Widget_005bfa90* self = (Widget_005bfa90*)r->ecx;
    const uint32_t listPtr = (uint32_t)(uintptr_t)self->List0f4;
    uint32_t result = 1;
    Node_005bfa90* cur = self->Selected14c;
    if (cur) {
        result = cur->Id00 + 1;
        r->edx = cur->Value14;
        r->ecx = listPtr;
        const uint32_t a[4] = {cur->Value14, cur->Value18, self->Colour78, self->Value138};
        gp4::call_regs_stdcall(0x005cf650, *r, a);
        self->Selected14c = self->Selected14c->Prev24;
        r->ecx = (uint32_t)(uintptr_t)self->Selected14c;
    } else {
        self->Selected14c = self->Head170;
        r->eax = (uint32_t)(uintptr_t)self->Selected14c;
        if (self->Selected14c) {
            r->ecx = (uint32_t)(uintptr_t)self->Selected14c->Next20;
            while (r->ecx) {
                r->edx = (uint32_t)(uintptr_t)self->Selected14c;
                r->eax = (uint32_t)(uintptr_t)((Node_005bfa90*)(uintptr_t)r->edx)->Next20;
                self->Selected14c = (Node_005bfa90*)(uintptr_t)r->eax;
                r->ecx = (uint32_t)(uintptr_t)self->Selected14c->Next20;
            }
        }
    }
    r->eax = (uint32_t)(uintptr_t)self->Selected14c;
    while (r->eax) {
        r->eax = (uint32_t)(uintptr_t)self->Selected14c;
        const uint32_t id = self->Selected14c->Id00;
        r->ecx = (uint32_t)(uintptr_t)self;
        const uint32_t a[1] = {id};
        gp4::call_regs_stdcall(0x005c0200, *r, a);
        if (!(r->eax & 0xff)) break;
        r->edx = (uint32_t)(uintptr_t)self->Selected14c;
        r->eax = (uint32_t)(uintptr_t)self->Selected14c->Prev24;
        self->Selected14c = (Node_005bfa90*)(uintptr_t)r->eax;
    }
    Node_005bfa90* sel = self->Selected14c;
    r->eax = (uint32_t)(uintptr_t)sel;
    if (!sel) {
        r->eax = result;
        return;
    }
    r->edx = sel->Value14;
    r->ecx = listPtr;
    {
        const uint32_t a[4] = {sel->Value14, sel->Value18, self->Colour7c, self->Value13c};
        gp4::call_regs_stdcall(0x005cf650, *r, a);
    }
    Node2_005bfa90* n2 = self->Head174;
    r->eax = (uint32_t)(uintptr_t)n2;
    if (n2) {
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
    r->eax = 0;
}
GP4_IMPL(0x005bfa90, FUN_005bfa90, "regs(ecx:ptr[0x180]:{0x14c:nptr[0x28]:{0:i32{=1,2,3},0x14:u32{=1,2,3},0x18:u32,0x20:nptr[0x28]:{0:i32{=1,2,3},0x14:u32{=1,2,3},0x18:u32,0x20:u32{=0},0x24:u32{=0}},0x24:nptr[0x28]:{0:i32{=1,2,3},0x14:u32{=1,2,3},0x18:u32,0x20:u32{=0},0x24:nptr[0x28]:{0:i32{=1,2,3},0x14:u32{=1,2,3},0x18:u32,0x20:u32{=0},0x24:u32{=0}}}},0x170:nptr[0x28]:{0:i32{=1,2,3},0x14:u32{=1,2,3},0x18:u32,0x20:nptr[0x28]:{0:i32{=1,2,3},0x14:u32{=1,2,3},0x18:u32,0x20:nptr[0x28]:{0:i32{=1,2,3},0x14:u32{=1,2,3},0x18:u32,0x20:u32{=0},0x24:nptr[0x28]:{0:i32{=1,2,3},0x14:u32{=1,2,3},0x18:u32,0x20:u32{=0},0x24:u32{=0}}},0x24:nptr[0x28]:{0:i32{=1,2,3},0x14:u32{=1,2,3},0x18:u32,0x20:u32{=0},0x24:u32{=0}}},0x24:u32{=0}},0x174:nptr[0x20]:{0:i32{=1,2,3},0xc:u8{=0,1},0x14:ptr[0x20]:{0xc:u32{=0}},0x18:nptr[0x20]:{0:i32{=1,2,3},0xc:u8{=0,1},0x14:ptr[0x20]:{0xc:u32{=0}},0x18:nptr[0x20]:{0:i32{=1,2,3},0xc:u8{=0,1},0x14:ptr[0x20]:{0xc:u32{=0}}}}}},edx:u32) -> (eax, ecx); pop=0")
