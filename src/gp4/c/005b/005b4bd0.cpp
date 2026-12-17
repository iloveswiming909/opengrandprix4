#include <gp4/gp4.h>
#include <gp4/flags.h>

// When the object pointer at 0x00b2dd0c is set (ecx), forwards the three stack arguments to the
// stdcall method 0x005b7730 (eax = first, edx = second as loaded); otherwise al = 0.
// FUNCTION: GP4 0x005b4bd0
void __cdecl FUN_005b4bd0(gp4::Regs* r, int32_t arg0, int32_t arg1, int32_t arg2) {
    uint32_t object = GP4_GLOBAL(uint32_t, 0x00b2dd0c);
    r->ecx = object;
    if (object == 0) {
        r->eax = r->eax & 0xffffff00u;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic8(0));
        return;
    }
    gp4::Regs c = *r;
    c.eax = (uint32_t)arg0;
    c.edx = (uint32_t)arg1;
    c.eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(object));
    const uint32_t args[3] = {(uint32_t)arg0, (uint32_t)arg1, (uint32_t)arg2};
    gp4::call_regs_stdcall(0x005b7730, c, args);
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->eflags = c.eflags;
}
GP4_IMPL(0x005b4bd0, FUN_005b4bd0, "regs(eax:u32, arg0:i32[1..0x38], arg1:i32, arg2:i32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=0; gfields={0x00b2dd0c:nptr[0x700]:bytes, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,5,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}}")
