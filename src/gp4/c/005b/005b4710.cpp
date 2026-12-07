#include <gp4/gp4.h>
#include <gp4/flags.h>

// Tail-jumps into 0x005b5b20 (thiscall on the object at 0x00b2dd0c) when that object exists.
// FUNCTION: GP4 0x005b4710
void __cdecl FUN_005b4710(gp4::Regs* r) {
    uint32_t object = GP4_GLOBAL(uint32_t, 0x00b2dd0c);
    r->ecx = object;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(object));
    if (object == 0) {
        return;
    }
    gp4::call_regs(0x005b5b20, *r);
}
GP4_IMPL(0x005b4710, FUN_005b4710, "regs(eax:u32, edx:u32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); gfields={0x00b2dd0c:nptr[0x700]:{0x40:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:u32{=0}}}}}}")
