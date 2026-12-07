#include <gp4/gp4.h>
#include <gp4/flags.h>

// NO MATCH v2: coverage - the object branch faulted in the callee (index table 0x00b3d52c unset); the spec
// now gives it entries whose state is never 0xf, so only the callee's short path runs.
// When the object pointer at 0x00b2dd0c is set, calls 0x005b6cc0 (stdcall, four arguments, ecx = the object)
// and keeps whatever it leaves; otherwise returns al = 0 with the other bits of eax untouched.
// FUNCTION: GP4 0x005b4620
void __cdecl FUN_005b4620(gp4::Regs* r, int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    uint32_t object = GP4_GLOBAL(uint32_t, 0x00b2dd0c);
    r->ecx = object;
    if (object == 0) {
        r->eax = r->eax & 0xffffff00u;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic8(0));
        return;
    }
    gp4::Regs c = *r;
    c.eax = (uint32_t)arg1;
    c.edx = (uint32_t)arg0;
    c.eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(object));
    const uint32_t args[4] = {(uint32_t)arg0, (uint32_t)arg1, (uint32_t)arg2, (uint32_t)arg3};
    gp4::call_regs_stdcall(0x005b6cc0, c, args);
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->eflags = c.eflags;
}
GP4_IMPL(0x005b4620, FUN_005b4620, "regs(eax:u32, arg0:i32[0..3], arg1:i32, arg2:i32, arg3:i32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=0; gfields={0x00b2dd0c:nptr[0x100]:bytes, 0x00b3d52c*4/4:ptr[0x40]:{0x30:i32{=0,1}}}")
