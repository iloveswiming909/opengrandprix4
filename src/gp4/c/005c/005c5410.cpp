#include <gp4/gp4.h>
#include <gp4/flags.h>

#pragma pack(push, 1)
struct Unknown_005c5410_Node { uint8_t Unknown00[0x3c]; Unknown_005c5410_Node* Next3c; };
struct Unknown_005c5410 { uint8_t Unknown00[0x104]; Unknown_005c5410_Node* Head104; };
#pragma pack(pop)

// Walks the list headed at +0x104 (next pointer at +0x3c) and calls 0x0050a060 on each node with the owner
// object as its stack argument. ecx stays the object until the first call, then holds what the callee leaves.
// FUNCTION: GP4 0x005c5410
void __cdecl FUN_005c5410(gp4::Regs* r) {
    Unknown_005c5410* self = (Unknown_005c5410*)r->ecx;
    Unknown_005c5410_Node* node = self->Head104;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32((uint32_t)(uintptr_t)node));
    while (node != nullptr) {
        gp4::Regs c = *r;
        c.ecx = (uint32_t)(uintptr_t)node;
        const uint32_t args[1] = {(uint32_t)(uintptr_t)self};
        gp4::call_regs_stdcall(0x0050a060, c, args);
        r->eax = c.eax;
        r->ecx = c.ecx;
        r->edx = c.edx;
        node = node->Next3c;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32((uint32_t)(uintptr_t)node));
    }
}
GP4_IMPL(0x005c5410, FUN_005c5410, "regs(eax:u32, ecx:ptr[0x120]:{0x104:nptr[0x50]:{0x3c:nptr[0x50]:{0x3c:u32{=0}}}}) -> (eax, ecx, edx, cf, pf, af, zf, sf, of)")
