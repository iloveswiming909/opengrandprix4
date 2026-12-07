#include <gp4/gp4.h>
#include <gp4/flags.h>

// When the object pointer at 0x00b2dd0c is set, forwards its three stack arguments (in reverse push order)
// to the stdcall 0x005b7b60; otherwise returns leaving the caller's eax.
// FUNCTION: GP4 0x005b46b0
void __cdecl FUN_005b46b0(gp4::Regs* r, int32_t arg0, int32_t arg1, int32_t arg2) {
    uint32_t object = GP4_GLOBAL(uint32_t, 0x00b2dd0c);
    r->ecx = object;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(object));
    if (object != 0) {
        gp4::Regs c = *r;
        c.eax = (uint32_t)arg0;
        c.edx = (uint32_t)arg1;
        const uint32_t args[3] = {(uint32_t)arg0, (uint32_t)arg1, (uint32_t)arg2};
        gp4::call_regs_stdcall(0x005b7b60, c, args);
        r->eax = c.eax;
        r->ecx = c.ecx;
        r->edx = c.edx;
        r->eflags = c.eflags;
    }
}
GP4_IMPL(0x005b46b0, FUN_005b46b0, "regs(eax:u32, edx:u32, arg0:i32[0..15], arg1:i32, arg2:i32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); gfields={0x00b2dd0c:nptr[0x58]:bytes, 0x00b3d52c*16/4:ptr[0x40]:{0:ptr[0x50]:{0x20:u32{=0x005a8350}}}}")
