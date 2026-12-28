#include <gp4/gp4.h>
#include <gp4/types/Class_005fa6b0.h>

#define g_apGuiControlById GP4_ARRAY(void*, 0x00b3d52c)

// Runs the per-state timer gate 0x005c3aa0 on the handler slot at +0x9c[mode], updates the
// mode through the switch (1->0, 3/6/12->2, 5/9->4, 8->7, 11->10) and notifies either the
// holder from the table at 0x00b35afc (flag 0x10000000) or the gadget's vtable slot +0x6c.
// FUNCTION: GP4 0x005cebf0
void __cdecl FUN_005cebf0(gp4::Regs* r) {
    Class_005fa6b0* self = reinterpret_cast<Class_005fa6b0*>(static_cast<uintptr_t>(r->ecx));
    const uint32_t selfAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    const uint32_t mode = self->field_4c;
    const uint32_t slotAddr = self->field_9c[mode];
    if (slotAddr == 0) {
        r->eax = mode;
        r->ecx = 0;
        return;
    }
    gp4::Regs c = *r;
    c.eax = mode;
    c.ecx = slotAddr;
    c.esi = selfAddr;
    const uint32_t gateArgs[2] = {selfAddr, 0};
    gp4::call_regs_stdcall(0x005c3aa0, c, gateArgs);
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
    if ((c.eax & 0xffu) == 0) {
        return;
    }
    const uint32_t curMode = self->field_4c;
    switch (curMode) {
    case 1:
        self->field_4c = 0;
        break;
    case 3:
    case 6:
    case 12:
        self->field_4c = 2;
        break;
    case 5:
    case 9:
        self->field_4c = 4;
        break;
    case 8:
        self->field_4c = 7;
        break;
    case 11:
        self->field_4c = 10;
        break;
    default:
        break;
    }
    const uint32_t slot2 = self->field_9c[curMode];
    if (slot2 == 0) {
        r->eax = 0;
        r->ecx = curMode;
        return;
    }
    const uint32_t value = *reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(slot2 + 0x18));
    if (value == 0) {
        r->eax = 0;
        r->ecx = curMode;
        return;
    }
    if ((value & 0x10000000u) != 0) {
        const uint32_t holderAddr = *reinterpret_cast<const uint32_t*>(
            static_cast<uintptr_t>(value * 4u - 0x3f4ca504u));
        gp4::Regs h = c;
        h.eax = value;
        h.ecx = holderAddr;
        const uint32_t args[1] = {static_cast<uint32_t>(self->field_28)};
        gp4::call_regs_stdcall(0x005c09f0, h, args);
        r->eax = h.eax;
        r->ecx = h.ecx;
        r->edx = h.edx;
        return;
    }
    const uint32_t targetAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_apGuiControlById[value]));
    uint32_t* target = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(targetAddr));
    uint32_t* vtable = *reinterpret_cast<uint32_t**>(target);
    const uint32_t fn = vtable[0x6c / 4];
    gp4::Regs g = c;
    g.eax = targetAddr;
    g.ecx = targetAddr;
    g.edx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(vtable));
    const uint32_t args[1] = {static_cast<uint32_t>(self->field_28)};
    gp4::call_regs_stdcall(fn, g, args);
    r->eax = g.eax;
    r->ecx = g.ecx;
    r->edx = g.edx;
}
GP4_IMPL(0x005cebf0, FUN_005cebf0, "regs(ecx:ptr[0x100]:{*bytes, 0x28:i32[0..3], 0x4c:u32{=0,1,2,3,4,5,6,7,8,9,10,11,12}, 0x9c*13/4:nptr[0x100]:{*bytes, 4:f32{=0.0,1.5,100.0}, 8:u8{=0,1}, 0xc:f32{=0.0,-1000000000.0,1000000000.0}, 0x10:nptr[0x100]:{*bytes, 0xe8:nptr[0x100]:{*bytes, 0xe8:u32{=0}}}, 0x18:u32{=0,1,2,3,0x10000000,0x10000001}, 0x1c:u32{=0,1,2}}}, edx:u32) -> (eax, ecx, edx); globals=layout=gadgets_00b3d52c")
