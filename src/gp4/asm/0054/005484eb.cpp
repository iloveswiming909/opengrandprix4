#include <gp4/gp4.h>
#include <gp4/flags.h>

// `inc eax` then a tail call into the table lookup 0x005484f2 (index of the first of the 22 bytes at
// 0x7c2a48 whose low six bits equal al, halved), whose result and flags are returned unchanged.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005484eb
void __cdecl Entry_GetTeamOfCar_EAX_RetEAX(gp4::Regs* r) {
    const uint32_t value = r->eax;
    r->eax = value + 1u;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::inc32(value, r->eflags));
    gp4::call_regs(0x005484f2, *r);
}
GP4_IMPL(0x005484eb, Entry_GetTeamOfCar_EAX_RetEAX, "regs(eax:u32[0..0x3f]) -> (eax, cf, pf, af, zf, sf, of); globals=fuzz:i32")
