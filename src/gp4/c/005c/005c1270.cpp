#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c1270_Node {
    const uint32_t* Vtable00;
    uint8_t Unknown04[8];
    Unknown_005c1270_Node* Next0c;
    uint8_t Unknown10[0x20];
    int32_t Type30;
    uint8_t Unknown34[0x58];
    int32_t X8c;
    int32_t Y90;
    uint8_t Unknown94[0x68];
    int32_t ScreenIdFc;
};
struct Unknown_005c1270 {
    uint8_t Unknown00[0x18];
    Unknown_005c1270_Node* Head18;
};
#pragma pack(pop)

// Walks the control list headed at +0x18: a type 4 node recurses on the screen it names (+0xfc), any other node
// gets its vtable slot +0xc called with (+0x8c, +0x90, 0). edx is left as the last call left it.
// FUNCTION: GP4 0x005c1270
void __cdecl FUN_005c1270(gp4::Regs* r) {
    Unknown_005c1270* self = reinterpret_cast<Unknown_005c1270*>(r->ecx);
    for (Unknown_005c1270_Node* node = self->Head18; node != nullptr; node = node->Next0c) {
        gp4::Regs c = *r;
        if (node->Type30 == 4) {
            c.eax = (uint32_t)node->ScreenIdFc;
            c.ecx = GP4_ARRAY(uint32_t, 0x00b35afc)[node->ScreenIdFc];
            gp4::call_regs(0x005c1270, c);
        } else {
            c.eax = (uint32_t)node->Y90;
            c.ecx = (uint32_t)(uintptr_t)node;
            c.edx = (uint32_t)(uintptr_t)node->Vtable00;
            const uint32_t args[3] = {(uint32_t)node->X8c, (uint32_t)node->Y90, 0};
            gp4::call_regs_stdcall(node->Vtable00[0xc / 4], c, args);
        }
        r->edx = c.edx;
    }
}
#define LEAF_ "nptr[0x100]:{0:ptr[0x10]:{0xc:u32{=0x005a8350}}, 0x30:i32{=0,1}, 0xc:u32{=0}}"
GP4_IMPL(0x005c1270, FUN_005c1270, "regs(ecx:ptr[0x20]:{0x18:nptr[0x100]:{0:ptr[0x10]:{0xc:u32{=0x005a8350}}, 0x30:i32{=0,4,1}, 0xfc:i32{=0,1}, 0xc:" LEAF_ "}}, edx:u32) -> (edx); pop=0; gfields={0x00b35afc*2/4:ptr[0x20]:{0x18:" LEAF_ "}}")
