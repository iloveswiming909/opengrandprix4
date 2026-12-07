#include <gp4/gp4.h>
#include <gp4/flags.h>

// Stores the first argument at +0x394 (and at +0x390 when the low byte of the second is nonzero), then
// runs 0x005c9f00 on the object and keeps whatever it leaves.
// FUNCTION: GP4 0x005c9c70
void __cdecl FUN_005c9c70(gp4::Regs* r, int32_t arg0, int32_t arg1) {
    uint8_t* self = (uint8_t*)(uintptr_t)r->ecx;
    uint32_t value = (uint32_t)arg0;
    if ((arg1 & 0xff) != 0) {
        *(uint32_t*)(self + 0x390) = value;
    }
    *(uint32_t*)(self + 0x394) = value;
    gp4::Regs c = *r;
    c.eax = value;
    c.eflags = gp4::flags::merge(r->eflags, gp4::flags::logic8(arg1 & 0xff));
    gp4::call_regs(0x005c9f00, c);
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->eflags = c.eflags;
}
GP4_IMPL(0x005c9c70, FUN_005c9c70, "regs(eax:u32, ecx:ptr[0x400]:{0x17c:u8{=0}}, arg0:i32, arg1:i32{=0,1,0x100}) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=8")
