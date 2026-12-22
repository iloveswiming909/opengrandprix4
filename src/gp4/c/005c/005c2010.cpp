#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Gadget_005c2010;
typedef uint64_t(__fastcall* SlotFn_005c2010)(Gadget_005c2010* self, void* /*edx*/, int a, int b, int c, int d);
struct Gadget_005c2010 {
    const uint8_t* Vtable00;
    uint8_t Unknown04[0x2c];
    int32_t Type30;
};
struct Holder_005c2010 {
    uint8_t Unknown00[0x1c];
    Gadget_005c2010* Current1c;
};
#pragma pack(pop)

// Tells the holder's current gadget (vtable slot +0x60) to close, releases its selection through 0x005bfba0 when its
// type is 3, and clears the holder's current-gadget pointer. Regs routine: callers read edx as left here.
// FUNCTION: GP4 0x005c2010
void __cdecl GadgetHolder_CloseCurrent(gp4::Regs* r) {
    Holder_005c2010* self = (Holder_005c2010*)r->ecx;
    Gadget_005c2010* g = self->Current1c;
    if (g != nullptr) {
        const SlotFn_005c2010 fn = *reinterpret_cast<const SlotFn_005c2010*>(g->Vtable00 + 0x60);
        uint64_t ret;
        if (g->Type30 == 4) {
            ret = fn(g, nullptr, 6, 0, 0, 0);
        } else {
            ret = fn(g, nullptr, 6, 0, 1, 0);
        }
        r->edx = (uint32_t)(ret >> 32);
        g = self->Current1c;
        if (g->Type30 == 3) {
            r->ecx = (uint32_t)(uintptr_t)g;
            gp4::call_regs(0x005bfba0, *r);
        }
        self->Current1c = nullptr;
    }
}
GP4_IMPL(0x005c2010, GadgetHolder_CloseCurrent, "regs(ecx:ptr[0x100]:layout=holder_005c2010, edx:u32) -> (edx); pop=0")
