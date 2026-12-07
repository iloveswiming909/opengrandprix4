#include <gp4/gp4.h>
#include <gp4/flags.h>

// When the global at 0x00b47654 is non-zero, calls 0x005c1d00(1); otherwise calls virtual slot 0x74 of the
// object at +0x1c of this (when set). Always leaves al = 0.
// FUNCTION: GP4 0x005c1b80
void __cdecl FUN_005c1b80(gp4::Regs* r) {
    uint32_t g = GP4_GLOBAL(uint32_t, 0x00b47654);
    gp4::Regs c = *r;
    c.eax = g;
    c.eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(g));
    if (g != 0) {
        const uint32_t args[1] = {1};
        gp4::call_regs_stdcall(0x005c1d00, c, args);
    } else {
        uint32_t obj = *(uint32_t*)(r->ecx + 0x1c);
        c.ecx = obj;
        c.eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(obj));
        if (obj != 0) {
            uint32_t vt = *(uint32_t*)obj;
            c.eax = vt;
            gp4::call_regs(*(uint32_t*)(vt + 0x74), c);
        }
    }
    r->eax = c.eax & 0xffffff00u;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->eflags = gp4::flags::merge(c.eflags, gp4::flags::logic8(0));
}
GP4_IMPL(0x005c1b80, FUN_005c1b80, "regs(eax:u32, ecx:ptr[0x40]:{0x1c:nptr[0x40]:{0*4/4:ptr[0x100]:{0x74:u32{=0x005cb680}}, 0x30:u32{=0}}}, edx:u32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=0; gfields={0x00b47654:u32{=0,1}, 0x00b3d52c*4/4:ptr[0x900]:{0x78c:u32{=0xffffffff}}}")
