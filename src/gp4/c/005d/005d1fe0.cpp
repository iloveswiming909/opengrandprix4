#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d1fe0_Node {
    int32_t Key00;
    uint32_t Unknown04;
    uint32_t Next08;
};
struct Unknown_005d1fe0 {
    uint8_t Unknown00[9];
    uint8_t Flag09;
    uint8_t Flag0a;
    uint8_t Unknown0b;
    Unknown_005d1fe0_Node* Head0c;
};
#pragma pack(pop)

// Finds the list node with the given key, zeroes the key and calls 0x005d1e30 on the node after it.
// FUNCTION: GP4 0x005d1fe0
void __cdecl FUN_005d1fe0(gp4::Regs* r, int32_t key) {
    Unknown_005d1fe0* self = reinterpret_cast<Unknown_005d1fe0*>(r->ecx);
    Unknown_005d1fe0_Node* node = self->Head0c;
    r->eax = reinterpret_cast<uint32_t>(node);
    if (node == 0) {
        return;
    }
    r->edx = static_cast<uint32_t>(key);
    while (node->Key00 != key) {
        node = reinterpret_cast<Unknown_005d1fe0_Node*>(node->Next08);
        if (node == 0) {
            r->eax = 0;
            return;
        }
    }
    node->Key00 = 0;
    const uint32_t upper = static_cast<uint32_t>(key) & 0xffffff00u;
    const uint32_t args[4] = {node->Next08, 1u, upper | self->Flag0a, upper | self->Flag09};
    gp4::Regs c = *r;
    c.eax = args[0];
    c.edx = args[2];
    gp4::call_regs_stdcall(0x005d1e30, c, args);
    r->eax = c.eax;
    r->edx = c.edx;
}
GP4_IMPL(0x005d1fe0, FUN_005d1fe0, "regs(ecx:ptr[0x40]:{0x9:u8, 0xa:u8{=0,1}, 0xc:nptr[0x100]:{0:i32{=1,2,3}, 0x8:nptr[0x100]:{0:i32{=1,2,3}, 0x8:nptr[0x100]:{0:i32{=9}, 0x8:u32{=0}, 0x10:u32{=0x10,0x11,0x12,0x13,0x16}, 0x1c:u32{=0,1}, 0x79:u8{=0,1}}, 0x10:u32{=0x10,0x11,0x12,0x13,0x16}, 0x1c:u32{=0,1}, 0x79:u8{=0,1}}}}, edx:u32, arg0:i32{=1,2,3}) -> (eax, edx); pop=4")
