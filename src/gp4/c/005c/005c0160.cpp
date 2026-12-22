#include <gp4/gp4.h>

#pragma pack(push, 1)
struct IdNode_005c0160 {
    uint32_t Id00;
    uint32_t Key04;
    uint8_t Unknown08[4];
    uint8_t Active0c;
    uint8_t Unknown0d[0xb];
    IdNode_005c0160* Next18;
};
struct StyleNode_005c0160 {
    uint32_t Id00;
    uint8_t Unknown04[0xc];
    uint32_t Value10;
    uint32_t Value14;
    uint32_t Value18;
    uint8_t Unknown1c[4];
    StyleNode_005c0160* Next20;
};
struct Widget_005c0160 {
    uint8_t Unknown00[0x78];
    uint32_t Colour78;
    uint8_t Unknown7c[0xbc];
    uint32_t Value138;
    uint8_t Unknown13c[0x34];
    StyleNode_005c0160* Styles170;
    IdNode_005c0160* Nodes174;
};
#pragma pack(pop)

// Finds the node with key `key` in the list at +0x174 and its style node (same id) in the list at
// +0x170, then restyles the style node through 0x005cf650 (list at +0xf4): `highlight` 0 gives
// the colour with 0x44 in the top byte and marks the node active, nonzero restores the colour and
// clears it. Regs routine: callers read the eax/edx left behind.
// FUNCTION: GP4 0x005c0160
void __cdecl Menu_FindKeyAndStyle(gp4::Regs* r, int32_t key, int32_t highlight) {
    Widget_005c0160* self = (Widget_005c0160*)r->ecx;
    IdNode_005c0160* node = self->Nodes174;
    while (node != nullptr && node->Key04 != (uint32_t)key) {
        node = node->Next18;
    }
    StyleNode_005c0160* style = self->Styles170;
    r->eax = (uint32_t)(uintptr_t)style;
    if (style != nullptr) {
        r->edx = node->Id00;
        while (style->Id00 != node->Id00) {
            style = style->Next20;
            if (style == nullptr) break;
        }
        r->eax = (uint32_t)(uintptr_t)style;
    }
    if (node == nullptr) return;
    r->edx = (r->edx & 0xffffff00u) | (uint8_t)highlight;
    if ((uint8_t)highlight != 0) {
        if (style != nullptr) {
            r->edx = self->Colour78;
            r->eax = style->Value14;
            r->ecx = (uint32_t)(uintptr_t)self + 0xf4;
            const uint32_t args[4] = {style->Value14, style->Value18, self->Colour78, self->Value138};
            gp4::call_regs_stdcall(0x005cf650, *r, args);
        }
        node->Active0c = 0;
        return;
    }
    if (style != nullptr) {
        const uint32_t colour = (self->Colour78 & 0xffffff) + 0x44000000;
        r->edx = colour;
        r->eax = style->Value14;
        r->ecx = (uint32_t)(uintptr_t)self + 0xf4;
        const uint32_t args[4] = {style->Value14, style->Value18, colour, self->Value138};
        gp4::call_regs_stdcall(0x005cf650, *r, args);
    }
    node->Active0c = 1;
}
GP4_IMPL(0x005c0160, Menu_FindKeyAndStyle, "regs(ecx:ptr[0x180]:{0xfc:nptr[0x60]:{0:u32{=1,2}, 0x50:nptr[0x60]:{0:u32{=1,2}, 0x50:nptr[0x60]:{0:u32{=1,2}, 0x50:u32{=0}}}}, 0x170:nptr[0x30]:{0:u32{=1,2,3}, 0x14:u32{=1,2,3}, 0x20:nptr[0x30]:{0:u32{=1,2,3}, 0x14:u32{=1,2,3}, 0x20:u32{=0}}}, 0x174:nptr[0x20]:{0:u32{=1,2,3}, 4:u32{=1,2,3}, 0x18:nptr[0x20]:{0:u32{=1,2,3}, 4:u32{=1,2,3}, 0x18:u32{=0}}}}, edx:u32, arg0:i32{=1,2,3}, arg1:u32{=0,1,0x101}) -> (eax, edx); pop=8")
