#include <gp4/gp4.h>
#include <gp4/flags.h>

// When the object pointer at 0x00b2dd0c is set, calls the stdcall routine 0x005b7b80 with the three stack
// arguments (ecx = the pointer, eax/edx as the original loads them) and keeps whatever it leaves;
// otherwise eax and edx are untouched. Same shape as 0x005b4b90.
// FUNCTION: GP4 0x005b4e90
void __cdecl FUN_005b4e90(gp4::Regs* r, int32_t arg0, int32_t arg1, int32_t arg2) {
    uint32_t object = GP4_GLOBAL(uint32_t, 0x00b2dd0c);
    r->ecx = object;
    if (object == 0) {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(0));
        return;
    }
    gp4::Regs c = *r;
    c.eax = (uint32_t)arg0;
    c.edx = (uint32_t)arg1;
    c.eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(object));
    const uint32_t args[3] = {(uint32_t)arg0, (uint32_t)arg1, (uint32_t)arg2};
    gp4::call_regs_stdcall(0x005b7b80, c, args);
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->eflags = c.eflags;
}
GP4_IMPL(0x005b4e90, FUN_005b4e90, "regs(eax:u32, edx:u32, arg0:i32[0..3], arg1:i32, arg2:i32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=0; gfields={0x00b2dd0c:nptr[0x100]:bytes, 0x00b3d52c*4/4:nptr[0x40]:{0x30:i32{=0,1,2}}}")
