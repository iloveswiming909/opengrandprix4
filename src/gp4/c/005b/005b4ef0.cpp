#include <gp4/gp4.h>
#include <gp4/flags.h>

// When the object pointer at 0x00b2dd0c is set, tail-jumps to 0x005b6bd0 with ecx = the object;
// otherwise returns leaving eax untouched.
// FUNCTION: GP4 0x005b4ef0
void __cdecl FUN_005b4ef0(gp4::Regs* r) {
    uint32_t object = GP4_GLOBAL(uint32_t, 0x00b2dd0c);
    r->ecx = object;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(object));
    if (object == 0) {
        return;
    }
    gp4::Regs c = *r;
    gp4::call_regs(0x005b6bd0, c);
    *r = c;
}
GP4_IMPL(0x005b4ef0, FUN_005b4ef0, "regs(eax:u32, ecx:u32, edx:u32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=0; gfields={0x00b2dd0c:nptr[0x2800]:{0x26c8:ptr[0x100]:{0x1c:nptr[0xa0]:{0*4/4:ptr[0x90]:{0x4c:u32{=0x0046b3c0}, 0x68:u32{=0x0046b3c0}, 0x60:u32{=0x0046b3c0}}}}}}")
