#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Gadget_005c2060;
typedef uint64_t(__fastcall* SlotFn_005c2060)(Gadget_005c2060* self, void* /*edx*/, int a, int b, int c, int d);
struct Gadget_005c2060 {
    const uint8_t* Vtable00;
    uint8_t Unknown04[0x2c];
    int32_t Type30;
};
struct Holder_005c2060 {
    uint8_t Unknown00[0x1c];
    Gadget_005c2060* Current1c;
};
#pragma pack(pop)

// Closes the holder's current gadget, then makes the gadget with the given id the holder's current one, sends it
// event 5 through vtable slot +0x60 and, for type 3, runs 0x005bf8f0 on it. Regs routine: callers read edx.
// FUNCTION: GP4 0x005c2060
void __cdecl FUN_005c2060(gp4::Regs* r) {
    Holder_005c2060* self = (Holder_005c2060*)r->ecx;
    const int id = GP4_REGS_ARG(0, int32_t);
    Gadget_005c2060** table = GP4_ARRAY(Gadget_005c2060*, 0x00b3d52c);
    if (table[id] != nullptr) {
        gp4::call_regs(0x005c2010, *r);
        Gadget_005c2060* g = table[id];
        self->Current1c = g;
        if (g != nullptr) {
            const SlotFn_005c2060 fn = *reinterpret_cast<const SlotFn_005c2060*>(g->Vtable00 + 0x60);
            const uint64_t ret = fn(g, nullptr, 5, 0, 1, 0);
            r->edx = (uint32_t)(ret >> 32);
            g = self->Current1c;
            if (g->Type30 == 3) {
                r->ecx = (uint32_t)(uintptr_t)g;
                gp4::call_regs(0x005bf8f0, *r);
            }
        }
    }
}
GP4_IMPL(0x005c2060, FUN_005c2060, "regs(ecx:u32{=0x00b3d510,0x00b3d514,0x00b3d518,0x00b3d51c}, edx:u32, arg0:i32[0..3]) -> (edx); pop=4; globals=layout=gadgets_00b3d52c; gfields={0x00b3d52c*4/4:nptr[0x200]:layout=gadget_005ce930}")
