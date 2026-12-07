#include <gp4/gp4.h>
#include <gp4/flags.h>

// When the object pointer at 0x00b2dd0c is set, calls 0x005b6c00 on it with (arg0, 0, arg1) and sets al to 1;
// otherwise clears al.
// FUNCTION: GP4 0x005b4ac0
void __cdecl FUN_005b4ac0(gp4::Regs* r, int32_t arg0, int32_t arg1) {
    uint32_t object = GP4_GLOBAL(uint32_t, 0x00b2dd0c);
    if (object == 0) {
        r->ecx = 0;
        r->eax = r->eax & 0xffffff00u;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(0));
        return;
    }
    gp4::Regs c = *r;
    c.ecx = object;
    c.eax = (uint32_t)arg1;
    c.edx = (uint32_t)arg0;
    const uint32_t args[3] = {(uint32_t)arg0, 0, (uint32_t)arg1};
    gp4::call_regs_stdcall(0x005b6c00, c, args);
    r->eax = (c.eax & 0xffffff00u) | 1u;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->eflags = c.eflags;
}
GP4_IMPL(0x005b4ac0, FUN_005b4ac0, "regs(eax:u32, arg0:i32[0..3], arg1:i32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=0; gfields={0x00b2dd0c:nptr[0x2800]:{0x648:u8{=0}}, 0x00b35afc*4/4:nptr[0x60]:{0x10:i32{=0,1}, 0x50:u32{=0}, 0x4c:u32{=0}}, 0x009ed5b4:u32{=0,2,4}}")
