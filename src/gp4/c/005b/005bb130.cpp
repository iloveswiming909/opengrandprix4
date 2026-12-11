#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005bb130_Node {
    uint32_t Index00;
    uint32_t Unknown04;
    Unknown_005bb130_Node* Next08;
};
struct Unknown_005bb130 {
    Unknown_005bb130_Node* Head00;
    int32_t Count04[1];
};
#pragma pack(pop)

// Pushes a node for `index` on the list at +0 when the flag byte table at 0x00b304d4 says so (adding 3 to the
// counter of that index), then sets the counter to 12 when flag is nonzero, else 4.
// Callers read eax, ecx and edx afterwards, so edx comes from the allocator call (cdecl, via call_regs_cdecl).
// FUNCTION: GP4 0x005bb130
void __cdecl FUN_005bb130(gp4::Regs* r, int32_t index, int32_t flag) {
    Unknown_005bb130* self = (Unknown_005bb130*)r->ecx;
    uint32_t eax = r->eax;
    uint32_t ecx = r->ecx;
    if (GP4_ARRAY(uint8_t, 0x00b304d4)[index] != 0) {
        gp4::Regs c = *r;
        const uint32_t args[1] = {12};
        gp4::call_regs_cdecl(0x00446a40, c, args);
        Unknown_005bb130_Node* node = nullptr;
        if (c.eax != 0) {
            node = gp4::thiscall_<0x005bb0e0, Unknown_005bb130_Node*>((void*)c.eax);
        }
        r->edx = c.edx;
        node->Index00 = index;
        ecx = (uint32_t)self->Head00;
        node->Next08 = self->Head00;
        self->Head00 = node;
        self->Count04[index] += 3;
        eax = (uint32_t)node;
    }
    if ((flag & 0xff) == 0) {
        self->Count04[index] = 4;
    } else {
        self->Count04[index] = 12;
    }
    r->eax = (eax & ~0xffu) | (flag & 0xff);
    r->ecx = ecx;
}
GP4_IMPL(0x005bb130, FUN_005bb130, "regs(eax:u32, ecx:ptr[0x100]:bytes, edx:u32, arg0:u32[0..30], arg1:i32{0,1}) -> (eax, ecx, edx); pop=8; globals=fuzz:i32")
