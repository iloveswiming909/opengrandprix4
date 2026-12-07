#include <gp4/gp4.h>
#include <gp4/flags.h>

#pragma pack(push, 1)
struct Node_005bff00 {
    uint8_t Unknown00[0x10];
    uint32_t Target10;
    uint32_t Unknown14;
    Node_005bff00* Next18;
};
struct Unknown_005bff00 {
    uint8_t Unknown00[0x174];
    Node_005bff00* List174;
};
#pragma pack(pop)

// Walks the list at +0x174 (next link at +0x18) and runs 0x005d1fe0 with the stack argument on each node's
// object at +0x10 that is set. Leaves eax/ecx/edx/flags as the last callee or test left them.
// FUNCTION: GP4 0x005bff00
void __cdecl FUN_005bff00(gp4::Regs* r, int32_t arg0) {
    Unknown_005bff00* self = reinterpret_cast<Unknown_005bff00*>(r->ecx);
    Node_005bff00* node = self->List174;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(reinterpret_cast<uint32_t>(node)));
    if (node == nullptr) {
        return;
    }
    do {
        uint32_t target = node->Target10;
        r->ecx = target;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(target));
        if (target != 0) {
            gp4::Regs c = *r;
            const uint32_t args[1] = {static_cast<uint32_t>(arg0)};
            gp4::call_regs_stdcall(0x005d1fe0, c, args);
            r->eax = c.eax;
            r->ecx = c.ecx;
            r->edx = c.edx;
            r->eflags = c.eflags;
        }
        node = node->Next18;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(reinterpret_cast<uint32_t>(node)));
    } while (node != nullptr);
}
GP4_IMPL(0x005bff00, FUN_005bff00, "regs(eax:u32, ecx:ptr[0x200]:{0x174:nptr[0x20]:{0x10:nptr[0x20]:{0xc:u32{=0}}, 0x18:nptr[0x20]:{0x10:nptr[0x20]:{0xc:u32{=0}}, 0x18:nptr[0x20]:{0x10:nptr[0x20]:{0xc:u32{=0}}}}}}, arg0:i32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=4")
