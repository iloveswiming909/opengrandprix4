#include <gp4/gp4.h>
#include <gp4/flags.h>

// When the low byte of the first stack argument is nonzero and the object at +0xd0 of this exists, calls
// 0x005d1fa0 (thiscall, ret 8) on that object with (0, 1). al is loaded from the argument; the other
// eax bits are the caller's (or the callee's) own.
// FUNCTION: GP4 0x005ceeb0
void __cdecl FUN_005ceeb0(gp4::Regs* r, int32_t arg0, int32_t arg1) {
    (void)arg1;
    r->eax = (r->eax & 0xffffff00u) | (uint32_t)(arg0 & 0xff);
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic8(arg0 & 0xff));
    if ((arg0 & 0xff) == 0) {
        return;
    }
    uint32_t object = *(uint32_t*)(uintptr_t)(r->ecx + 0xd0);
    r->ecx = object;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(object));
    if (object == 0) {
        return;
    }
    gp4::Regs c = *r;
    const uint32_t args[2] = {0u, 1u};
    gp4::call_regs_stdcall(0x005d1fa0, c, args);
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->eflags = c.eflags;
}
GP4_IMPL(0x005ceeb0, FUN_005ceeb0, "regs(eax:u32, ecx:ptr[0x100]:{0xd0:nptr[0x40]:{0xc:u32{=0}}}, arg0:i32{=0,1,0x100,0x3ff}, arg1:i32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=8")
