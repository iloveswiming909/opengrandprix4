#include <gp4/gp4.h>
#include <gp4/flags.h>

// Runs 0x005d5440 on the objects at +0xe0 and +0xe4 when they are set (the second as a tail jump).
// Leaves eax untouched when neither is set.
// Float fields in the spec are i32 fills holding bit patterns (0, 1065353216 = 1.0f, 1073741824 = 2.0f).
// FUNCTION: GP4 0x005d8cd0
void __cdecl FUN_005d8cd0(gp4::Regs* r) {
    uint32_t self = r->ecx;
    uint32_t first = *(uint32_t*)(self + 0xe0);
    gp4::Regs c = *r;
    c.ecx = first;
    c.eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(first));
    if (first != 0) {
        gp4::call_regs(0x005d5440, c);
    }
    uint32_t second = *(uint32_t*)(self + 0xe4);
    c.ecx = second;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(second));
    if (second != 0) {
        gp4::call_regs(0x005d5440, c);
    }
    *r = c;
}
GP4_IMPL(0x005d8cd0, FUN_005d8cd0, "regs(eax:u32, ecx:ptr[0x100]:{0xe0*4/4:nptr[0x200]:{0x168:i32[0..3], 0x170:i32{=0,1}, 0x1b4:i32{=0,1065353216}, 0x1b8:i32{=0,1065353216,1073741824}, 0x1bc:i32{=0,1065353216}, 0x198:i32{=0,1}, 0x19c:i32{=0,1}}, 0xe4*4/4:nptr[0x200]:{0x168:i32[0..3], 0x170:i32{=0,1}, 0x1b4:i32{=0,1065353216}, 0x1b8:i32{=0,1065353216,1073741824}, 0x1bc:i32{=0,1065353216}, 0x198:i32{=0,1}, 0x19c:i32{=0,1}}}, edx:u32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=0; gfields={0x00b3d52c*4/4:ptr[0x120]:{0x110:i32{=0,1065353216}, 0x114:i32{=0,1065353216}}}")
